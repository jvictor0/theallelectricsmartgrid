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
        Vector v53{};
        for (std::size_t v54 = 0; v54 < Size; ++v54)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v53[v54] = input.m_bank.m_middle.m_snapshot.m_g;
        }

        Vector v55{};
        for (std::size_t v56 = 0; v56 < Size; ++v56)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v55[v56] = input.m_bank.m_middle.m_snapshot.m_k;
        }

        Vector v57{};
        for (std::size_t v58 = 0; v58 < Size; ++v58)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v57[v58] = input.m_bank.m_middle.m_a1;
        }

        Vector v59{};
        for (std::size_t v60 = 0; v60 < Size; ++v60)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v59[v60] = input.m_bank.m_middle.m_a2;
        }

        Vector v61{};
        for (std::size_t v62 = 0; v62 < Size; ++v62)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v61[v62] = input.m_bank.m_middle.m_a3;
        }

        Vector v63{};
        for (std::size_t v64 = 0; v64 < Size; ++v64)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v63[v64] = input.m_bank.m_low.m_snapshot.m_g;
        }

        Vector v65{};
        for (std::size_t v66 = 0; v66 < Size; ++v66)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v65[v66] = input.m_bank.m_low.m_snapshot.m_k;
        }

        Vector v67{};
        for (std::size_t v68 = 0; v68 < Size; ++v68)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v67[v68] = input.m_bank.m_low.m_a1;
        }

        Vector v69{};
        for (std::size_t v70 = 0; v70 < Size; ++v70)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v69[v70] = input.m_bank.m_low.m_a2;
        }

        Vector v71{};
        for (std::size_t v72 = 0; v72 < Size; ++v72)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v71[v72] = input.m_bank.m_low.m_a3;
        }

        Vector v73{};
        for (std::size_t v74 = 0; v74 < Size; ++v74)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v73[v74] = input.m_bank.m_high.m_snapshot.m_g;
        }

        Vector v75{};
        for (std::size_t v76 = 0; v76 < Size; ++v76)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v75[v76] = input.m_bank.m_high.m_snapshot.m_k;
        }

        Vector v77{};
        for (std::size_t v78 = 0; v78 < Size; ++v78)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v77[v78] = input.m_bank.m_high.m_a1;
        }

        Vector v79{};
        for (std::size_t v80 = 0; v80 < Size; ++v80)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v79[v80] = input.m_bank.m_high.m_a2;
        }

        Vector v81{};
        for (std::size_t v82 = 0; v82 < Size; ++v82)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v81[v82] = input.m_bank.m_high.m_a3;
        }

        Vector v83{};
        for (std::size_t v84 = 0; v84 < Size; ++v84)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v83[v84] = input.m_bandGain[0];
        }

        Vector v85{};
        for (std::size_t v86 = 0; v86 < Size; ++v86)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v85[v86] = input.m_bandGain[1];
        }

        Vector v87{};
        for (std::size_t v88 = 0; v88 < Size; ++v88)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v87[v88] = input.m_bandGain[2];
        }

        Vector v89{};
        for (std::size_t v90 = 0; v90 < Size; ++v90)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v89[v90] = input.m_bandGain[3];
        }

        Vector v91{};
        for (std::size_t v92 = 0; v92 < Size; ++v92)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v91[v92] = input.m_masterGain;
        }

        state.m_state.m_splitter.m_tree.m_first.m_k = v55;
        state.m_state.m_splitter.m_tree.m_first.m_a1 = v57;
        state.m_state.m_splitter.m_tree.m_first.m_a2 = v59;
        state.m_state.m_splitter.m_tree.m_first.m_a3 = v61;
        state.m_state.m_splitter.m_tree.m_second.m_k = v55;
        state.m_state.m_splitter.m_tree.m_second.m_a1 = v57;
        state.m_state.m_splitter.m_tree.m_second.m_a2 = v59;
        state.m_state.m_splitter.m_tree.m_second.m_a3 = v61;
        state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_k = v75;
        state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a1 = v77;
        state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2 = v79;
        state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a3 = v81;
        state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_k = v65;
        state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a1 = v67;
        state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2 = v69;
        state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a3 = v71;
        state.m_state.m_splitter.m_tree.m_low.m_first.m_k = v65;
        state.m_state.m_splitter.m_tree.m_low.m_first.m_a1 = v67;
        state.m_state.m_splitter.m_tree.m_low.m_first.m_a2 = v69;
        state.m_state.m_splitter.m_tree.m_low.m_first.m_a3 = v71;
        state.m_state.m_splitter.m_tree.m_low.m_second.m_k = v65;
        state.m_state.m_splitter.m_tree.m_low.m_second.m_a1 = v67;
        state.m_state.m_splitter.m_tree.m_low.m_second.m_a2 = v69;
        state.m_state.m_splitter.m_tree.m_low.m_second.m_a3 = v71;
        state.m_state.m_splitter.m_tree.m_high.m_first.m_k = v75;
        state.m_state.m_splitter.m_tree.m_high.m_first.m_a1 = v77;
        state.m_state.m_splitter.m_tree.m_high.m_first.m_a2 = v79;
        state.m_state.m_splitter.m_tree.m_high.m_first.m_a3 = v81;
        state.m_state.m_splitter.m_tree.m_high.m_second.m_k = v75;
        state.m_state.m_splitter.m_tree.m_high.m_second.m_a1 = v77;
        state.m_state.m_splitter.m_tree.m_high.m_second.m_a2 = v79;
        state.m_state.m_splitter.m_tree.m_high.m_second.m_a3 = v81;
        state.m_state.m_bandGain[0] = v83;
        state.m_state.m_bandGain[1] = v85;
        state.m_state.m_bandGain[2] = v87;
        state.m_state.m_bandGain[3] = v89;
        state.m_state.m_masterGain = v91;
    }

};
