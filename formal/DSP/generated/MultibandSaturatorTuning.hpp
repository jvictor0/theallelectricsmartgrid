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
        Vector v64{};
        for (std::size_t v65 = 0; v65 < Size; ++v65)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v64[v65] = input.m_bank.m_middle.m_snapshot.m_g;
        }

        Vector v66{};
        for (std::size_t v67 = 0; v67 < Size; ++v67)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v66[v67] = input.m_bank.m_middle.m_snapshot.m_k;
        }

        Vector v68{};
        for (std::size_t v69 = 0; v69 < Size; ++v69)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v68[v69] = input.m_bank.m_middle.m_a1;
        }

        Vector v70{};
        for (std::size_t v71 = 0; v71 < Size; ++v71)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v70[v71] = input.m_bank.m_middle.m_a2;
        }

        Vector v72{};
        for (std::size_t v73 = 0; v73 < Size; ++v73)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v72[v73] = input.m_bank.m_middle.m_a3;
        }

        Vector v74{};
        for (std::size_t v75 = 0; v75 < Size; ++v75)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v74[v75] = input.m_bank.m_low.m_snapshot.m_g;
        }

        Vector v76{};
        for (std::size_t v77 = 0; v77 < Size; ++v77)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v76[v77] = input.m_bank.m_low.m_snapshot.m_k;
        }

        Vector v78{};
        for (std::size_t v79 = 0; v79 < Size; ++v79)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v78[v79] = input.m_bank.m_low.m_a1;
        }

        Vector v80{};
        for (std::size_t v81 = 0; v81 < Size; ++v81)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v80[v81] = input.m_bank.m_low.m_a2;
        }

        Vector v82{};
        for (std::size_t v83 = 0; v83 < Size; ++v83)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v82[v83] = input.m_bank.m_low.m_a3;
        }

        Vector v84{};
        for (std::size_t v85 = 0; v85 < Size; ++v85)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v84[v85] = input.m_bank.m_high.m_snapshot.m_g;
        }

        Vector v86{};
        for (std::size_t v87 = 0; v87 < Size; ++v87)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v86[v87] = input.m_bank.m_high.m_snapshot.m_k;
        }

        Vector v88{};
        for (std::size_t v89 = 0; v89 < Size; ++v89)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v88[v89] = input.m_bank.m_high.m_a1;
        }

        Vector v90{};
        for (std::size_t v91 = 0; v91 < Size; ++v91)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v90[v91] = input.m_bank.m_high.m_a2;
        }

        Vector v92{};
        for (std::size_t v93 = 0; v93 < Size; ++v93)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v92[v93] = input.m_bank.m_high.m_a3;
        }

        Vector v94{};
        for (std::size_t v95 = 0; v95 < Size; ++v95)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v94[v95] = input.m_bandGain[0];
        }

        Vector v96{};
        for (std::size_t v97 = 0; v97 < Size; ++v97)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v96[v97] = input.m_bandGain[1];
        }

        Vector v98{};
        for (std::size_t v99 = 0; v99 < Size; ++v99)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v98[v99] = input.m_bandGain[2];
        }

        Vector v100{};
        for (std::size_t v101 = 0; v101 < Size; ++v101)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v100[v101] = input.m_bandGain[3];
        }

        Vector v102{};
        for (std::size_t v103 = 0; v103 < Size; ++v103)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v102[v103] = input.m_masterGain;
        }

        Vector v104{};
        for (std::size_t v105 = 0; v105 < Size; ++v105)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v104[v105] = input.m_bandGain[0];
        }

        Vector v106{};
        for (std::size_t v107 = 0; v107 < Size; ++v107)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v106[v107] = input.m_bandGain[1];
        }

        Vector v108{};
        for (std::size_t v109 = 0; v109 < Size; ++v109)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v108[v109] = input.m_bandGain[2];
        }

        Vector v110{};
        for (std::size_t v111 = 0; v111 < Size; ++v111)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v110[v111] = input.m_bandGain[3];
        }

        Vector v112{};
        for (std::size_t v113 = 0; v113 < Size; ++v113)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v112[v113] = input.m_masterGain;
        }

        state.m_state.m_splitter.m_tree.m_first.m_k = v66;
        state.m_state.m_splitter.m_tree.m_first.m_a1 = v68;
        state.m_state.m_splitter.m_tree.m_first.m_a2 = v70;
        state.m_state.m_splitter.m_tree.m_first.m_a3 = v72;
        state.m_state.m_splitter.m_tree.m_second.m_k = v66;
        state.m_state.m_splitter.m_tree.m_second.m_a1 = v68;
        state.m_state.m_splitter.m_tree.m_second.m_a2 = v70;
        state.m_state.m_splitter.m_tree.m_second.m_a3 = v72;
        state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_k = v86;
        state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a1 = v88;
        state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2 = v90;
        state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a3 = v92;
        state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_k = v76;
        state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a1 = v78;
        state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2 = v80;
        state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a3 = v82;
        state.m_state.m_splitter.m_tree.m_low.m_first.m_k = v76;
        state.m_state.m_splitter.m_tree.m_low.m_first.m_a1 = v78;
        state.m_state.m_splitter.m_tree.m_low.m_first.m_a2 = v80;
        state.m_state.m_splitter.m_tree.m_low.m_first.m_a3 = v82;
        state.m_state.m_splitter.m_tree.m_low.m_second.m_k = v76;
        state.m_state.m_splitter.m_tree.m_low.m_second.m_a1 = v78;
        state.m_state.m_splitter.m_tree.m_low.m_second.m_a2 = v80;
        state.m_state.m_splitter.m_tree.m_low.m_second.m_a3 = v82;
        state.m_state.m_splitter.m_tree.m_high.m_first.m_k = v86;
        state.m_state.m_splitter.m_tree.m_high.m_first.m_a1 = v88;
        state.m_state.m_splitter.m_tree.m_high.m_first.m_a2 = v90;
        state.m_state.m_splitter.m_tree.m_high.m_first.m_a3 = v92;
        state.m_state.m_splitter.m_tree.m_high.m_second.m_k = v86;
        state.m_state.m_splitter.m_tree.m_high.m_second.m_a1 = v88;
        state.m_state.m_splitter.m_tree.m_high.m_second.m_a2 = v90;
        state.m_state.m_splitter.m_tree.m_high.m_second.m_a3 = v92;
        state.m_state.m_bandGain[0] = v94;
        state.m_state.m_bandGain[1] = v96;
        state.m_state.m_bandGain[2] = v98;
        state.m_state.m_bandGain[3] = v100;
        state.m_state.m_masterGain = v102;
        state.m_responseSnapshot.m_splitter.m_tree.m_value.m_g = v64;
        state.m_responseSnapshot.m_splitter.m_tree.m_value.m_k = v66;
        state.m_responseSnapshot.m_splitter.m_tree.m_low.m_value.m_g = v74;
        state.m_responseSnapshot.m_splitter.m_tree.m_low.m_value.m_k = v76;
        state.m_responseSnapshot.m_splitter.m_tree.m_high.m_value.m_g = v84;
        state.m_responseSnapshot.m_splitter.m_tree.m_high.m_value.m_k = v86;
        state.m_responseSnapshot.m_bandGain[0] = v104;
        state.m_responseSnapshot.m_bandGain[1] = v106;
        state.m_responseSnapshot.m_bandGain[2] = v108;
        state.m_responseSnapshot.m_bandGain[3] = v110;
        state.m_responseSnapshot.m_masterGain = v112;
    }

};
