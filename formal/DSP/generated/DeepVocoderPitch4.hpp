#pragma once

// Generated from SmartGridOne.DeepVocoder.pitch4. Do not edit.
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

#include "FourierStorage.hpp"
#include "DeepVocoderThreshold32.hpp"
struct DeepVocoderPitch4
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename EncoderReader>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            size_t m_voice;
            bool m_triggered;
            float m_noteRatio;
            float m_masterTune;
            float m_pitchPost;
            float m_oversample;
        } m_live;

    };

    template<typename State, typename EncoderReader>
    [[gnu::always_inline]] static bool Process(State& state, [[maybe_unused]] const Input<EncoderReader>& input)
    {
        const size_t v0 = (static_cast<size_t>(input.m_live.m_voice) / static_cast<size_t>(3));
        const size_t v1 = (static_cast<size_t>(12) * static_cast<size_t>(v0));
        const size_t v2 = (static_cast<size_t>(474) + static_cast<size_t>(v1));
        const size_t v3 = (static_cast<size_t>(12) * static_cast<size_t>(v0));
        const size_t v4 = (static_cast<size_t>(465) + static_cast<size_t>(v3));
        const bool v5 = (std::get<0>(std::get<0>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) == input.m_encoders.m_getValue[v4]);
        const bool v6 = !v5;
        const bool v7 = (v6 == true);
        if (v7)
        {
            const size_t v8 = (static_cast<size_t>(12) * static_cast<size_t>(v0));
            const size_t v9 = (static_cast<size_t>(465) + static_cast<size_t>(v8));
            const float v10 = (input.m_encoders.m_getValue[v9] * 0xf49a78p-21f);
            const float v11 = MultiChannelNumber<float, 1>::Splat(v10).Exp2()[0];
            const float v12 = (v11 * 0x83126fp-33f);
            const size_t v13 = (static_cast<size_t>(12) * static_cast<size_t>(v0));
            const size_t v14 = (static_cast<size_t>(465) + static_cast<size_t>(v13));
            const float v15 = input.m_encoders.m_getValue[v14];
            std::get<0>(std::get<0>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) = v15;
            std::get<1>(std::get<0>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) = v12;
        }
        else
        {
        }

        const size_t v18 = (static_cast<size_t>(12) * static_cast<size_t>(v0));
        const size_t v19 = (static_cast<size_t>(468) + static_cast<size_t>(v18));
        const bool v20 = (std::get<0>(std::get<1>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) == input.m_encoders.m_getValue[v19]);
        const bool v21 = !v20;
        const bool v22 = (v21 == true);
        if (v22)
        {
            const size_t v23 = (static_cast<size_t>(12) * static_cast<size_t>(v0));
            const size_t v24 = (static_cast<size_t>(468) + static_cast<size_t>(v23));
            const float v25 = (input.m_encoders.m_getValue[v24] * 0xe00000p-21f);
            const float v26 = MultiChannelNumber<float, 1>::Splat(v25).Exp2()[0];
            const float v27 = (v26 * 0x800000p-27f);
            const size_t v28 = (static_cast<size_t>(12) * static_cast<size_t>(v0));
            const size_t v29 = (static_cast<size_t>(468) + static_cast<size_t>(v28));
            const float v30 = input.m_encoders.m_getValue[v29];
            std::get<0>(std::get<1>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) = v30;
            std::get<1>(std::get<1>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) = v27;
        }
        else
        {
        }

        const size_t v33 = (static_cast<size_t>(12) * static_cast<size_t>(v0));
        const size_t v34 = (static_cast<size_t>(471) + static_cast<size_t>(v33));
        const bool v35 = (std::get<0>(std::get<2>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) == input.m_encoders.m_getValue[v34]);
        const bool v36 = !v35;
        const bool v37 = (v36 == true);
        if (v37)
        {
            const size_t v38 = (static_cast<size_t>(12) * static_cast<size_t>(v0));
            const size_t v39 = (static_cast<size_t>(471) + static_cast<size_t>(v38));
            const float v40 = (input.m_encoders.m_getValue[v39] * 0x800000p-20f);
            const float v41 = MultiChannelNumber<float, 1>::Splat(v40).Exp2()[0];
            const float v42 = (v41 * 0x800000p-27f);
            const size_t v43 = (static_cast<size_t>(12) * static_cast<size_t>(v0));
            const size_t v44 = (static_cast<size_t>(471) + static_cast<size_t>(v43));
            const float v45 = input.m_encoders.m_getValue[v44];
            std::get<0>(std::get<2>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) = v45;
            std::get<1>(std::get<2>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) = v42;
        }
        else
        {
        }

        const float v48 = (1.0f - input.m_encoders.m_getValue[v2]);
        const bool v49 = (std::get<0>(std::get<3>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) == v48);
        const bool v50 = !v49;
        const bool v51 = (v50 == true);
        if (v51)
        {
            const float v52 = (1.0f - input.m_encoders.m_getValue[v2]);
            const float v53 = (v52 * 0x800000p-20f);
            const float v54 = MultiChannelNumber<float, 1>::Splat(v53).Exp2()[0];
            const float v55 = (v54 * 0x800000p-27f);
            const float v56 = (1.0f - input.m_encoders.m_getValue[v2]);
            std::get<0>(std::get<3>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) = v56;
            std::get<1>(std::get<3>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) = v55;
        }
        else
        {
        }

        const float v59 = std::get<1>(std::get<0>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice])));
        const float v60 = std::get<1>(std::get<1>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice])));
        const float v61 = std::get<1>(std::get<2>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice])));
        const float v62 = std::get<1>(std::get<3>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice])));
        std::get<1>(std::get<0>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) = v59;
        std::get<1>(std::get<1>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) = v60;
        std::get<1>(std::get<2>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) = v61;
        std::get<1>(std::get<3>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice]))) = v62;
        const bool v63 = (input.m_live.m_triggered == true);
        float v71;
        float v72;
        if (v63)
        {
            const float v64 = input.m_live.m_pitchPost;
            std::get<2>(state.m_processor.m_voices[input.m_live.m_voice]) = v64;
            const float v65 = std::get<2>(state.m_processor.m_voices[input.m_live.m_voice]);
            const float v66 = (input.m_live.m_noteRatio * input.m_live.m_masterTune);
            const float v67 = (v66 / v65);
            std::get<1>(state.m_processor.m_voices[input.m_live.m_voice]) = v67;
            v71 = v67;
            v72 = v65;
        }
        else
        {
            const float v68 = std::get<2>(state.m_processor.m_voices[input.m_live.m_voice]);
            const float v69 = (input.m_live.m_noteRatio * input.m_live.m_masterTune);
            const float v70 = (v69 / v68);
            std::get<1>(state.m_processor.m_voices[input.m_live.m_voice]) = v70;
            v71 = v70;
            v72 = v68;
        }

        const bool v73 = state.m_processor.m_enabled;
        const bool v74 = (input.m_live.m_triggered == true);
        bool v159;
        float v160;
        bool v161;
        if (v74)
        {
            const float v75 = std::get<1>(std::get<0>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice])));
            const float v76 = std::get<1>(std::get<3>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice])));
            const float v77 = std::get<1>(std::get<2>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice])));
            const float v78 = std::get<1>(std::get<1>(std::get<0>(state.m_processor.m_voices[input.m_live.m_voice])));
            const float v79 = std::get<1>(state.m_processor.m_voices[input.m_live.m_voice]);
            const float v80 = std::get<2>(state.m_processor.m_voices[input.m_live.m_voice]);
            bool v83;
            if (v73)
            {
                const bool v81 = (0.0f < v79);
                bool v82;
                if (v81)
                {
                    v82 = true;
                }
                else
                {
                    v82 = false;
                }

                v83 = v82;
            }
            else
            {
                v83 = false;
            }

            const bool v84 = (v83 == true);
            bool v153;
            float v154;
            if (v84)
            {
                const float v85 = (v79 * v78);
                const size_t v86 = state.m_processor.m_stream.m_vocoder.m_tracker.m_model.m_count;
                struct loop_v87_Type
                {
                    size_t m_fst;
                    float m_snd;
                };

                [[maybe_unused]] loop_v87_Type loop_v87;
                loop_v87.m_fst = 256;
                loop_v87.m_snd = 0.0f;
                for (std::size_t v88 = 0; v88 < v86; ++v88)
                {
                    const float v95 = std::get<5>(state.m_processor.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v88]);
                    const float v96 = std::get<6>(state.m_processor.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v88]);
                    const float v98 = (v95 / input.m_live.m_oversample);
                    DeepVocoderThreshold32::Input v99;
                    v99.m_center = v85;
                    v99.m_frequency = v98;
                    v99.m_slopeUp = v76;
                    v99.m_slopeDown = v77;
                    v99.m_gain = v75;
                    [[maybe_unused]] const auto v100 = DeepVocoderThreshold32::Evaluate(v99);
                    const float v101 = (v96 / v100);
                    const bool v102 = (v96 < v100);
                    bool v103;
                    if (v102)
                    {
                        v103 = true;
                    }
                    else
                    {
                        v103 = false;
                    }

                    const bool v104 = !v103;
                    bool v107;
                    if (v104)
                    {
                        const bool v105 = (loop_v87.m_snd < v101);
                        bool v106;
                        if (v105)
                        {
                            v106 = true;
                        }
                        else
                        {
                            v106 = false;
                        }

                        v107 = v106;
                    }
                    else
                    {
                        v107 = false;
                    }

                    const bool v108 = (v107 == true);
                    size_t v109;
                    float v110;
                    if (v108)
                    {
                        v109 = v88;
                        v110 = v101;
                    }
                    else
                    {
                        v109 = loop_v87.m_fst;
                        v110 = loop_v87.m_snd;
                    }

                    loop_v87.m_fst = v109;
                    loop_v87.m_snd = v110;
                }

                const size_t v111 = input.m_live.m_voice;
                const size_t v112 = loop_v87.m_fst;
                std::get<0>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v111])) = v75;
                std::get<1>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v111])) = v76;
                std::get<2>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v111])) = v77;
                std::get<3>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v111])) = v78;
                std::get<4>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v111])) = v79;
                std::get<5>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v111])) = v80;
                std::get<1>(state.m_processor.m_stream.m_vocoder.m_voices[v111]) = v112;
                const bool v113 = !v73;
                const bool v114 = (v113 == true);
                bool v130;
                float v131;
                if (v114)
                {
                    const float v115 = (v79 * v80);
                    v130 = true;
                    v131 = v115;
                }
                else
                {
                    const bool v116 = (loop_v87.m_fst < 256);
                    bool v128;
                    float v129;
                    if (v116)
                    {
                        const float v123 = std::get<5>(state.m_processor.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v87.m_fst]);
                        const float v126 = (v123 / input.m_live.m_oversample);
                        const float v127 = (v126 * v80);
                        v128 = true;
                        v129 = v127;
                    }
                    else
                    {
                        v128 = false;
                        v129 = float{};
                    }

                    v130 = v128;
                    v131 = v129;
                }

                v153 = v130;
                v154 = v131;
            }
            else
            {
                const size_t v132 = input.m_live.m_voice;
                const size_t v133 = 256;
                std::get<0>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v132])) = v75;
                std::get<1>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v132])) = v76;
                std::get<2>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v132])) = v77;
                std::get<3>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v132])) = v78;
                std::get<4>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v132])) = v79;
                std::get<5>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v132])) = v80;
                std::get<1>(state.m_processor.m_stream.m_vocoder.m_voices[v132]) = v133;
                const bool v134 = !v73;
                const bool v135 = (v134 == true);
                bool v151;
                float v152;
                if (v135)
                {
                    const float v136 = (v79 * v80);
                    v151 = true;
                    v152 = v136;
                }
                else
                {
                    const bool v137 = (256 < 256);
                    bool v149;
                    float v150;
                    if (v137)
                    {
                        const float v144 = std::get<5>(state.m_processor.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[256]);
                        const float v147 = (v144 / input.m_live.m_oversample);
                        const float v148 = (v147 * v80);
                        v149 = true;
                        v150 = v148;
                    }
                    else
                    {
                        v149 = false;
                        v150 = float{};
                    }

                    v151 = v149;
                    v152 = v150;
                }

                v153 = v151;
                v154 = v152;
            }

            v159 = v153;
            v160 = v154;
            v161 = v153;
        }
        else
        {
            const bool v155 = (v73 == true);
            bool v157;
            float v158;
            if (v155)
            {
                v157 = false;
                v158 = float{};
            }
            else
            {
                const float v156 = (v71 * v72);
                v157 = true;
                v158 = v156;
            }

            v159 = v157;
            v160 = v158;
            v161 = true;
        }

        if (v159)
        {
            state.m_processor.m_baseFrequencies[input.m_live.m_voice] = v160;
        }
        else
        {
        }

        return v161;
    }

};
