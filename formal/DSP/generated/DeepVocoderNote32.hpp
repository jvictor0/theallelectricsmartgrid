#pragma once

// Generated from DSP.SpectralModel.DeepVocoder.note. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct DeepVocoderNote32
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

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
                            std::array<float, 4096> m_table;
                        } m_input;

                        struct
                        {
                            std::array<float, 2048> m_real;
                            std::array<float, 2048> m_imag;
                        } m_analysis;

                        struct
                        {
                            std::array<float, 2048> m_real;
                            std::array<float, 2048> m_imag;
                        } m_synthesis;

                        struct
                        {
                            std::array<float, 4096> m_table;
                        } m_output;

                    } m_transform;

                    struct
                    {
                        std::array<float, 4097> m_real;
                        std::array<float, 4097> m_imag;
                    } m_hann;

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
                    std::array<std::tuple<float, float, float, float, std::tuple<float, size_t>, float, float, size_t>, 512> m_entries;
                } m_atoms;

                size_t m_count;
                std::array<float, 2048> m_residual;
                std::array<float, 2048> m_binLogFrequencies;
                std::array<bool, 256> m_claimed;
            } m_model;

            std::array<size_t, 256> m_previousToCurrent;
        } m_tracker;

        std::array<std::tuple<std::tuple<float, float, float, float, float, float>, size_t>, 9> m_voices;
    };

    struct Input
    {
        size_t m_voice;
        struct
        {
            float m_gainThreshold;
            float m_slopeUp;
            float m_slopeDown;
            float m_pitchPre;
            float m_pitchCenter;
            float m_pitchPost;
        } m_controls;

        bool m_enabled;
        float m_oversample;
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
        if (input.m_enabled)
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
        bool v95;
        float v96;
        if (v3)
        {
            const float v4 = (input.m_controls.m_pitchCenter * input.m_controls.m_pitchPre);
            const size_t v5 = state.m_tracker.m_model.m_count;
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
                const float v14 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v7]);
                const float v15 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v7]);
                const float v17 = (v14 / input.m_oversample);
                const float v18 = (v17 / v4);
                const float v19 = (v4 / v17);
                const bool v20 = (v18 <= v19);
                float v21;
                if (v20)
                {
                    v21 = v19;
                }
                else
                {
                    v21 = v18;
                }

                const bool v22 = (v19 < v18);
                float v23;
                if (v22)
                {
                    v23 = input.m_controls.m_slopeUp;
                }
                else
                {
                    v23 = input.m_controls.m_slopeDown;
                }

                const double v24 = static_cast<double>(v21);
                const double v25 = std::log(v24);
                const double v26 = static_cast<double>(v23);
                const double v27 = (v25 * v26);
                const double v28 = std::exp(v27);
                const float v29 = static_cast<float>(v28);
                const float v30 = (input.m_controls.m_gainThreshold * v29);
                const float v31 = (v15 / v30);
                const bool v32 = (v15 < v30);
                bool v33;
                if (v32)
                {
                    v33 = true;
                }
                else
                {
                    v33 = false;
                }

                const bool v34 = !v33;
                bool v37;
                if (v34)
                {
                    const bool v35 = (loop_v6.m_snd < v31);
                    bool v36;
                    if (v35)
                    {
                        v36 = true;
                    }
                    else
                    {
                        v36 = false;
                    }

                    v37 = v36;
                }
                else
                {
                    v37 = false;
                }

                const bool v38 = (v37 == true);
                size_t v39;
                float v40;
                if (v38)
                {
                    v39 = v7;
                    v40 = v31;
                }
                else
                {
                    v39 = loop_v6.m_fst;
                    v40 = loop_v6.m_snd;
                }

                loop_v6.m_fst = v39;
                loop_v6.m_snd = v40;
            }

            const size_t v41 = input.m_voice;
            const float v42 = input.m_controls.m_gainThreshold;
            const float v43 = input.m_controls.m_slopeUp;
            const float v44 = input.m_controls.m_slopeDown;
            const float v45 = input.m_controls.m_pitchPre;
            const float v46 = input.m_controls.m_pitchCenter;
            const float v47 = input.m_controls.m_pitchPost;
            const size_t v48 = loop_v6.m_fst;
            std::get<0>(std::get<0>(state.m_voices[v41])) = v42;
            std::get<1>(std::get<0>(state.m_voices[v41])) = v43;
            std::get<2>(std::get<0>(state.m_voices[v41])) = v44;
            std::get<3>(std::get<0>(state.m_voices[v41])) = v45;
            std::get<4>(std::get<0>(state.m_voices[v41])) = v46;
            std::get<5>(std::get<0>(state.m_voices[v41])) = v47;
            std::get<1>(state.m_voices[v41]) = v48;
            const bool v49 = !input.m_enabled;
            const bool v50 = (v49 == true);
            bool v66;
            float v67;
            if (v50)
            {
                const float v51 = (input.m_controls.m_pitchCenter * input.m_controls.m_pitchPost);
                v66 = true;
                v67 = v51;
            }
            else
            {
                const bool v52 = (loop_v6.m_fst < 256);
                bool v64;
                float v65;
                if (v52)
                {
                    const float v59 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v6.m_fst]);
                    const float v62 = (v59 / input.m_oversample);
                    const float v63 = (v62 * input.m_controls.m_pitchPost);
                    v64 = true;
                    v65 = v63;
                }
                else
                {
                    v64 = false;
                    v65 = float{};
                }

                v66 = v64;
                v67 = v65;
            }

            v95 = v66;
            v96 = v67;
        }
        else
        {
            const size_t v68 = input.m_voice;
            const float v69 = input.m_controls.m_gainThreshold;
            const float v70 = input.m_controls.m_slopeUp;
            const float v71 = input.m_controls.m_slopeDown;
            const float v72 = input.m_controls.m_pitchPre;
            const float v73 = input.m_controls.m_pitchCenter;
            const float v74 = input.m_controls.m_pitchPost;
            const size_t v75 = 256;
            std::get<0>(std::get<0>(state.m_voices[v68])) = v69;
            std::get<1>(std::get<0>(state.m_voices[v68])) = v70;
            std::get<2>(std::get<0>(state.m_voices[v68])) = v71;
            std::get<3>(std::get<0>(state.m_voices[v68])) = v72;
            std::get<4>(std::get<0>(state.m_voices[v68])) = v73;
            std::get<5>(std::get<0>(state.m_voices[v68])) = v74;
            std::get<1>(state.m_voices[v68]) = v75;
            const bool v76 = !input.m_enabled;
            const bool v77 = (v76 == true);
            bool v93;
            float v94;
            if (v77)
            {
                const float v78 = (input.m_controls.m_pitchCenter * input.m_controls.m_pitchPost);
                v93 = true;
                v94 = v78;
            }
            else
            {
                const bool v79 = (256 < 256);
                bool v91;
                float v92;
                if (v79)
                {
                    const float v86 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[256]);
                    const float v89 = (v86 / input.m_oversample);
                    const float v90 = (v89 * input.m_controls.m_pitchPost);
                    v91 = true;
                    v92 = v90;
                }
                else
                {
                    v91 = false;
                    v92 = float{};
                }

                v93 = v91;
                v94 = v92;
            }

            v95 = v93;
            v96 = v94;
        }

        Output output;
        output.m_present = v95;
        output.m_value = v96;
        return output;
    }

};
