#pragma once

// Generated from DSP.AdaptiveWaveTable.buildNext. Do not edit.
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
struct AdaptiveWaveTableBuildLevel
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        std::array<Vector, 512> m_harmonics;
        std::array<size_t, 25> m_limits;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const size_t v0 = state.m_next;
        const bool v7 = (v0 < 25);
        if (v7)
        {
            const bool v8 = (input.m_limits[v0] < 3);
            size_t v12;
            if (v8)
            {
                v12 = 0;
            }
            else
            {
                const bool v9 = (input.m_limits[v0] < 512);
                size_t v11;
                if (v9)
                {
                    const size_t v10 = (static_cast<size_t>(input.m_limits[v0]) - static_cast<size_t>(1));
                    v11 = v10;
                }
                else
                {
                    v11 = 510;
                }

                v12 = v11;
            }

            const bool v13 = (v12 < 2);
            WideVector v42;
            WideVector v43;
            if (v13)
            {
                v42 = WideVector::Splat(0.0);
                v43 = WideVector::Splat(0.0);
            }
            else
            {
                struct loop_v14_Type
                {
                    WideVector m_ww;
                    WideVector m_aa;
                    WideVector m_wa;
                    WideVector m_wx;
                    WideVector m_ax;
                    WideVector m_sign;
                };

                [[maybe_unused]] loop_v14_Type loop_v14;
                loop_v14.m_ww = WideVector::Splat(0.0);
                loop_v14.m_aa = WideVector::Splat(0.0);
                loop_v14.m_wa = WideVector::Splat(0.0);
                loop_v14.m_wx = WideVector::Splat(0.0);
                loop_v14.m_ax = WideVector::Splat(0.0);
                loop_v14.m_sign = WideVector::Splat(1.0);
                for (std::size_t v15 = 0; v15 < v12; ++v15)
                {
                    const size_t v16 = (static_cast<size_t>(v15) + static_cast<size_t>(2));
                    const WideVector v17 = WideVector::Splat(static_cast<double>(v16));
                    const WideVector v18 = (loop_v14.m_sign * v17);
                    const WideVector v19 = input.m_harmonics[v16].template Convert<double>();
                    const WideVector v20 = (v17 * v17);
                    const WideVector v21 = (loop_v14.m_ww + v20);
                    const WideVector v22 = (v18 * v18);
                    const WideVector v23 = (loop_v14.m_aa + v22);
                    const WideVector v24 = (v17 * v18);
                    const WideVector v25 = (loop_v14.m_wa + v24);
                    const WideVector v26 = (v17 * v19);
                    const WideVector v27 = (loop_v14.m_wx + v26);
                    const WideVector v28 = (v18 * v19);
                    const WideVector v29 = (loop_v14.m_ax + v28);
                    const WideVector v30 = (-loop_v14.m_sign);
                    loop_v14.m_ww = v21;
                    loop_v14.m_aa = v23;
                    loop_v14.m_wa = v25;
                    loop_v14.m_wx = v27;
                    loop_v14.m_ax = v29;
                    loop_v14.m_sign = v30;
                }

                const WideVector v31 = (loop_v14.m_ww * loop_v14.m_aa);
                const WideVector v32 = (loop_v14.m_wa * loop_v14.m_wa);
                const WideVector v33 = (v31 - v32);
                const WideVector v34 = (loop_v14.m_aa * loop_v14.m_wx);
                const WideVector v35 = (loop_v14.m_wa * loop_v14.m_ax);
                const WideVector v36 = (v34 - v35);
                const WideVector v37 = (v36 / v33);
                const WideVector v38 = (loop_v14.m_ww * loop_v14.m_ax);
                const WideVector v39 = (loop_v14.m_wa * loop_v14.m_wx);
                const WideVector v40 = (v38 - v39);
                const WideVector v41 = (v40 / v33);
                v42 = v37;
                v43 = v41;
            }

            const size_t v44 = 0;
            const Vector v45 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            const size_t v46 = 0;
            const Vector v47 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_ports.m_synthesis.m_real[v44] = v45;
            state.m_ports.m_synthesis.m_imag[v46] = v47;
            const size_t v48 = 1;
            const Vector v49 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
            const size_t v50 = 1;
            const Vector v51 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_ports.m_synthesis.m_real[v48] = v49;
            state.m_ports.m_synthesis.m_imag[v50] = v51;
            [[maybe_unused]] WideVector loop_v52;
            loop_v52 = WideVector::Splat(1.0);
            for (std::size_t v53 = 0; v53 < 510; ++v53)
            {
                const size_t v54 = (static_cast<size_t>(v53) + static_cast<size_t>(2));
                const bool v55 = (v53 < v12);
                Vector v64;
                if (v55)
                {
                    const WideVector v56 = WideVector::Splat(static_cast<double>(v54));
                    const WideVector v57 = (loop_v52 * v56);
                    const WideVector v58 = (v42 * v56);
                    const WideVector v59 = (v43 * v57);
                    const WideVector v60 = (v58 + v59);
                    const WideVector v61 = input.m_harmonics[v54].template Convert<double>();
                    const WideVector v62 = (v61 - v60);
                    const Vector v63 = v62.template Convert<Number>();
                    v64 = v63;
                }
                else
                {
                    v64 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                }

                const Vector v65 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                state.m_ports.m_synthesis.m_real[v54] = v64;
                state.m_ports.m_synthesis.m_imag[v54] = v65;
                const WideVector v66 = (-loop_v52);
                loop_v52 = v66;
            }

            state.m_ports.IFFT();
            [[maybe_unused]] Vector loop_v73;
            loop_v73 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            for (std::size_t v74 = 0; v74 < 1024; ++v74)
            {
                const Vector v75 = state.m_ports.m_output.m_table[v74];
                const Vector v76 = (v75 * v75);
                const Vector v77 = (loop_v73 + v76);
                loop_v73 = v77;
            }

            const Vector v78 = (loop_v73 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
            const Vector v79 = v78.Sqrt();
            const Vector v80 = (v79 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52)));
            const Vector v81 = Vector::IfLess(v79, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v80);
            const Vector v82 = Vector::IfLess(v79, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            struct loop_v83_Type
            {
            };

            [[maybe_unused]] loop_v83_Type loop_v83;
            for (std::size_t v84 = 0; v84 < 1024; ++v84)
            {
                const Vector v85 = (state.m_ports.m_output.m_table[v84] / v81);
                const Vector v86 = (v85 * v82);
                state.m_ports.m_output.m_table[v84] = v86;
            }

            const size_t v87 = (static_cast<size_t>(v0) + static_cast<size_t>(1));
            state.m_next = v87;
        }
        else
        {
        }

    }

};
