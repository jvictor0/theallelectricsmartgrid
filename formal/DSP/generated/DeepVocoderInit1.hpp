#pragma once

// Generated from SmartGridOne.DeepVocoder.init1. Do not edit.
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
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct DeepVocoderInit1
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Number m_attackMinimumHops;
        Number m_decayMinimumHops;
        Number m_initialFrequency;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const Number v0 = input.m_attackMinimumHops;
        const Number v1 = static_cast<Number>(std::is_same_v<Number, float> ? 0xd49a78p-21f : 0x1a934f0979a372p-50);
        const Number v2 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v3 = input.m_attackMinimumHops;
        const Number v4 = input.m_decayMinimumHops;
        const Number v5 = static_cast<Number>(std::is_same_v<Number, float> ? 0xdd053fp-21f : 0x1ba0a7eda4c113p-50);
        const Number v6 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v7 = input.m_decayMinimumHops;
        std::array<std::tuple<std::tuple<std::tuple<Number, Number>, std::tuple<Number, Number>, std::tuple<Number, Number>, std::tuple<Number, Number>>, Number, Number>, 9> v8;
        for (std::size_t v9 = 0; v9 < 9; ++v9)
        {
            std::get<0>(std::get<0>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<1>(std::get<0>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62);
            std::get<0>(std::get<1>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<1>(std::get<1>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56);
            std::get<0>(std::get<2>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<1>(std::get<2>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56);
            std::get<0>(std::get<3>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<1>(std::get<3>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56);
            std::get<1>(v8[v9]) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<2>(v8[v9]) = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
        }

        const bool v10 = false;
        const size_t v11 = 64;
        const Number v14 = input.m_initialFrequency;
        for (std::size_t v15 = 0; v15 < 9; ++v15)
        {
            state.m_processor.m_baseFrequencies[v15] = v14;
        }

        state.m_processor.m_tracking.m_up.m_range.m_minimum = v0;
        state.m_processor.m_tracking.m_up.m_range.m_logRatio = v1;
        state.m_processor.m_tracking.m_up.m_cache.m_previous = v2;
        state.m_processor.m_tracking.m_up.m_cache.m_mapped = v3;
        state.m_processor.m_tracking.m_down.m_range.m_minimum = v4;
        state.m_processor.m_tracking.m_down.m_range.m_logRatio = v5;
        state.m_processor.m_tracking.m_down.m_cache.m_previous = v6;
        state.m_processor.m_tracking.m_down.m_cache.m_mapped = v7;
        state.m_processor.m_voices = v8;
        state.m_processor.m_enabled = v10;
        state.m_processor.m_budget = v11;
        const size_t v16 = 0;
        const size_t v17 = 0;
        for (std::size_t v18 = 0; v18 < 4096; ++v18)
        {
            state.m_processor.m_stream.m_capture.m_history[v18] = 0.0f;
        }

        state.m_processor.m_stream.m_capture.m_clock.m_hostIndex = v16;
        state.m_processor.m_stream.m_capture.m_clock.m_subSample = v17;
        std::array<std::tuple<std::tuple<Number, Number, Number, Number, Number, Number>, size_t>, 9> v19;
        for (std::size_t v20 = 0; v20 < 9; ++v20)
        {
            std::get<0>(std::get<0>(v19[v20])) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<1>(std::get<0>(v19[v20])) = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            std::get<2>(std::get<0>(v19[v20])) = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            std::get<3>(std::get<0>(v19[v20])) = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            std::get<4>(std::get<0>(v19[v20])) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<5>(std::get<0>(v19[v20])) = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            std::get<1>(v19[v20]) = 256;
        }

        state.m_processor.m_stream.m_vocoder.m_voices = v19;
        const size_t v21 = 0;
        state.m_processor.m_stream.m_vocoder.m_tracker.m_model.m_count = v21;
    }

};
