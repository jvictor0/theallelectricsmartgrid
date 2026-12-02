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
        bool v186;
        float v187;
        if (v3)
        {
            const float v4 = (input.m_controls.m_pitchCenter * input.m_controls.m_pitchPre);
            const size_t v22 = state.m_tracker.m_model.m_count;
            struct loop_v28_Type
            {
                size_t m_fst;
                float m_snd;
            };

            [[maybe_unused]] loop_v28_Type loop_v28;
            loop_v28.m_fst = 256;
            loop_v28.m_snd = 0.0f;
            for (std::size_t v29 = 0; v29 < v22; ++v29)
            {
                const float v59 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v29]);
                const float v60 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v29]);
                const float v62 = (v59 / input.m_oversample);
                const float v63 = (v62 / v4);
                const float v64 = (v4 / v62);
                const bool v65 = (v63 <= v64);
                float v66;
                if (v65)
                {
                    v66 = v64;
                }
                else
                {
                    v66 = v63;
                }

                const bool v67 = (v64 < v63);
                float v68;
                if (v67)
                {
                    v68 = input.m_controls.m_slopeUp;
                }
                else
                {
                    v68 = input.m_controls.m_slopeDown;
                }

                const double v69 = static_cast<double>(v66);
                const double v70 = std::log(v69);
                const double v71 = static_cast<double>(v68);
                const double v72 = (v70 * v71);
                const double v73 = std::exp(v72);
                const float v74 = static_cast<float>(v73);
                const float v75 = (input.m_controls.m_gainThreshold * v74);
                const float v76 = (v60 / v75);
                const bool v77 = (v60 < v75);
                bool v78;
                if (v77)
                {
                    v78 = true;
                }
                else
                {
                    v78 = false;
                }

                const bool v79 = !v78;
                bool v82;
                if (v79)
                {
                    const bool v80 = (loop_v28.m_snd < v76);
                    bool v81;
                    if (v80)
                    {
                        v81 = true;
                    }
                    else
                    {
                        v81 = false;
                    }

                    v82 = v81;
                }
                else
                {
                    v82 = false;
                }

                const bool v83 = (v82 == true);
                size_t v84;
                float v85;
                if (v83)
                {
                    v84 = v29;
                    v85 = v76;
                }
                else
                {
                    v84 = loop_v28.m_fst;
                    v85 = loop_v28.m_snd;
                }

                loop_v28.m_fst = v84;
                loop_v28.m_snd = v85;
            }

            const size_t v86 = input.m_voice;
            const float v87 = input.m_controls.m_gainThreshold;
            const float v88 = input.m_controls.m_slopeUp;
            const float v89 = input.m_controls.m_slopeDown;
            const float v90 = input.m_controls.m_pitchPre;
            const float v91 = input.m_controls.m_pitchCenter;
            const float v92 = input.m_controls.m_pitchPost;
            const size_t v93 = loop_v28.m_fst;
            std::get<0>(std::get<0>(state.m_voices[v86])) = v87;
            std::get<1>(std::get<0>(state.m_voices[v86])) = v88;
            std::get<2>(std::get<0>(state.m_voices[v86])) = v89;
            std::get<3>(std::get<0>(state.m_voices[v86])) = v90;
            std::get<4>(std::get<0>(state.m_voices[v86])) = v91;
            std::get<5>(std::get<0>(state.m_voices[v86])) = v92;
            std::get<1>(state.m_voices[v86]) = v93;
            const bool v94 = !input.m_enabled;
            const bool v95 = (v94 == true);
            bool v134;
            float v135;
            if (v95)
            {
                const float v96 = (input.m_controls.m_pitchCenter * input.m_controls.m_pitchPost);
                v134 = true;
                v135 = v96;
            }
            else
            {
                const bool v97 = (loop_v28.m_fst < 256);
                bool v132;
                float v133;
                if (v97)
                {
                    const float v127 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v28.m_fst]);
                    const float v130 = (v127 / input.m_oversample);
                    const float v131 = (v130 * input.m_controls.m_pitchPost);
                    v132 = true;
                    v133 = v131;
                }
                else
                {
                    v132 = false;
                    v133 = float{};
                }

                v134 = v132;
                v135 = v133;
            }

            v186 = v134;
            v187 = v135;
        }
        else
        {
            const size_t v136 = input.m_voice;
            const float v137 = input.m_controls.m_gainThreshold;
            const float v138 = input.m_controls.m_slopeUp;
            const float v139 = input.m_controls.m_slopeDown;
            const float v140 = input.m_controls.m_pitchPre;
            const float v141 = input.m_controls.m_pitchCenter;
            const float v142 = input.m_controls.m_pitchPost;
            const size_t v143 = 256;
            std::get<0>(std::get<0>(state.m_voices[v136])) = v137;
            std::get<1>(std::get<0>(state.m_voices[v136])) = v138;
            std::get<2>(std::get<0>(state.m_voices[v136])) = v139;
            std::get<3>(std::get<0>(state.m_voices[v136])) = v140;
            std::get<4>(std::get<0>(state.m_voices[v136])) = v141;
            std::get<5>(std::get<0>(state.m_voices[v136])) = v142;
            std::get<1>(state.m_voices[v136]) = v143;
            const bool v144 = !input.m_enabled;
            const bool v145 = (v144 == true);
            bool v184;
            float v185;
            if (v145)
            {
                const float v146 = (input.m_controls.m_pitchCenter * input.m_controls.m_pitchPost);
                v184 = true;
                v185 = v146;
            }
            else
            {
                const bool v147 = (256 < 256);
                bool v182;
                float v183;
                if (v147)
                {
                    const float v177 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[256]);
                    const float v180 = (v177 / input.m_oversample);
                    const float v181 = (v180 * input.m_controls.m_pitchPost);
                    v182 = true;
                    v183 = v181;
                }
                else
                {
                    v182 = false;
                    v183 = float{};
                }

                v184 = v182;
                v185 = v183;
            }

            v186 = v184;
            v187 = v185;
        }

        Output output;
        output.m_present = v186;
        output.m_value = v187;
        return output;
    }

};
