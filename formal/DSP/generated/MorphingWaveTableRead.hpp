#pragma once

// Generated from DSP.AdaptiveWaveTable.read. Do not edit.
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
#include <type_traits>

template<typename Number, size_t Size>
struct MorphingWaveTableRead
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        struct
        {
            std::array<size_t, 25> m_components;
            std::array<size_t, 513> m_lookup;
        } m_bands;

        struct
        {
            Vector m_phase;
            Vector m_frequency;
            Vector m_limit;
            Vector m_blend;
        } m_playback;

    };

    template<typename State, typename InputView>
    static Vector Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v0 = (input.m_playback.m_phase * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v1 = v0.Floor();
        const Vector v2 = (v0 - v1);
        const Vector v3 = (v1 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v4 = v3.Floor();
        const Vector v5 = (v4 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v6 = (v1 - v5);
        const MultiChannelNumber<std::uint32_t, Size> v7 = v6.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v8{};
        for (std::size_t v9 = 0; v9 < Size; ++v9)
        {
            const size_t v10 = (static_cast<size_t>(v7[v9]) % static_cast<size_t>(1024));
            v8[v9] = static_cast<std::uint32_t>(v10);
        }

        const Vector v11 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_playback.m_frequency, input.m_playback.m_frequency, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v12 = (input.m_playback.m_limit / v11);
        const Vector v13 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v12, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v12);
        const Vector v14 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_playback.m_frequency, v13, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)));
        const Vector v15 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v14, v14, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v16 = Vector::IfLess(input.m_playback.m_limit, input.m_playback.m_frequency, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x804000p-14f : 0x10080000000000p-43)), v15);
        const MultiChannelNumber<std::uint32_t, Size> v17 = v16.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v18{};
        MultiChannelNumber<std::uint32_t, Size> v19{};
        MultiChannelNumber<std::uint32_t, Size> v20{};
        MultiChannelNumber<std::uint32_t, Size> v21{};
        MultiChannelNumber<std::uint32_t, Size> v22{};
        for (std::size_t v23 = 0; v23 < Size; ++v23)
        {
            const bool v24 = (v17[v23] < 513);
            size_t v46;
            size_t v47;
            size_t v48;
            size_t v49;
            size_t v50;
            if (v24)
            {
                const bool v25 = (input.m_bands.m_lookup[v17[v23]] < 24);
                size_t v29;
                if (v25)
                {
                    const size_t v26 = (static_cast<size_t>(input.m_bands.m_lookup[v17[v23]]) + static_cast<size_t>(1));
                    const bool v27 = (input.m_bands.m_components[v26] <= v17[v23]);
                    size_t v28;
                    if (v27)
                    {
                        v28 = v26;
                    }
                    else
                    {
                        v28 = input.m_bands.m_lookup[v17[v23]];
                    }

                    v29 = v28;
                }
                else
                {
                    v29 = input.m_bands.m_lookup[v17[v23]];
                }

                const bool v30 = (v29 < 24);
                size_t v42;
                size_t v43;
                size_t v44;
                size_t v45;
                if (v30)
                {
                    const size_t v31 = (static_cast<size_t>(v29) + static_cast<size_t>(1));
                    const bool v32 = (input.m_bands.m_components[v29] <= v17[v23]);
                    size_t v38;
                    size_t v39;
                    size_t v40;
                    size_t v41;
                    if (v32)
                    {
                        const bool v33 = (v17[v23] < input.m_bands.m_components[v31]);
                        size_t v34;
                        size_t v35;
                        size_t v36;
                        size_t v37;
                        if (v33)
                        {
                            v34 = v31;
                            v35 = input.m_bands.m_components[v29];
                            v36 = input.m_bands.m_components[v31];
                            v37 = 1;
                        }
                        else
                        {
                            v34 = 25;
                            v35 = 0;
                            v36 = 1;
                            v37 = 0;
                        }

                        v38 = v34;
                        v39 = v35;
                        v40 = v36;
                        v41 = v37;
                    }
                    else
                    {
                        v38 = 25;
                        v39 = 0;
                        v40 = 1;
                        v41 = 0;
                    }

                    v42 = v38;
                    v43 = v39;
                    v44 = v40;
                    v45 = v41;
                }
                else
                {
                    v42 = 25;
                    v43 = 0;
                    v44 = 1;
                    v45 = 0;
                }

                v46 = v29;
                v47 = v42;
                v48 = v43;
                v49 = v44;
                v50 = v45;
            }
            else
            {
                v46 = 25;
                v47 = 25;
                v48 = 0;
                v49 = 1;
                v50 = 0;
            }

            v18[v23] = static_cast<std::uint32_t>(v46);
            v19[v23] = static_cast<std::uint32_t>(v47);
            v20[v23] = static_cast<std::uint32_t>(v48);
            v21[v23] = static_cast<std::uint32_t>(v49);
            v22[v23] = static_cast<std::uint32_t>(v50);
        }

        const Vector v51 = v20.template Convert<Number>();
        const Vector v52 = v21.template Convert<Number>();
        const Vector v53 = (v15 - v51);
        const Vector v54 = (v52 - v51);
        const Vector v55 = (v53 / v54);
        const Vector v56 = v22.template Convert<Number>();
        const Vector v57 = (v55 * v56);
        Vector v58{};
        Vector v59{};
        Vector v60{};
        Vector v61{};
        for (std::size_t v62 = 0; v62 < Size; ++v62)
        {
            const size_t v63 = (static_cast<size_t>(v8[v62]) + static_cast<size_t>(1));
            const size_t v64 = (static_cast<size_t>(v63) % static_cast<size_t>(1024));
            const Number v93 = state.m_left[v62].m_levels[v18[v62]].m_table[v8[v62]][v62];
            const Number v95 = state.m_left[v62].m_levels[v18[v62]].m_table[v64][v62];
            const Number v98 = state.m_left[v62].m_levels[v19[v62]].m_table[v8[v62]][v62];
            const Number v100 = state.m_left[v62].m_levels[v19[v62]].m_table[v64][v62];
            v58[v62] = v93;
            v59[v62] = v95;
            v60[v62] = v98;
            v61[v62] = v100;
        }

        const Vector v101 = (v59 - v58);
        const Vector v102 = Vector::FusedMultiplyAdd(v2, v101, v58);
        const Vector v103 = (v61 - v60);
        const Vector v104 = Vector::FusedMultiplyAdd(v2, v103, v60);
        const Vector v105 = (v104 - v102);
        const Vector v106 = Vector::FusedMultiplyAdd(v57, v105, v102);
        Vector v107{};
        Vector v108{};
        Vector v109{};
        Vector v110{};
        for (std::size_t v111 = 0; v111 < Size; ++v111)
        {
            const size_t v112 = (static_cast<size_t>(v8[v111]) + static_cast<size_t>(1));
            const size_t v113 = (static_cast<size_t>(v112) % static_cast<size_t>(1024));
            const Number v142 = state.m_right[v111].m_levels[v18[v111]].m_table[v8[v111]][v111];
            const Number v144 = state.m_right[v111].m_levels[v18[v111]].m_table[v113][v111];
            const Number v147 = state.m_right[v111].m_levels[v19[v111]].m_table[v8[v111]][v111];
            const Number v149 = state.m_right[v111].m_levels[v19[v111]].m_table[v113][v111];
            v107[v111] = v142;
            v108[v111] = v144;
            v109[v111] = v147;
            v110[v111] = v149;
        }

        const Vector v150 = (v108 - v107);
        const Vector v151 = Vector::FusedMultiplyAdd(v2, v150, v107);
        const Vector v152 = (v110 - v109);
        const Vector v153 = Vector::FusedMultiplyAdd(v2, v152, v109);
        const Vector v154 = (v153 - v151);
        const Vector v155 = Vector::FusedMultiplyAdd(v57, v154, v151);
        const Vector v156 = (v155 - v106);
        const Vector v157 = Vector::FusedMultiplyAdd(input.m_playback.m_blend, v156, v106);
        return v157;
    }

};
