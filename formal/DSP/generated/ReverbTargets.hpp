#pragma once

// Generated from SmartGridOne.Reverb.prepare. Do not edit.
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
struct ReverbTargets
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            Vector m_minimumDelay;
            Vector m_minimumDamping;
            Vector m_modulationSamples;
            struct
            {
                Number m_first;
                Number m_second;
                Number m_third;
                Number m_fourth;
            } m_widenerLogRatios;

            WideVector m_timeAlpha;
        } m_config;

        struct
        {
            WideVector m_smoothTime;
            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_delay;

            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_dampingBase;

            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_dampingWidth;

            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_saturation;

            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_feedback;

            struct
            {
                struct
                {
                    Number m_previous;
                    Number m_mapped;
                } m_first;

                struct
                {
                    Number m_previous;
                    Number m_mapped;
                } m_second;

                struct
                {
                    Number m_previous;
                    Number m_mapped;
                } m_third;

                struct
                {
                    Number m_previous;
                    Number m_mapped;
                } m_fourth;

            } m_wideners;

        } m_curves;

    };

    struct Input
    {
        Vector m_time;
        Vector m_offset;
        Vector m_feedback;
        Vector m_dampingBase;
        Vector m_dampingWidth;
        Vector m_saturation;
    };

    struct Output
    {
        Vector m_delaySamples;
        Vector m_feedback;
        Vector m_dampingBase;
        Vector m_dampingWidth;
        Vector m_saturatorGain;
    };

    template<typename State, typename InputView>
    static Output Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const WideVector v0 = state.m_curves.m_smoothTime;
        const WideVector v1 = input.m_time.template Convert<double>();
        const WideVector v2 = (WideVector::Splat(1.0) - state.m_config.m_timeAlpha);
        const WideVector v3 = (v2 * v0);
        const WideVector v4 = WideVector::FusedMultiplyAdd(state.m_config.m_timeAlpha, v1, v3);
        state.m_curves.m_smoothTime = v4;
        const Vector v5 = v4.template Convert<Number>();
        const bool v6 = (state.m_curves.m_delay.m_previous != v5);
        const bool v7 = (v6 == true);
        Vector v14;
        if (v7)
        {
            const Vector v8 = v4.template Convert<Number>();
            const Vector v9 = (v8 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-20f : 0x14000000000000p-49)));
            const Vector v10 = v9.Exp2();
            const Vector v11 = (v10 * state.m_config.m_minimumDelay);
            const Vector v12 = v4.template Convert<Number>();
            state.m_curves.m_delay.m_previous = v12;
            state.m_curves.m_delay.m_mapped = v11;
            v14 = v11;
        }
        else
        {
            const Vector v13 = state.m_curves.m_delay.m_mapped;
            v14 = v13;
        }

        const bool v15 = (state.m_curves.m_dampingBase.m_previous != input.m_dampingBase);
        const bool v16 = (v15 == true);
        Vector v22;
        if (v16)
        {
            const Vector v17 = (input.m_dampingBase * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-20f : 0x14000000000000p-49)));
            const Vector v18 = v17.Exp2();
            const Vector v19 = (v18 * state.m_config.m_minimumDamping);
            const Vector v20 = input.m_dampingBase;
            state.m_curves.m_dampingBase.m_previous = v20;
            state.m_curves.m_dampingBase.m_mapped = v19;
            v22 = v19;
        }
        else
        {
            const Vector v21 = state.m_curves.m_dampingBase.m_mapped;
            v22 = v21;
        }

        const bool v23 = (state.m_curves.m_dampingWidth.m_previous != input.m_dampingWidth);
        const bool v24 = (v23 == true);
        Vector v30;
        if (v24)
        {
            const Vector v25 = (input.m_dampingWidth * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb00000p-20f : 0x16000000000000p-49)));
            const Vector v26 = v25.Exp2();
            const Vector v27 = (v26 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v28 = input.m_dampingWidth;
            state.m_curves.m_dampingWidth.m_previous = v28;
            state.m_curves.m_dampingWidth.m_mapped = v27;
            v30 = v27;
        }
        else
        {
            const Vector v29 = state.m_curves.m_dampingWidth.m_mapped;
            v30 = v29;
        }

        const bool v31 = (state.m_curves.m_saturation.m_previous != input.m_saturation);
        const bool v32 = (v31 == true);
        Vector v38;
        if (v32)
        {
            const Vector v33 = (input.m_saturation * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
            const Vector v34 = v33.Exp2();
            const Vector v35 = (v34 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v36 = input.m_saturation;
            state.m_curves.m_saturation.m_previous = v36;
            state.m_curves.m_saturation.m_mapped = v35;
            v38 = v35;
        }
        else
        {
            const Vector v37 = state.m_curves.m_saturation.m_mapped;
            v38 = v37;
        }

        const bool v39 = (state.m_curves.m_feedback.m_previous != input.m_feedback);
        const bool v40 = (v39 == true);
        Vector v48;
        if (v40)
        {
            const Vector v41 = (input.m_feedback * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcae00dp-22f : 0x195c01a39fbd68p-51)));
            const Vector v42 = v41.Exp2();
            const Vector v43 = (v42 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v45 = (v43 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-20f : 0x10000000000000p-49)));
            const Vector v46 = input.m_feedback;
            state.m_curves.m_feedback.m_previous = v46;
            state.m_curves.m_feedback.m_mapped = v45;
            v48 = v45;
        }
        else
        {
            const Vector v47 = state.m_curves.m_feedback.m_mapped;
            v48 = v47;
        }

        const bool v49 = (state.m_curves.m_wideners.m_first.m_previous != static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const bool v50 = (v49 == true);
        Number v56;
        if (v50)
        {
            const Number v51 = (static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0) * state.m_config.m_widenerLogRatios.m_first);
            const Number v52 = MultiChannelNumber<Number, 1>::Splat(v51).Exp2()[0];
            const Number v53 = (v52 * static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Number v54 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            state.m_curves.m_wideners.m_first.m_previous = v54;
            state.m_curves.m_wideners.m_first.m_mapped = v53;
            v56 = v53;
        }
        else
        {
            const Number v55 = state.m_curves.m_wideners.m_first.m_mapped;
            v56 = v55;
        }

        const bool v57 = (state.m_curves.m_wideners.m_second.m_previous != static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const bool v58 = (v57 == true);
        Number v64;
        if (v58)
        {
            const Number v59 = (static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0) * state.m_config.m_widenerLogRatios.m_second);
            const Number v60 = MultiChannelNumber<Number, 1>::Splat(v59).Exp2()[0];
            const Number v61 = (v60 * static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Number v62 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            state.m_curves.m_wideners.m_second.m_previous = v62;
            state.m_curves.m_wideners.m_second.m_mapped = v61;
            v64 = v61;
        }
        else
        {
            const Number v63 = state.m_curves.m_wideners.m_second.m_mapped;
            v64 = v63;
        }

        const bool v65 = (state.m_curves.m_wideners.m_third.m_previous != static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const bool v66 = (v65 == true);
        Number v72;
        if (v66)
        {
            const Number v67 = (static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0) * state.m_config.m_widenerLogRatios.m_third);
            const Number v68 = MultiChannelNumber<Number, 1>::Splat(v67).Exp2()[0];
            const Number v69 = (v68 * static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Number v70 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            state.m_curves.m_wideners.m_third.m_previous = v70;
            state.m_curves.m_wideners.m_third.m_mapped = v69;
            v72 = v69;
        }
        else
        {
            const Number v71 = state.m_curves.m_wideners.m_third.m_mapped;
            v72 = v71;
        }

        const bool v73 = (state.m_curves.m_wideners.m_fourth.m_previous != static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const bool v74 = (v73 == true);
        Number v80;
        if (v74)
        {
            const Number v75 = (static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0) * state.m_config.m_widenerLogRatios.m_fourth);
            const Number v76 = MultiChannelNumber<Number, 1>::Splat(v75).Exp2()[0];
            const Number v77 = (v76 * static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Number v78 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            state.m_curves.m_wideners.m_fourth.m_previous = v78;
            state.m_curves.m_wideners.m_fourth.m_mapped = v77;
            v80 = v77;
        }
        else
        {
            const Number v79 = state.m_curves.m_wideners.m_fourth.m_mapped;
            v80 = v79;
        }

        static_assert(Size == 4);
        Vector v81{};
        for (std::size_t v82 = 0; v82 < 4; ++v82)
        {
            const bool v83 = (v82 == 0);
            bool v84;
            if (v83)
            {
                v84 = true;
            }
            else
            {
                v84 = false;
            }

            const bool v85 = (v84 == true);
            Number v94;
            if (v85)
            {
                v94 = v56;
            }
            else
            {
                const bool v86 = (v82 == 1);
                bool v87;
                if (v86)
                {
                    v87 = true;
                }
                else
                {
                    v87 = false;
                }

                const bool v88 = (v87 == true);
                Number v93;
                if (v88)
                {
                    v93 = v64;
                }
                else
                {
                    const bool v89 = (v82 == 2);
                    bool v90;
                    if (v89)
                    {
                        v90 = true;
                    }
                    else
                    {
                        v90 = false;
                    }

                    const bool v91 = (v90 == true);
                    Number v92;
                    if (v91)
                    {
                        v92 = v72;
                    }
                    else
                    {
                        v92 = v80;
                    }

                    v93 = v92;
                }

                v94 = v93;
            }

            v81[v82] = v94;
        }

        const Vector v95 = (v14 * v81);
        const Vector v96 = (input.m_offset * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v97 = (v96 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v98 = (v97 * state.m_config.m_modulationSamples);
        const Vector v99 = (v95 + v98);
        const Vector v100 = (v48 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-23f : 0x14000000000000p-52)));
        const Vector v101 = (v100 / v38);
        Output output;
        output.m_delaySamples = v99;
        output.m_feedback = v101;
        output.m_dampingBase = v22;
        output.m_dampingWidth = v30;
        output.m_saturatorGain = v38;
        return output;
    }

};
