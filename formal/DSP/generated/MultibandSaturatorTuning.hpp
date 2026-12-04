#pragma once

// Generated from DSP.MultibandSaturator.Runtime.tuneShared. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct MultibandSaturatorTuning
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        struct
        {
            struct
            {
                struct
                {
                    float m_g;
                    float m_k;
                } m_snapshot;

                float m_a1;
                float m_a2;
                float m_a3;
            } m_low;

            struct
            {
                struct
                {
                    float m_g;
                    float m_k;
                } m_snapshot;

                float m_a1;
                float m_a2;
                float m_a3;
            } m_middle;

            struct
            {
                struct
                {
                    float m_g;
                    float m_k;
                } m_snapshot;

                float m_a1;
                float m_a2;
                float m_a3;
            } m_high;

        } m_bank;

        std::array<float, 4> m_bandGain;
        float m_masterGain;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        Vector v0{};
        for (std::size_t v1 = 0; v1 < Size; ++v1)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v0[v1] = input.m_bank.m_low.m_snapshot.m_g;
        }

        Vector v2{};
        for (std::size_t v3 = 0; v3 < Size; ++v3)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v2[v3] = input.m_bank.m_low.m_snapshot.m_k;
        }

        Vector v4{};
        for (std::size_t v5 = 0; v5 < Size; ++v5)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v4[v5] = input.m_bank.m_low.m_a1;
        }

        Vector v6{};
        for (std::size_t v7 = 0; v7 < Size; ++v7)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v6[v7] = input.m_bank.m_low.m_a2;
        }

        Vector v8{};
        for (std::size_t v9 = 0; v9 < Size; ++v9)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v8[v9] = input.m_bank.m_low.m_a3;
        }

        Vector v10{};
        for (std::size_t v11 = 0; v11 < Size; ++v11)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v10[v11] = input.m_bank.m_middle.m_snapshot.m_g;
        }

        Vector v12{};
        for (std::size_t v13 = 0; v13 < Size; ++v13)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v12[v13] = input.m_bank.m_middle.m_snapshot.m_k;
        }

        Vector v14{};
        for (std::size_t v15 = 0; v15 < Size; ++v15)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v14[v15] = input.m_bank.m_middle.m_a1;
        }

        Vector v16{};
        for (std::size_t v17 = 0; v17 < Size; ++v17)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v16[v17] = input.m_bank.m_middle.m_a2;
        }

        Vector v18{};
        for (std::size_t v19 = 0; v19 < Size; ++v19)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v18[v19] = input.m_bank.m_middle.m_a3;
        }

        Vector v20{};
        for (std::size_t v21 = 0; v21 < Size; ++v21)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v20[v21] = input.m_bank.m_high.m_snapshot.m_g;
        }

        Vector v22{};
        for (std::size_t v23 = 0; v23 < Size; ++v23)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v22[v23] = input.m_bank.m_high.m_snapshot.m_k;
        }

        Vector v24{};
        for (std::size_t v25 = 0; v25 < Size; ++v25)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v24[v25] = input.m_bank.m_high.m_a1;
        }

        Vector v26{};
        for (std::size_t v27 = 0; v27 < Size; ++v27)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v26[v27] = input.m_bank.m_high.m_a2;
        }

        Vector v28{};
        for (std::size_t v29 = 0; v29 < Size; ++v29)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v28[v29] = input.m_bank.m_high.m_a3;
        }

        Vector v30{};
        for (std::size_t v31 = 0; v31 < Size; ++v31)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v30[v31] = input.m_bandGain[0];
        }

        Vector v32{};
        for (std::size_t v33 = 0; v33 < Size; ++v33)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v32[v33] = input.m_bandGain[1];
        }

        Vector v34{};
        for (std::size_t v35 = 0; v35 < Size; ++v35)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v34[v35] = input.m_bandGain[2];
        }

        Vector v36{};
        for (std::size_t v37 = 0; v37 < Size; ++v37)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v36[v37] = input.m_bandGain[3];
        }

        Vector v38{};
        for (std::size_t v39 = 0; v39 < Size; ++v39)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v38[v39] = input.m_masterGain;
        }

        state.m_state.m_splitter.m_tree.m_first.m_k = v12;
        state.m_state.m_splitter.m_tree.m_first.m_a1 = v14;
        state.m_state.m_splitter.m_tree.m_first.m_a2 = v16;
        state.m_state.m_splitter.m_tree.m_first.m_a3 = v18;
        state.m_state.m_splitter.m_tree.m_second.m_k = v12;
        state.m_state.m_splitter.m_tree.m_second.m_a1 = v14;
        state.m_state.m_splitter.m_tree.m_second.m_a2 = v16;
        state.m_state.m_splitter.m_tree.m_second.m_a3 = v18;
        state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_k = v22;
        state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a1 = v24;
        state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2 = v26;
        state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a3 = v28;
        state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_k = v2;
        state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a1 = v4;
        state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2 = v6;
        state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a3 = v8;
        state.m_state.m_splitter.m_tree.m_low.m_first.m_k = v2;
        state.m_state.m_splitter.m_tree.m_low.m_first.m_a1 = v4;
        state.m_state.m_splitter.m_tree.m_low.m_first.m_a2 = v6;
        state.m_state.m_splitter.m_tree.m_low.m_first.m_a3 = v8;
        state.m_state.m_splitter.m_tree.m_low.m_second.m_k = v2;
        state.m_state.m_splitter.m_tree.m_low.m_second.m_a1 = v4;
        state.m_state.m_splitter.m_tree.m_low.m_second.m_a2 = v6;
        state.m_state.m_splitter.m_tree.m_low.m_second.m_a3 = v8;
        state.m_state.m_splitter.m_tree.m_high.m_first.m_k = v22;
        state.m_state.m_splitter.m_tree.m_high.m_first.m_a1 = v24;
        state.m_state.m_splitter.m_tree.m_high.m_first.m_a2 = v26;
        state.m_state.m_splitter.m_tree.m_high.m_first.m_a3 = v28;
        state.m_state.m_splitter.m_tree.m_high.m_second.m_k = v22;
        state.m_state.m_splitter.m_tree.m_high.m_second.m_a1 = v24;
        state.m_state.m_splitter.m_tree.m_high.m_second.m_a2 = v26;
        state.m_state.m_splitter.m_tree.m_high.m_second.m_a3 = v28;
        state.m_state.m_bandGain[0] = v30;
        state.m_state.m_bandGain[1] = v32;
        state.m_state.m_bandGain[2] = v34;
        state.m_state.m_bandGain[3] = v36;
        state.m_state.m_masterGain = v38;
    }

};
