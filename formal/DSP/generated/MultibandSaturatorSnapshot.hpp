#pragma once

// Generated from DSP.MultibandSaturator.Runtime.captureShared. Do not edit.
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
struct MultibandSaturatorSnapshot
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Output
    {
        struct
        {
            struct
            {
                struct
                {
                    Number m_k;
                    Number m_a1;
                    Number m_a2;
                    Number m_a3;
                } m_value;

                struct
                {
                    struct
                    {
                        Number m_k;
                        Number m_a1;
                        Number m_a2;
                        Number m_a3;
                    } m_value;

                    struct
                    {
                    } m_low;

                    struct
                    {
                    } m_high;

                } m_low;

                struct
                {
                    struct
                    {
                        Number m_k;
                        Number m_a1;
                        Number m_a2;
                        Number m_a3;
                    } m_value;

                    struct
                    {
                    } m_low;

                    struct
                    {
                    } m_high;

                } m_high;

            } m_tree;

        } m_splitter;

        std::array<Number, 4> m_bandGain;
        Number m_masterGain;
    };

    template<typename State>
    static Output Process(State& state)
    {
        const Number v53 = state.m_splitter.m_tree.m_first.m_k[0];
        const Number v54 = state.m_splitter.m_tree.m_first.m_a1[0];
        const Number v55 = state.m_splitter.m_tree.m_first.m_a2[0];
        const Number v56 = state.m_splitter.m_tree.m_first.m_a3[0];
        const Number v57 = state.m_splitter.m_tree.m_low.m_first.m_k[0];
        const Number v58 = state.m_splitter.m_tree.m_low.m_first.m_a1[0];
        const Number v59 = state.m_splitter.m_tree.m_low.m_first.m_a2[0];
        const Number v60 = state.m_splitter.m_tree.m_low.m_first.m_a3[0];
        const Number v61 = state.m_splitter.m_tree.m_high.m_first.m_k[0];
        const Number v62 = state.m_splitter.m_tree.m_high.m_first.m_a1[0];
        const Number v63 = state.m_splitter.m_tree.m_high.m_first.m_a2[0];
        const Number v64 = state.m_splitter.m_tree.m_high.m_first.m_a3[0];
        const Number v65 = state.m_bandGain[0][0];
        const Number v66 = state.m_bandGain[1][0];
        const Number v67 = state.m_bandGain[2][0];
        const Number v68 = state.m_bandGain[3][0];
        const Number v69 = state.m_masterGain[0];
        Output output;
        output.m_splitter.m_tree.m_value.m_k = v53;
        output.m_splitter.m_tree.m_value.m_a1 = v54;
        output.m_splitter.m_tree.m_value.m_a2 = v55;
        output.m_splitter.m_tree.m_value.m_a3 = v56;
        output.m_splitter.m_tree.m_low.m_value.m_k = v57;
        output.m_splitter.m_tree.m_low.m_value.m_a1 = v58;
        output.m_splitter.m_tree.m_low.m_value.m_a2 = v59;
        output.m_splitter.m_tree.m_low.m_value.m_a3 = v60;
        output.m_splitter.m_tree.m_high.m_value.m_k = v61;
        output.m_splitter.m_tree.m_high.m_value.m_a1 = v62;
        output.m_splitter.m_tree.m_high.m_value.m_a2 = v63;
        output.m_splitter.m_tree.m_high.m_value.m_a3 = v64;
        output.m_bandGain[0] = v65;
        output.m_bandGain[1] = v66;
        output.m_bandGain[2] = v67;
        output.m_bandGain[3] = v68;
        output.m_masterGain = v69;
        return output;
    }

};
