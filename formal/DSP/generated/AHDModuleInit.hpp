#pragma once

// Generated from SmartGridOne.Envelope.initMono. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "AHDVoiceInit.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct AHDModuleInit
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        bool m_excitation;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const bool v0 = (input.m_excitation == true);
        Number v1;
        if (v0)
        {
            v1 = static_cast<Number>(std::is_same_v<Number, float> ? 0xe9c116p-20f : 0x1d3822c0000000p-49);
        }
        else
        {
            v1 = static_cast<Number>(std::is_same_v<Number, float> ? 0xb49a78p-20f : 0x16934f00000000p-49);
        }

        const bool v2 = (input.m_excitation == true);
        Number v3;
        if (v2)
        {
            v3 = static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-23f : 0x199999a0000000p-52);
        }
        else
        {
            v3 = static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-25f : 0x199999a0000000p-54);
        }

        const bool v4 = (input.m_excitation == true);
        Number v5;
        if (v4)
        {
            v5 = static_cast<Number>(std::is_same_v<Number, float> ? 0xc49a78p-20f : 0x18934f00000000p-49);
        }
        else
        {
            v5 = static_cast<Number>(std::is_same_v<Number, float> ? 0x9f73dap-20f : 0x13ee7b40000000p-49);
        }

        const bool v6 = (input.m_excitation == true);
        Number v7;
        if (v6)
        {
            v7 = static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-23f : 0x199999a0000000p-52);
        }
        else
        {
            v7 = static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-25f : 0x199999a0000000p-54);
        }

        const Number v8 = static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-23f : 0x199999a0000000p-52);
        const Number v9 = static_cast<Number>(std::is_same_v<Number, float> ? 0x9e88c7p-20f : 0x13d118e0000000p-49);
        const Number v10 = static_cast<Number>(std::is_same_v<Number, float> ? 0xf00000p-14f : 0x1e000000000000p-43);
        const Number v11 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v12 = static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-23f : 0x199999a0000000p-52);
        const Number v13 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v14 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v15 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        state.m_processor.m_mapping.m_ranges.m_attackMin = v8;
        state.m_processor.m_mapping.m_ranges.m_attackLogRatio = v1;
        state.m_processor.m_mapping.m_ranges.m_decayMin = v3;
        state.m_processor.m_mapping.m_ranges.m_decayLogRatio = v5;
        state.m_processor.m_mapping.m_ranges.m_holdLogBase = v9;
        state.m_processor.m_mapping.m_ranges.m_holdDenominator = v10;
        state.m_processor.m_mapping.m_attack.m_previous = v11;
        state.m_processor.m_mapping.m_attack.m_mapped = v12;
        state.m_processor.m_mapping.m_hold.m_previous = v13;
        state.m_processor.m_mapping.m_hold.m_mapped = v14;
        state.m_processor.m_mapping.m_decay.m_previous = v15;
        state.m_processor.m_mapping.m_decay.m_mapped = v7;
        AHDVoiceInit::Process(state.m_processor.m_core);
    }

};
