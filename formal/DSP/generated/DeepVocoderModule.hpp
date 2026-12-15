#pragma once

// Generated from SmartGridOne.DeepVocoder.capture4. Do not edit.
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
#include "DeepVocoderOwnedHop4.hpp"
struct DeepVocoderModule
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        struct
        {
            std::array<float, 9> m_baseFrequencies;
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
                                std::array<std::tuple<float, float, float, float, std::tuple<float, size_t>, float, float, size_t>, 512> m_entries;
                            } m_atoms;

                            size_t m_count;
                            std::array<bool, 256> m_claimed;
                        } m_model;

                    } m_tracker;

                    std::array<std::tuple<std::tuple<float, float, float, float, float, float>, size_t>, 9> m_voices;
                } m_vocoder;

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

            struct
            {
                struct
                {
                    struct
                    {
                        float m_minimum;
                        float m_logRatio;
                    } m_range;

                    struct
                    {
                        float m_previous;
                        float m_mapped;
                    } m_cache;

                } m_up;

                struct
                {
                    struct
                    {
                        float m_minimum;
                        float m_logRatio;
                    } m_range;

                    struct
                    {
                        float m_previous;
                        float m_mapped;
                    } m_cache;

                } m_down;

            } m_tracking;

            std::array<std::tuple<std::tuple<std::tuple<float, float>, std::tuple<float, float>, std::tuple<float, float>, std::tuple<float, float>>, float, float>, 9> m_voices;
            bool m_enabled;
            size_t m_budget;
        } m_processor;

    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            float m_sample;
            bool m_enabled;
            struct
            {
                const Borrowed1& m_value;
            } m_window;

            struct
            {
                const Borrowed2& m_value;
            } m_kernel;

        } m_live;

    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2>
    static void Process(State& state, [[maybe_unused]] const Input<EncoderReader, Borrowed1, Borrowed2>& input)
    {
        const bool v0 = (state.m_processor.m_tracking.m_up.m_cache.m_previous == input.m_encoders.m_getValue[459]);
        const bool v1 = !v0;
        const bool v2 = (v1 == true);
        [[maybe_unused]] float v8;
        if (v2)
        {
            const float v3 = (input.m_encoders.m_getValue[459] * state.m_processor.m_tracking.m_up.m_range.m_logRatio);
            const float v4 = MultiChannelNumber<float, 1>::Splat(v3).Exp2()[0];
            const float v5 = (v4 * state.m_processor.m_tracking.m_up.m_range.m_minimum);
            const float v6 = input.m_encoders.m_getValue[459];
            state.m_processor.m_tracking.m_up.m_cache.m_previous = v6;
            state.m_processor.m_tracking.m_up.m_cache.m_mapped = v5;
            v8 = v5;
        }
        else
        {
            const float v7 = state.m_processor.m_tracking.m_up.m_cache.m_mapped;
            v8 = v7;
        }

        const bool v9 = (state.m_processor.m_tracking.m_down.m_cache.m_previous == input.m_encoders.m_getValue[462]);
        const bool v10 = !v9;
        const bool v11 = (v10 == true);
        [[maybe_unused]] float v17;
        if (v11)
        {
            const float v12 = (input.m_encoders.m_getValue[462] * state.m_processor.m_tracking.m_down.m_range.m_logRatio);
            const float v13 = MultiChannelNumber<float, 1>::Splat(v12).Exp2()[0];
            const float v14 = (v13 * state.m_processor.m_tracking.m_down.m_range.m_minimum);
            const float v15 = input.m_encoders.m_getValue[462];
            state.m_processor.m_tracking.m_down.m_cache.m_previous = v15;
            state.m_processor.m_tracking.m_down.m_cache.m_mapped = v14;
            v17 = v14;
        }
        else
        {
            const float v16 = state.m_processor.m_tracking.m_down.m_cache.m_mapped;
            v17 = v16;
        }

        const float v18 = state.m_processor.m_tracking.m_up.m_range.m_minimum;
        const float v19 = state.m_processor.m_tracking.m_up.m_range.m_logRatio;
        const float v20 = state.m_processor.m_tracking.m_up.m_cache.m_mapped;
        const float v21 = state.m_processor.m_tracking.m_down.m_range.m_minimum;
        const float v22 = state.m_processor.m_tracking.m_down.m_range.m_logRatio;
        const float v23 = state.m_processor.m_tracking.m_down.m_cache.m_mapped;
        state.m_processor.m_tracking.m_up.m_range.m_minimum = v18;
        state.m_processor.m_tracking.m_up.m_range.m_logRatio = v19;
        state.m_processor.m_tracking.m_up.m_cache.m_mapped = v20;
        state.m_processor.m_tracking.m_down.m_range.m_minimum = v21;
        state.m_processor.m_tracking.m_down.m_range.m_logRatio = v22;
        state.m_processor.m_tracking.m_down.m_cache.m_mapped = v23;
        const bool v24 = input.m_live.m_enabled;
        state.m_processor.m_enabled = v24;
        const float v25 = (state.m_processor.m_decimator.m_first.m_first.m_coefficients.m_gain * input.m_live.m_sample);
        const float v26 = (v25 + state.m_processor.m_decimator.m_first.m_first.m_delay1);
        const float v27 = (v25 + v25);
        const float v28 = (v27 + state.m_processor.m_decimator.m_first.m_first.m_delay2);
        const float v29 = std::fma(state.m_processor.m_decimator.m_first.m_first.m_coefficients.m_feedback1, v26, v28);
        const float v30 = std::fma(state.m_processor.m_decimator.m_first.m_first.m_coefficients.m_feedback2, v26, v25);
        const float v31 = (state.m_processor.m_decimator.m_first.m_second.m_coefficients.m_gain * v26);
        const float v32 = (v31 + state.m_processor.m_decimator.m_first.m_second.m_delay1);
        const float v33 = (v31 + v31);
        const float v34 = (v33 + state.m_processor.m_decimator.m_first.m_second.m_delay2);
        const float v35 = std::fma(state.m_processor.m_decimator.m_first.m_second.m_coefficients.m_feedback1, v32, v34);
        const float v36 = std::fma(state.m_processor.m_decimator.m_first.m_second.m_coefficients.m_feedback2, v32, v31);
        const float v37 = (state.m_processor.m_decimator.m_second.m_first.m_coefficients.m_gain * v32);
        const float v38 = (v37 + state.m_processor.m_decimator.m_second.m_first.m_delay1);
        const float v39 = (v37 + v37);
        const float v40 = (v39 + state.m_processor.m_decimator.m_second.m_first.m_delay2);
        const float v41 = std::fma(state.m_processor.m_decimator.m_second.m_first.m_coefficients.m_feedback1, v38, v40);
        const float v42 = std::fma(state.m_processor.m_decimator.m_second.m_first.m_coefficients.m_feedback2, v38, v37);
        const float v43 = (state.m_processor.m_decimator.m_second.m_second.m_coefficients.m_gain * v38);
        const float v44 = (v43 + state.m_processor.m_decimator.m_second.m_second.m_delay1);
        const float v45 = (v43 + v43);
        const float v46 = (v45 + state.m_processor.m_decimator.m_second.m_second.m_delay2);
        const float v47 = std::fma(state.m_processor.m_decimator.m_second.m_second.m_coefficients.m_feedback1, v44, v46);
        const float v48 = std::fma(state.m_processor.m_decimator.m_second.m_second.m_coefficients.m_feedback2, v44, v43);
        state.m_processor.m_decimator.m_first.m_first.m_delay1 = v29;
        state.m_processor.m_decimator.m_first.m_first.m_delay2 = v30;
        state.m_processor.m_decimator.m_first.m_second.m_delay1 = v35;
        state.m_processor.m_decimator.m_first.m_second.m_delay2 = v36;
        state.m_processor.m_decimator.m_second.m_first.m_delay1 = v41;
        state.m_processor.m_decimator.m_second.m_first.m_delay2 = v42;
        state.m_processor.m_decimator.m_second.m_second.m_delay1 = v47;
        state.m_processor.m_decimator.m_second.m_second.m_delay2 = v48;
        const size_t v49 = state.m_processor.m_stream.m_capture.m_clock.m_hostIndex;
        const size_t v50 = state.m_processor.m_stream.m_capture.m_clock.m_subSample;
        const bool v52 = (v50 < 3);
        bool v61;
        if (v52)
        {
            const size_t v53 = (static_cast<size_t>(v50) + static_cast<size_t>(1));
            state.m_processor.m_stream.m_capture.m_clock.m_subSample = v53;
            v61 = false;
        }
        else
        {
            const bool v54 = (v49 < 4095);
            size_t v56;
            if (v54)
            {
                const size_t v55 = (static_cast<size_t>(v49) + static_cast<size_t>(1));
                v56 = v55;
            }
            else
            {
                v56 = 0;
            }

            const size_t v57 = 0;
            state.m_processor.m_stream.m_capture.m_history[v49] = v44;
            state.m_processor.m_stream.m_capture.m_clock.m_hostIndex = v56;
            state.m_processor.m_stream.m_capture.m_clock.m_subSample = v57;
            const size_t v58 = (static_cast<size_t>(v56) % static_cast<size_t>(1024));
            const bool v59 = (v58 == 0);
            bool v60;
            if (v59)
            {
                v60 = true;
            }
            else
            {
                v60 = false;
            }

            v61 = v60;
        }

        const bool v62 = (v61 == true);
        if (v62)
        {
            DeepVocoderOwnedHop4::Process(state.m_processor, input.m_live);
        }
        else
        {
        }

    }

};
