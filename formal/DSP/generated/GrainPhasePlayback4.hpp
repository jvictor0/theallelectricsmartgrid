#pragma once

// Generated from DSP.GrainManager.playPhase4. Do not edit.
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
struct GrainPhasePlayback4
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        Vector m_phaseModulation;
    };

    struct Output
    {
        Vector m_sample;
        bool m_launch;
    };

    template<typename State, typename InputView>
    static Output Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const size_t v1 = state.m_ola.m_index;
        const Vector v2 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(4096ULL)));
        const Vector v3 = (v2 - input.m_phaseModulation);
        const Vector v4 = (-v3);
        const Vector v5 = v4.Floor();
        const Vector v6 = (-v5);
        const Vector v7 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(4096ULL)));
        const Vector v8 = (v7 - input.m_phaseModulation);
        const Vector v9 = (v6 - v8);
        const MultiChannelNumber<std::uint32_t, Size> v10 = v6.template Convert<std::uint32_t>();
        Vector v11{};
        Vector v12{};
        Vector v13{};
        Vector v14{};
        for (std::size_t v15 = 0; v15 < Size; ++v15)
        {
            const bool v16 = (v10[v15] < 8192);
            size_t v18;
            if (v16)
            {
                v18 = v10[v15];
            }
            else
            {
                const size_t v17 = (static_cast<size_t>(8192) - static_cast<size_t>(2));
                v18 = v17;
            }

            const bool v19 = (v18 <= v1);
            size_t v23;
            if (v19)
            {
                const size_t v20 = (static_cast<size_t>(v1) - static_cast<size_t>(v18));
                v23 = v20;
            }
            else
            {
                const size_t v21 = (static_cast<size_t>(24576) - static_cast<size_t>(v18));
                const size_t v22 = (static_cast<size_t>(v1) + static_cast<size_t>(v21));
                v23 = v22;
            }

            const bool v24 = (0 < v23);
            size_t v27;
            if (v24)
            {
                const size_t v25 = (static_cast<size_t>(v23) - static_cast<size_t>(1));
                v27 = v25;
            }
            else
            {
                const size_t v26 = (static_cast<size_t>(24576) - static_cast<size_t>(1));
                v27 = v26;
            }

            const size_t v28 = (static_cast<size_t>(v23) + static_cast<size_t>(1));
            const bool v29 = (v28 < 24576);
            size_t v33;
            if (v29)
            {
                const size_t v30 = (static_cast<size_t>(v23) + static_cast<size_t>(1));
                v33 = v30;
            }
            else
            {
                const size_t v31 = (static_cast<size_t>(v23) + static_cast<size_t>(1));
                const size_t v32 = (static_cast<size_t>(v31) - static_cast<size_t>(24576));
                v33 = v32;
            }

            const size_t v34 = (static_cast<size_t>(v23) + static_cast<size_t>(2));
            const bool v35 = (v34 < 24576);
            size_t v39;
            if (v35)
            {
                const size_t v36 = (static_cast<size_t>(v23) + static_cast<size_t>(2));
                v39 = v36;
            }
            else
            {
                const size_t v37 = (static_cast<size_t>(v23) + static_cast<size_t>(2));
                const size_t v38 = (static_cast<size_t>(v37) - static_cast<size_t>(24576));
                v39 = v38;
            }

            const Vector v40 = state.m_ola.m_buffer[v27];
            const Vector v41 = state.m_ola.m_buffer[v23];
            const Vector v42 = state.m_ola.m_buffer[v33];
            const Vector v43 = state.m_ola.m_buffer[v39];
            v11[v15] = v40[v15];
            v12[v15] = v41[v15];
            v13[v15] = v42[v15];
            v14[v15] = v43[v15];
        }

        const Vector v45 = (v11 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-24f : -0x10000000000000p-53)));
        const Vector v46 = (v12 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-23f : 0x18000000000000p-52)));
        const Vector v47 = (v45 + v46);
        const Vector v48 = (v13 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-23f : 0x18000000000000p-52)));
        const Vector v49 = (v47 - v48);
        const Vector v50 = (v14 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v51 = (v49 + v50);
        const Vector v52 = (v12 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-22f : 0x14000000000000p-51)));
        const Vector v53 = (v11 - v52);
        const Vector v54 = (v13 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v55 = (v53 + v54);
        const Vector v56 = (v14 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v57 = (v55 - v56);
        const Vector v59 = (v11 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-24f : -0x10000000000000p-53)));
        const Vector v60 = (v13 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v61 = (v59 + v60);
        const Vector v62 = (v51 * v9);
        const Vector v63 = (v62 + v57);
        const Vector v64 = (v63 * v9);
        const Vector v65 = (v64 + v61);
        const Vector v66 = (v65 * v9);
        const Vector v67 = (v66 + v12);
        const size_t v69 = state.m_ola.m_index;
        const size_t v70 = (static_cast<size_t>(v69) + static_cast<size_t>(16384));
        const bool v71 = (v70 < 24576);
        size_t v75;
        if (v71)
        {
            const size_t v72 = (static_cast<size_t>(v69) + static_cast<size_t>(16384));
            v75 = v72;
        }
        else
        {
            const size_t v73 = (static_cast<size_t>(v69) + static_cast<size_t>(16384));
            const size_t v74 = (static_cast<size_t>(v73) - static_cast<size_t>(24576));
            v75 = v74;
        }

        const size_t v76 = (static_cast<size_t>(v69) + static_cast<size_t>(1));
        const bool v77 = (v76 < 24576);
        size_t v81;
        if (v77)
        {
            const size_t v78 = (static_cast<size_t>(v69) + static_cast<size_t>(1));
            v81 = v78;
        }
        else
        {
            const size_t v79 = (static_cast<size_t>(v69) + static_cast<size_t>(1));
            const size_t v80 = (static_cast<size_t>(v79) - static_cast<size_t>(24576));
            v81 = v80;
        }

        const Vector v82 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_ola.m_buffer[v75] = v82;
        state.m_ola.m_index = v81;
        const size_t v83 = state.m_clock.m_remaining;
        const bool v84 = (v83 <= 1);
        bool v87;
        if (v84)
        {
            const size_t v85 = 4096;
            state.m_clock.m_remaining = v85;
            v87 = true;
        }
        else
        {
            const size_t v86 = (static_cast<size_t>(v83) - static_cast<size_t>(1));
            state.m_clock.m_remaining = v86;
            v87 = false;
        }

        const Vector v88 = (v67 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-23f : 0x18000000000000p-52)));
        Output output;
        output.m_sample = v88;
        output.m_launch = v87;
        return output;
    }

};
