#pragma once

// Generated from SmartGridOne.Sub.prepared. Do not edit.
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
struct SubModulePrepared
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Borrowed0, typename Borrowed1, typename Borrowed2, typename Borrowed3>
    struct Input
    {
        struct
        {
            Vector m_waveform;
            Vector m_ampEnvelope;
            Vector m_samplePeriod;
            Vector m_voiceGain;
            struct
            {
                unsigned char m_triggered;
                struct
                {
                    const Borrowed0& m_value;
                } m_subTrigger;

                struct
                {
                    const Borrowed1& m_value;
                } m_targetFrequency;

                unsigned m_source;
                double m_engineRate;
                struct
                {
                    const Borrowed2& m_value;
                } m_filtered;

            } m_amp;

            struct
            {
                const Borrowed3& m_value;
            } m_table;

        } m_signal;

        struct
        {
            Vector m_volume;
            Vector m_drive;
            Vector m_driveKnob;
            Vector m_shape;
            Vector m_riseSeconds;
            Vector m_fallSeconds;
        } m_targets;

    };

    struct Output
    {
        struct
        {
            Vector m_modulation;
            Vector m_audio;
        } m_sub;

        Vector m_voiceTap;
        Vector m_audio;
    };

    template<typename State, typename Borrowed0, typename Borrowed1, typename Borrowed2, typename Borrowed3>
    static Output Process(State& state, [[maybe_unused]] const Input<Borrowed0, Borrowed1, Borrowed2, Borrowed3>& input)
    {
        const size_t v0 = Size;
        struct loop_v1_Type
        {
        };

        [[maybe_unused]] loop_v1_Type loop_v1;
        for (std::size_t v2 = 0; v2 < v0; ++v2)
        {
            const bool v3 = (((static_cast<unsigned long long>(input.m_signal.m_amp.m_triggered) >> v2) & 1u) != 0);
            const bool v4 = (v3 == true);
            if (v4)
            {
                const Number v5 = input.m_signal.m_amp.m_targetFrequency.m_value[v2];
                const double v6 = static_cast<double>(v5);
                const double v7 = (v6 * input.m_signal.m_amp.m_engineRate);
                const Number v8 = static_cast<Number>(v7);
                const bool v9 = (v8 < static_cast<Number>(std::is_same_v<Number, float> ? 0xc80000p-17f : 0x19000000000000p-46));
                Number v22;
                if (v9)
                {
                    v22 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
                }
                else
                {
                    const bool v10 = (input.m_signal.m_amp.m_source == 0u);
                    bool v11;
                    if (v10)
                    {
                        v11 = true;
                    }
                    else
                    {
                        v11 = false;
                    }

                    const bool v12 = !v11;
                    bool v16;
                    if (v12)
                    {
                        const bool v13 = (input.m_signal.m_amp.m_source == 2u);
                        bool v14;
                        if (v13)
                        {
                            v14 = true;
                        }
                        else
                        {
                            v14 = false;
                        }

                        const bool v15 = !v14;
                        v16 = v15;
                    }
                    else
                    {
                        v16 = false;
                    }

                    const bool v17 = (v16 == true);
                    Number v21;
                    if (v17)
                    {
                        v21 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
                    }
                    else
                    {
                        const Number v18 = (v8 / static_cast<Number>(std::is_same_v<Number, float> ? 0xc80000p-17f : 0x19000000000000p-46));
                        const Number v19 = std::sqrt(v18);
                        const Number v20 = (static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0) / v19);
                        v21 = v20;
                    }

                    v22 = v21;
                }

                state.m_processor.m_core.m_amp.m_target[v2] = v22;
                const bool v23 = (input.m_signal.m_amp.m_subTrigger.m_value[v2] == true);
                Number v24;
                if (v23)
                {
                    v24 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
                }
                else
                {
                    v24 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                }

                state.m_processor.m_core.m_amp.m_running[v2] = v24;
            }
            else
            {
            }

        }

        const Vector v25 = state.m_processor.m_core.m_amp.m_target;
        const Vector v26 = state.m_processor.m_core.m_amp.m_running;
        const Vector v27 = state.m_processor.m_core.m_amp.m_gain;
        const Vector v28 = state.m_processor.m_core.m_amp.m_alpha;
        const Vector v29 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v28);
        const Vector v30 = (v29 * v27);
        const Vector v31 = Vector::FusedMultiplyAdd(v28, v25, v30);
        state.m_processor.m_core.m_amp.m_gain = v31;
        const Vector v32 = (input.m_targets.m_driveKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-15f : 0x10000000000000p-44)));
        const Vector v33 = v32.Floor();
        const Vector v34 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff0000p-16f : 0x1fe00000000000p-45)), v33, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff0000p-16f : 0x1fe00000000000p-45)), v33);
        const Vector v35 = (input.m_targets.m_driveKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-15f : 0x10000000000000p-44)));
        const Vector v36 = (v35 - v34);
        const Vector v37 = (input.m_targets.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-21f : 0x18000000000000p-50)));
        const Vector v38 = v37.Floor();
        const Vector v39 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v38, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v38);
        const Vector v40 = (input.m_targets.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-21f : 0x18000000000000p-50)));
        const Vector v41 = (v40 - v39);
        const MultiChannelNumber<std::uint32_t, Size> v42 = v34.template Convert<std::uint32_t>();
        const MultiChannelNumber<std::uint32_t, Size> v43 = v39.template Convert<std::uint32_t>();
        Vector v44{};
        Vector v45{};
        Vector v46{};
        Vector v47{};
        for (std::size_t v48 = 0; v48 < Size; ++v48)
        {
            const size_t v49 = (static_cast<size_t>(v43[v48]) + static_cast<size_t>(1));
            const size_t v50 = (static_cast<size_t>(v42[v48]) * static_cast<size_t>(7));
            const size_t v51 = (static_cast<size_t>(v50) + static_cast<size_t>(v43[v48]));
            const size_t v52 = (static_cast<size_t>(v42[v48]) * static_cast<size_t>(7));
            const size_t v53 = (static_cast<size_t>(v52) + static_cast<size_t>(v49));
            v44[v48] = std::get<0>(input.m_signal.m_table.m_value.m_segments[v51]);
            v45[v48] = std::get<1>(input.m_signal.m_table.m_value.m_segments[v51]);
            v46[v48] = std::get<0>(input.m_signal.m_table.m_value.m_segments[v53]);
            v47[v48] = std::get<1>(input.m_signal.m_table.m_value.m_segments[v53]);
        }

        const Vector v54 = Vector::FusedMultiplyAdd(v36, v45, v44);
        const Vector v55 = Vector::FusedMultiplyAdd(v36, v47, v46);
        const Vector v56 = (v55 - v54);
        const Vector v57 = (v41 * v56);
        const Vector v58 = (v54 + v57);
        const Vector v59 = (input.m_signal.m_waveform * input.m_targets.m_drive);
        const Vector v60 = (v59 * v59);
        const Vector v61 = (v59 * (v60 + Vector::Splat(27)));
        const Vector v62 = Vector::FusedMultiplyAdd(v59 * Vector::Splat(9), v59, Vector::Splat(27));
        const Vector v63 = (v61 / v62);
        const Vector v64 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v63));
        const Vector v65 = (v59 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa2f983p-26f : 0x145f306dc9c883p-55)));
        const Vector v66 = Math4096::Sin2pi(v65);
        const Vector v70 = (v64 * v64);
        const Vector v73 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v70);
        const Vector v74 = (v64 * v73);
        const Vector v75 = Vector::IfLess(v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v64, v74);
        const Vector v76 = (v64 * v64);
        const Vector v79 = (v76 * v66);
        const Vector v80 = (v64 - v79);
        const Vector v81 = Vector::IfLess(v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v75, v80);
        const Vector v83 = (v66 * v66);
        const Vector v84 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v83);
        const Vector v85 = (v64 * v84);
        const Vector v87 = (v66 * v66);
        const Vector v89 = (v87 * v66);
        const Vector v90 = (v64 - v89);
        const Vector v91 = Vector::IfLess(v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)), v85, v90);
        const Vector v93 = (v66 * v66);
        const Vector v94 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v93);
        const Vector v95 = (v66 * v94);
        const Vector v96 = Vector::IfLess(v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v91, v95);
        const Vector v97 = Vector::IfLess(v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v81, v96);
        const Vector v98 = (v64 * v64);
        const Vector v101 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v98);
        const Vector v102 = (v64 * v101);
        const Vector v103 = (v64 * v64);
        const Vector v106 = (v103 * v66);
        const Vector v107 = (v64 - v106);
        const Vector v108 = Vector::IfLess(v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v102, v107);
        const Vector v110 = (v66 * v66);
        const Vector v111 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v110);
        const Vector v112 = (v64 * v111);
        const Vector v113 = Vector::IfLess(v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v108, v112);
        const Vector v115 = (v66 * v66);
        const Vector v117 = (v115 * v66);
        const Vector v118 = (v64 - v117);
        const Vector v120 = (v66 * v66);
        const Vector v121 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v120);
        const Vector v122 = (v66 * v121);
        const Vector v123 = Vector::IfLess(v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)), v118, v122);
        const Vector v127 = Vector::IfLess(v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v123, v66);
        const Vector v128 = Vector::IfLess(v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v113, v127);
        const Vector v129 = (v128 - v97);
        const Vector v130 = (v41 * v129);
        const Vector v131 = (v97 + v130);
        const Vector v132 = (v58 * input.m_signal.m_waveform);
        const Vector v133 = (v131 - v132);
        const Vector v134 = (input.m_signal.m_waveform + v133);
        const Vector v135 = state.m_processor.m_core.m_voice.m_wavefolder.m_dcBlocker.m_alpha;
        const Vector v136 = state.m_processor.m_core.m_voice.m_wavefolder.m_dcBlocker.m_output;
        const Vector v137 = state.m_processor.m_core.m_voice.m_wavefolder.m_dcBlocker.m_prevInput;
        const Vector v138 = (v136 + v134);
        const Vector v139 = (v138 - v137);
        const Vector v140 = (v135 * v139);
        state.m_processor.m_core.m_voice.m_wavefolder.m_dcBlocker.m_output = v140;
        state.m_processor.m_core.m_voice.m_wavefolder.m_dcBlocker.m_prevInput = v134;
        const Vector v141 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v26, input.m_signal.m_ampEnvelope, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const WideVector v142 = v141.template Convert<double>();
        const WideVector v146 = state.m_processor.m_core.m_voice.m_envelope;
        const Vector v147 = (input.m_signal.m_samplePeriod / input.m_targets.m_riseSeconds);
        const Vector v148 = (input.m_signal.m_samplePeriod / input.m_targets.m_fallSeconds);
        const Vector v150 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xaaaaabp-28f : -0x15555555555555p-57)) * v147);
        const Vector v151 = (v150 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
        const Vector v152 = (v151 * v147);
        const Vector v153 = (v152 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v154 = (v153 * v147);
        const Vector v155 = (v154 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v156 = (v147 * v155);
        const WideVector v157 = v156.template Convert<double>();
        const Vector v159 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xaaaaabp-28f : -0x15555555555555p-57)) * v148);
        const Vector v160 = (v159 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
        const Vector v161 = (v160 * v148);
        const Vector v162 = (v161 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v163 = (v162 * v148);
        const Vector v164 = (v163 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v165 = (v148 * v164);
        const WideVector v166 = v165.template Convert<double>();
        const WideVector v167 = WideVector::IfLess(v146, v142, v157, v166);
        const WideVector v168 = (v142 - v146);
        const WideVector v169 = (v167 * v168);
        const WideVector v170 = (v146 + v169);
        state.m_processor.m_core.m_voice.m_envelope = v170;
        const Vector v171 = v170.template Convert<Number>();
        const Vector v172 = (v140 * v171);
        const Vector v173 = (v31 * v172);
        const Vector v174 = (v173 * input.m_targets.m_volume);
        const Vector v175 = (v174 * input.m_signal.m_voiceGain);
        const Vector v176 = (v31 * input.m_signal.m_ampEnvelope);
        const Vector v177 = (v176 * input.m_signal.m_amp.m_filtered.m_value);
        const Vector v178 = (v177 * input.m_signal.m_voiceGain);
        Output output;
        output.m_sub.m_modulation = v172;
        output.m_sub.m_audio = v175;
        output.m_voiceTap = v177;
        output.m_audio = v178;
        return output;
    }

};
