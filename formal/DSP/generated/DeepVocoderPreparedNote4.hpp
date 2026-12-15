#pragma once

// Generated from SmartGridOne.DeepVocoder.note4. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "FourierStorage.hpp"
#include "DeepVocoderThreshold32.hpp"
struct DeepVocoderPreparedNote4
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        struct
        {
            size_t m_voice;
            bool m_enabled;
            float m_oversample;
        } m_signal;

        struct
        {
            float m_gainThreshold;
            float m_slopeUp;
            float m_slopeDown;
            float m_pitchPre;
            float m_pitchCenter;
            float m_pitchPost;
        } m_controls;

    };

    struct Output
    {
        bool m_present;
        float m_value;
    };

    template<typename State>
    static Output Process(State& state, [[maybe_unused]] const Input& input)
    {
        bool v2;
        if (input.m_signal.m_enabled)
        {
            const bool v0 = (0.0f < input.m_controls.m_pitchCenter);
            bool v1;
            if (v0)
            {
                v1 = true;
            }
            else
            {
                v1 = false;
            }

            v2 = v1;
        }
        else
        {
            v2 = false;
        }

        const bool v3 = (v2 == true);
        bool v84;
        float v85;
        if (v3)
        {
            const float v4 = (input.m_controls.m_pitchCenter * input.m_controls.m_pitchPre);
            const size_t v5 = state.m_processor.m_stream.m_vocoder.m_tracker.m_model.m_count;
            struct loop_v6_Type
            {
                size_t m_fst;
                float m_snd;
            };

            [[maybe_unused]] loop_v6_Type loop_v6;
            loop_v6.m_fst = 256;
            loop_v6.m_snd = 0.0f;
            for (std::size_t v7 = 0; v7 < v5; ++v7)
            {
                const float v14 = std::get<5>(state.m_processor.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v7]);
                const float v15 = std::get<6>(state.m_processor.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v7]);
                const float v17 = (v14 / input.m_signal.m_oversample);
                DeepVocoderThreshold32::Input v18;
                v18.m_center = v4;
                v18.m_frequency = v17;
                v18.m_slopeUp = input.m_controls.m_slopeUp;
                v18.m_slopeDown = input.m_controls.m_slopeDown;
                v18.m_gain = input.m_controls.m_gainThreshold;
                [[maybe_unused]] const auto v19 = DeepVocoderThreshold32::Evaluate(v18);
                const float v20 = (v15 / v19);
                const bool v21 = (v15 < v19);
                bool v22;
                if (v21)
                {
                    v22 = true;
                }
                else
                {
                    v22 = false;
                }

                const bool v23 = !v22;
                bool v26;
                if (v23)
                {
                    const bool v24 = (loop_v6.m_snd < v20);
                    bool v25;
                    if (v24)
                    {
                        v25 = true;
                    }
                    else
                    {
                        v25 = false;
                    }

                    v26 = v25;
                }
                else
                {
                    v26 = false;
                }

                const bool v27 = (v26 == true);
                size_t v28;
                float v29;
                if (v27)
                {
                    v28 = v7;
                    v29 = v20;
                }
                else
                {
                    v28 = loop_v6.m_fst;
                    v29 = loop_v6.m_snd;
                }

                loop_v6.m_fst = v28;
                loop_v6.m_snd = v29;
            }

            const size_t v30 = input.m_signal.m_voice;
            const float v31 = input.m_controls.m_gainThreshold;
            const float v32 = input.m_controls.m_slopeUp;
            const float v33 = input.m_controls.m_slopeDown;
            const float v34 = input.m_controls.m_pitchPre;
            const float v35 = input.m_controls.m_pitchCenter;
            const float v36 = input.m_controls.m_pitchPost;
            const size_t v37 = loop_v6.m_fst;
            std::get<0>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v30])) = v31;
            std::get<1>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v30])) = v32;
            std::get<2>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v30])) = v33;
            std::get<3>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v30])) = v34;
            std::get<4>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v30])) = v35;
            std::get<5>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v30])) = v36;
            std::get<1>(state.m_processor.m_stream.m_vocoder.m_voices[v30]) = v37;
            const bool v38 = !input.m_signal.m_enabled;
            const bool v39 = (v38 == true);
            bool v55;
            float v56;
            if (v39)
            {
                const float v40 = (input.m_controls.m_pitchCenter * input.m_controls.m_pitchPost);
                v55 = true;
                v56 = v40;
            }
            else
            {
                const bool v41 = (loop_v6.m_fst < 256);
                bool v53;
                float v54;
                if (v41)
                {
                    const float v48 = std::get<5>(state.m_processor.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v6.m_fst]);
                    const float v51 = (v48 / input.m_signal.m_oversample);
                    const float v52 = (v51 * input.m_controls.m_pitchPost);
                    v53 = true;
                    v54 = v52;
                }
                else
                {
                    v53 = false;
                    v54 = float{};
                }

                v55 = v53;
                v56 = v54;
            }

            v84 = v55;
            v85 = v56;
        }
        else
        {
            const size_t v57 = input.m_signal.m_voice;
            const float v58 = input.m_controls.m_gainThreshold;
            const float v59 = input.m_controls.m_slopeUp;
            const float v60 = input.m_controls.m_slopeDown;
            const float v61 = input.m_controls.m_pitchPre;
            const float v62 = input.m_controls.m_pitchCenter;
            const float v63 = input.m_controls.m_pitchPost;
            const size_t v64 = 256;
            std::get<0>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v57])) = v58;
            std::get<1>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v57])) = v59;
            std::get<2>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v57])) = v60;
            std::get<3>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v57])) = v61;
            std::get<4>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v57])) = v62;
            std::get<5>(std::get<0>(state.m_processor.m_stream.m_vocoder.m_voices[v57])) = v63;
            std::get<1>(state.m_processor.m_stream.m_vocoder.m_voices[v57]) = v64;
            const bool v65 = !input.m_signal.m_enabled;
            const bool v66 = (v65 == true);
            bool v82;
            float v83;
            if (v66)
            {
                const float v67 = (input.m_controls.m_pitchCenter * input.m_controls.m_pitchPost);
                v82 = true;
                v83 = v67;
            }
            else
            {
                const bool v68 = (256 < 256);
                bool v80;
                float v81;
                if (v68)
                {
                    const float v75 = std::get<5>(state.m_processor.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[256]);
                    const float v78 = (v75 / input.m_signal.m_oversample);
                    const float v79 = (v78 * input.m_controls.m_pitchPost);
                    v80 = true;
                    v81 = v79;
                }
                else
                {
                    v80 = false;
                    v81 = float{};
                }

                v82 = v80;
                v83 = v81;
            }

            v84 = v82;
            v85 = v83;
        }

        Output output;
        output.m_present = v84;
        output.m_value = v85;
        return output;
    }

};
