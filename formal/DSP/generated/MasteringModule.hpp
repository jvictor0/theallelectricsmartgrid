#pragma once

// Generated from SmartGridOne.Mastering.processPacked. Do not edit.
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

#include "MasteringInstallBus.hpp"
#include "MasteringProcessBus.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct MasteringModule
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            struct
            {
                struct
                {
                    struct
                    {
                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    struct
                                    {
                                        MultiChannelNumber<Number, 4> m_k;
                                        MultiChannelNumber<Number, 4> m_a1;
                                        MultiChannelNumber<Number, 4> m_a2;
                                        MultiChannelNumber<Number, 4> m_a3;
                                        MultiChannelNumber<Number, 4> m_ic1;
                                        MultiChannelNumber<Number, 4> m_ic2;
                                    } m_first;

                                    struct
                                    {
                                        MultiChannelNumber<Number, 4> m_k;
                                        MultiChannelNumber<Number, 4> m_a1;
                                        MultiChannelNumber<Number, 4> m_a2;
                                        MultiChannelNumber<Number, 4> m_a3;
                                        MultiChannelNumber<Number, 4> m_ic1;
                                        MultiChannelNumber<Number, 4> m_ic2;
                                    } m_second;

                                    struct
                                    {
                                        struct
                                        {
                                            MultiChannelNumber<Number, 4> m_k;
                                            MultiChannelNumber<Number, 4> m_a1;
                                            MultiChannelNumber<Number, 4> m_a2;
                                            MultiChannelNumber<Number, 4> m_a3;
                                            MultiChannelNumber<Number, 4> m_ic1;
                                            MultiChannelNumber<Number, 4> m_ic2;
                                        } m_svf;

                                        struct
                                        {
                                        } m_low;

                                        struct
                                        {
                                        } m_high;

                                    } m_lowPhase;

                                    struct
                                    {
                                        struct
                                        {
                                            MultiChannelNumber<Number, 4> m_k;
                                            MultiChannelNumber<Number, 4> m_a1;
                                            MultiChannelNumber<Number, 4> m_a2;
                                            MultiChannelNumber<Number, 4> m_a3;
                                            MultiChannelNumber<Number, 4> m_ic1;
                                            MultiChannelNumber<Number, 4> m_ic2;
                                        } m_svf;

                                        struct
                                        {
                                        } m_low;

                                        struct
                                        {
                                        } m_high;

                                    } m_highPhase;

                                    struct
                                    {
                                        struct
                                        {
                                            MultiChannelNumber<Number, 4> m_k;
                                            MultiChannelNumber<Number, 4> m_a1;
                                            MultiChannelNumber<Number, 4> m_a2;
                                            MultiChannelNumber<Number, 4> m_a3;
                                            MultiChannelNumber<Number, 4> m_ic1;
                                            MultiChannelNumber<Number, 4> m_ic2;
                                        } m_first;

                                        struct
                                        {
                                            MultiChannelNumber<Number, 4> m_k;
                                            MultiChannelNumber<Number, 4> m_a1;
                                            MultiChannelNumber<Number, 4> m_a2;
                                            MultiChannelNumber<Number, 4> m_a3;
                                            MultiChannelNumber<Number, 4> m_ic1;
                                            MultiChannelNumber<Number, 4> m_ic2;
                                        } m_second;

                                        struct
                                        {
                                        } m_lowPhase;

                                        struct
                                        {
                                        } m_highPhase;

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
                                            MultiChannelNumber<Number, 4> m_k;
                                            MultiChannelNumber<Number, 4> m_a1;
                                            MultiChannelNumber<Number, 4> m_a2;
                                            MultiChannelNumber<Number, 4> m_a3;
                                            MultiChannelNumber<Number, 4> m_ic1;
                                            MultiChannelNumber<Number, 4> m_ic2;
                                        } m_first;

                                        struct
                                        {
                                            MultiChannelNumber<Number, 4> m_k;
                                            MultiChannelNumber<Number, 4> m_a1;
                                            MultiChannelNumber<Number, 4> m_a2;
                                            MultiChannelNumber<Number, 4> m_a3;
                                            MultiChannelNumber<Number, 4> m_ic1;
                                            MultiChannelNumber<Number, 4> m_ic2;
                                        } m_second;

                                        struct
                                        {
                                        } m_lowPhase;

                                        struct
                                        {
                                        } m_highPhase;

                                        struct
                                        {
                                        } m_low;

                                        struct
                                        {
                                        } m_high;

                                    } m_high;

                                } m_tree;

                            } m_splitter;

                            std::array<MultiChannelNumber<Number, 4>, 4> m_bandGain;
                            MultiChannelNumber<Number, 4> m_masterGain;
                        } m_state;

                    } m_core;

                    struct
                    {
                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_low;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_lowMid;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_highMid;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_high;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_bass;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_midFactor;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_highFactor;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_gain;

                    } m_curves;

                } m_processor;

                struct
                {
                    Number m_minBass;
                    Number m_bassLogRatio;
                } m_config;

            } m_quad;

            struct
            {
                struct
                {
                    struct
                    {
                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    struct
                                    {
                                        MultiChannelNumber<Number, 2> m_k;
                                        MultiChannelNumber<Number, 2> m_a1;
                                        MultiChannelNumber<Number, 2> m_a2;
                                        MultiChannelNumber<Number, 2> m_a3;
                                        MultiChannelNumber<Number, 2> m_ic1;
                                        MultiChannelNumber<Number, 2> m_ic2;
                                    } m_first;

                                    struct
                                    {
                                        MultiChannelNumber<Number, 2> m_k;
                                        MultiChannelNumber<Number, 2> m_a1;
                                        MultiChannelNumber<Number, 2> m_a2;
                                        MultiChannelNumber<Number, 2> m_a3;
                                        MultiChannelNumber<Number, 2> m_ic1;
                                        MultiChannelNumber<Number, 2> m_ic2;
                                    } m_second;

                                    struct
                                    {
                                        struct
                                        {
                                            MultiChannelNumber<Number, 2> m_k;
                                            MultiChannelNumber<Number, 2> m_a1;
                                            MultiChannelNumber<Number, 2> m_a2;
                                            MultiChannelNumber<Number, 2> m_a3;
                                            MultiChannelNumber<Number, 2> m_ic1;
                                            MultiChannelNumber<Number, 2> m_ic2;
                                        } m_svf;

                                        struct
                                        {
                                        } m_low;

                                        struct
                                        {
                                        } m_high;

                                    } m_lowPhase;

                                    struct
                                    {
                                        struct
                                        {
                                            MultiChannelNumber<Number, 2> m_k;
                                            MultiChannelNumber<Number, 2> m_a1;
                                            MultiChannelNumber<Number, 2> m_a2;
                                            MultiChannelNumber<Number, 2> m_a3;
                                            MultiChannelNumber<Number, 2> m_ic1;
                                            MultiChannelNumber<Number, 2> m_ic2;
                                        } m_svf;

                                        struct
                                        {
                                        } m_low;

                                        struct
                                        {
                                        } m_high;

                                    } m_highPhase;

                                    struct
                                    {
                                        struct
                                        {
                                            MultiChannelNumber<Number, 2> m_k;
                                            MultiChannelNumber<Number, 2> m_a1;
                                            MultiChannelNumber<Number, 2> m_a2;
                                            MultiChannelNumber<Number, 2> m_a3;
                                            MultiChannelNumber<Number, 2> m_ic1;
                                            MultiChannelNumber<Number, 2> m_ic2;
                                        } m_first;

                                        struct
                                        {
                                            MultiChannelNumber<Number, 2> m_k;
                                            MultiChannelNumber<Number, 2> m_a1;
                                            MultiChannelNumber<Number, 2> m_a2;
                                            MultiChannelNumber<Number, 2> m_a3;
                                            MultiChannelNumber<Number, 2> m_ic1;
                                            MultiChannelNumber<Number, 2> m_ic2;
                                        } m_second;

                                        struct
                                        {
                                        } m_lowPhase;

                                        struct
                                        {
                                        } m_highPhase;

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
                                            MultiChannelNumber<Number, 2> m_k;
                                            MultiChannelNumber<Number, 2> m_a1;
                                            MultiChannelNumber<Number, 2> m_a2;
                                            MultiChannelNumber<Number, 2> m_a3;
                                            MultiChannelNumber<Number, 2> m_ic1;
                                            MultiChannelNumber<Number, 2> m_ic2;
                                        } m_first;

                                        struct
                                        {
                                            MultiChannelNumber<Number, 2> m_k;
                                            MultiChannelNumber<Number, 2> m_a1;
                                            MultiChannelNumber<Number, 2> m_a2;
                                            MultiChannelNumber<Number, 2> m_a3;
                                            MultiChannelNumber<Number, 2> m_ic1;
                                            MultiChannelNumber<Number, 2> m_ic2;
                                        } m_second;

                                        struct
                                        {
                                        } m_lowPhase;

                                        struct
                                        {
                                        } m_highPhase;

                                        struct
                                        {
                                        } m_low;

                                        struct
                                        {
                                        } m_high;

                                    } m_high;

                                } m_tree;

                            } m_splitter;

                            std::array<MultiChannelNumber<Number, 2>, 4> m_bandGain;
                            MultiChannelNumber<Number, 2> m_masterGain;
                        } m_state;

                    } m_core;

                    struct
                    {
                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_low;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_lowMid;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_highMid;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_high;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_bass;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_midFactor;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_highFactor;

                        struct
                        {
                            Number m_previous;
                            Number m_mapped;
                        } m_gain;

                    } m_curves;

                } m_processor;

                struct
                {
                    Number m_minBass;
                    Number m_bassLogRatio;
                } m_config;

            } m_stereo;

        } m_processor;

    };

    template<typename EncoderReader>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            MultiChannelNumber<Number, 4> m_quad;
            MultiChannelNumber<Number, 2> m_stereo;
        } m_live;

    };

    struct Output
    {
        struct
        {
            struct m_bands_Element
            {
                MultiChannelNumber<Number, 4> m_before;
                MultiChannelNumber<Number, 4> m_after;
            };

            std::array<m_bands_Element, 4> m_bands;
            struct
            {
                MultiChannelNumber<Number, 4> m_before;
                MultiChannelNumber<Number, 4> m_after;
            } m_master;

            MultiChannelNumber<Number, 4> m_sub;
        } m_quad;

        struct
        {
            struct m_bands_Element
            {
                MultiChannelNumber<Number, 2> m_before;
                MultiChannelNumber<Number, 2> m_after;
            };

            std::array<m_bands_Element, 4> m_bands;
            struct
            {
                MultiChannelNumber<Number, 2> m_before;
                MultiChannelNumber<Number, 2> m_after;
            } m_master;

            MultiChannelNumber<Number, 2> m_sub;
        } m_stereo;

    };

    template<typename EncoderReader>
    static Output Process(State& state, [[maybe_unused]] const Input<EncoderReader>& input)
    {
        const Number v0 = state.m_processor.m_quad.m_config.m_minBass;
        const Number v1 = state.m_processor.m_quad.m_config.m_bassLogRatio;
        const bool v2 = (state.m_processor.m_quad.m_processor.m_curves.m_low.m_previous != input.m_encoders.m_getValue[399]);
        const bool v3 = (v2 == true);
        Number v9;
        if (v3)
        {
            const Number v4 = (input.m_encoders.m_getValue[399] * static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50));
            const Number v5 = MultiChannelNumber<Number, 1>::Splat(v4).Exp2()[0];
            const Number v6 = (v5 * static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56));
            const Number v7 = input.m_encoders.m_getValue[399];
            state.m_processor.m_quad.m_processor.m_curves.m_low.m_previous = v7;
            state.m_processor.m_quad.m_processor.m_curves.m_low.m_mapped = v6;
            v9 = v6;
        }
        else
        {
            const Number v8 = state.m_processor.m_quad.m_processor.m_curves.m_low.m_mapped;
            v9 = v8;
        }

        const bool v10 = (state.m_processor.m_quad.m_processor.m_curves.m_lowMid.m_previous != input.m_encoders.m_getValue[402]);
        const bool v11 = (v10 == true);
        Number v17;
        if (v11)
        {
            const Number v12 = (input.m_encoders.m_getValue[402] * static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50));
            const Number v13 = MultiChannelNumber<Number, 1>::Splat(v12).Exp2()[0];
            const Number v14 = (v13 * static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56));
            const Number v15 = input.m_encoders.m_getValue[402];
            state.m_processor.m_quad.m_processor.m_curves.m_lowMid.m_previous = v15;
            state.m_processor.m_quad.m_processor.m_curves.m_lowMid.m_mapped = v14;
            v17 = v14;
        }
        else
        {
            const Number v16 = state.m_processor.m_quad.m_processor.m_curves.m_lowMid.m_mapped;
            v17 = v16;
        }

        const bool v18 = (state.m_processor.m_quad.m_processor.m_curves.m_highMid.m_previous != input.m_encoders.m_getValue[405]);
        const bool v19 = (v18 == true);
        Number v25;
        if (v19)
        {
            const Number v20 = (input.m_encoders.m_getValue[405] * static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50));
            const Number v21 = MultiChannelNumber<Number, 1>::Splat(v20).Exp2()[0];
            const Number v22 = (v21 * static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56));
            const Number v23 = input.m_encoders.m_getValue[405];
            state.m_processor.m_quad.m_processor.m_curves.m_highMid.m_previous = v23;
            state.m_processor.m_quad.m_processor.m_curves.m_highMid.m_mapped = v22;
            v25 = v22;
        }
        else
        {
            const Number v24 = state.m_processor.m_quad.m_processor.m_curves.m_highMid.m_mapped;
            v25 = v24;
        }

        const bool v26 = (state.m_processor.m_quad.m_processor.m_curves.m_high.m_previous != input.m_encoders.m_getValue[408]);
        const bool v27 = (v26 == true);
        Number v33;
        if (v27)
        {
            const Number v28 = (input.m_encoders.m_getValue[408] * static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50));
            const Number v29 = MultiChannelNumber<Number, 1>::Splat(v28).Exp2()[0];
            const Number v30 = (v29 * static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56));
            const Number v31 = input.m_encoders.m_getValue[408];
            state.m_processor.m_quad.m_processor.m_curves.m_high.m_previous = v31;
            state.m_processor.m_quad.m_processor.m_curves.m_high.m_mapped = v30;
            v33 = v30;
        }
        else
        {
            const Number v32 = state.m_processor.m_quad.m_processor.m_curves.m_high.m_mapped;
            v33 = v32;
        }

        const bool v34 = (state.m_processor.m_quad.m_processor.m_curves.m_bass.m_previous != input.m_encoders.m_getValue[411]);
        const bool v35 = (v34 == true);
        Number v41;
        if (v35)
        {
            const Number v36 = (input.m_encoders.m_getValue[411] * v1);
            const Number v37 = MultiChannelNumber<Number, 1>::Splat(v36).Exp2()[0];
            const Number v38 = (v37 * v0);
            const Number v39 = input.m_encoders.m_getValue[411];
            state.m_processor.m_quad.m_processor.m_curves.m_bass.m_previous = v39;
            state.m_processor.m_quad.m_processor.m_curves.m_bass.m_mapped = v38;
            v41 = v38;
        }
        else
        {
            const Number v40 = state.m_processor.m_quad.m_processor.m_curves.m_bass.m_mapped;
            v41 = v40;
        }

        const bool v42 = (state.m_processor.m_quad.m_processor.m_curves.m_midFactor.m_previous != input.m_encoders.m_getValue[414]);
        const bool v43 = (v42 == true);
        Number v49;
        if (v43)
        {
            const Number v44 = (input.m_encoders.m_getValue[414] * static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50));
            const Number v45 = MultiChannelNumber<Number, 1>::Splat(v44).Exp2()[0];
            const Number v46 = (v45 * static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Number v47 = input.m_encoders.m_getValue[414];
            state.m_processor.m_quad.m_processor.m_curves.m_midFactor.m_previous = v47;
            state.m_processor.m_quad.m_processor.m_curves.m_midFactor.m_mapped = v46;
            v49 = v46;
        }
        else
        {
            const Number v48 = state.m_processor.m_quad.m_processor.m_curves.m_midFactor.m_mapped;
            v49 = v48;
        }

        const bool v50 = (state.m_processor.m_quad.m_processor.m_curves.m_highFactor.m_previous != input.m_encoders.m_getValue[417]);
        const bool v51 = (v50 == true);
        Number v57;
        if (v51)
        {
            const Number v52 = (input.m_encoders.m_getValue[417] * static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50));
            const Number v53 = MultiChannelNumber<Number, 1>::Splat(v52).Exp2()[0];
            const Number v54 = (v53 * static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Number v55 = input.m_encoders.m_getValue[417];
            state.m_processor.m_quad.m_processor.m_curves.m_highFactor.m_previous = v55;
            state.m_processor.m_quad.m_processor.m_curves.m_highFactor.m_mapped = v54;
            v57 = v54;
        }
        else
        {
            const Number v56 = state.m_processor.m_quad.m_processor.m_curves.m_highFactor.m_mapped;
            v57 = v56;
        }

        const bool v58 = (state.m_processor.m_quad.m_processor.m_curves.m_gain.m_previous != input.m_encoders.m_getValue[420]);
        const bool v59 = (v58 == true);
        Number v65;
        if (v59)
        {
            const Number v60 = (input.m_encoders.m_getValue[420] * static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51));
            const Number v61 = MultiChannelNumber<Number, 1>::Splat(v60).Exp2()[0];
            const Number v62 = (v61 * static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54));
            const Number v63 = input.m_encoders.m_getValue[420];
            state.m_processor.m_quad.m_processor.m_curves.m_gain.m_previous = v63;
            state.m_processor.m_quad.m_processor.m_curves.m_gain.m_mapped = v62;
            v65 = v62;
        }
        else
        {
            const Number v64 = state.m_processor.m_quad.m_processor.m_curves.m_gain.m_mapped;
            v65 = v64;
        }

        const Number v66 = state.m_processor.m_stereo.m_config.m_minBass;
        const Number v67 = state.m_processor.m_stereo.m_config.m_bassLogRatio;
        const bool v68 = (state.m_processor.m_stereo.m_processor.m_curves.m_low.m_previous != input.m_encoders.m_getValue[399]);
        const bool v69 = (v68 == true);
        Number v75;
        if (v69)
        {
            const Number v70 = (input.m_encoders.m_getValue[399] * static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50));
            const Number v71 = MultiChannelNumber<Number, 1>::Splat(v70).Exp2()[0];
            const Number v72 = (v71 * static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56));
            const Number v73 = input.m_encoders.m_getValue[399];
            state.m_processor.m_stereo.m_processor.m_curves.m_low.m_previous = v73;
            state.m_processor.m_stereo.m_processor.m_curves.m_low.m_mapped = v72;
            v75 = v72;
        }
        else
        {
            const Number v74 = state.m_processor.m_stereo.m_processor.m_curves.m_low.m_mapped;
            v75 = v74;
        }

        const bool v76 = (state.m_processor.m_stereo.m_processor.m_curves.m_lowMid.m_previous != input.m_encoders.m_getValue[402]);
        const bool v77 = (v76 == true);
        Number v83;
        if (v77)
        {
            const Number v78 = (input.m_encoders.m_getValue[402] * static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50));
            const Number v79 = MultiChannelNumber<Number, 1>::Splat(v78).Exp2()[0];
            const Number v80 = (v79 * static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56));
            const Number v81 = input.m_encoders.m_getValue[402];
            state.m_processor.m_stereo.m_processor.m_curves.m_lowMid.m_previous = v81;
            state.m_processor.m_stereo.m_processor.m_curves.m_lowMid.m_mapped = v80;
            v83 = v80;
        }
        else
        {
            const Number v82 = state.m_processor.m_stereo.m_processor.m_curves.m_lowMid.m_mapped;
            v83 = v82;
        }

        const bool v84 = (state.m_processor.m_stereo.m_processor.m_curves.m_highMid.m_previous != input.m_encoders.m_getValue[405]);
        const bool v85 = (v84 == true);
        Number v91;
        if (v85)
        {
            const Number v86 = (input.m_encoders.m_getValue[405] * static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50));
            const Number v87 = MultiChannelNumber<Number, 1>::Splat(v86).Exp2()[0];
            const Number v88 = (v87 * static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56));
            const Number v89 = input.m_encoders.m_getValue[405];
            state.m_processor.m_stereo.m_processor.m_curves.m_highMid.m_previous = v89;
            state.m_processor.m_stereo.m_processor.m_curves.m_highMid.m_mapped = v88;
            v91 = v88;
        }
        else
        {
            const Number v90 = state.m_processor.m_stereo.m_processor.m_curves.m_highMid.m_mapped;
            v91 = v90;
        }

        const bool v92 = (state.m_processor.m_stereo.m_processor.m_curves.m_high.m_previous != input.m_encoders.m_getValue[408]);
        const bool v93 = (v92 == true);
        Number v99;
        if (v93)
        {
            const Number v94 = (input.m_encoders.m_getValue[408] * static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50));
            const Number v95 = MultiChannelNumber<Number, 1>::Splat(v94).Exp2()[0];
            const Number v96 = (v95 * static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56));
            const Number v97 = input.m_encoders.m_getValue[408];
            state.m_processor.m_stereo.m_processor.m_curves.m_high.m_previous = v97;
            state.m_processor.m_stereo.m_processor.m_curves.m_high.m_mapped = v96;
            v99 = v96;
        }
        else
        {
            const Number v98 = state.m_processor.m_stereo.m_processor.m_curves.m_high.m_mapped;
            v99 = v98;
        }

        const bool v100 = (state.m_processor.m_stereo.m_processor.m_curves.m_bass.m_previous != input.m_encoders.m_getValue[411]);
        const bool v101 = (v100 == true);
        Number v107;
        if (v101)
        {
            const Number v102 = (input.m_encoders.m_getValue[411] * v67);
            const Number v103 = MultiChannelNumber<Number, 1>::Splat(v102).Exp2()[0];
            const Number v104 = (v103 * v66);
            const Number v105 = input.m_encoders.m_getValue[411];
            state.m_processor.m_stereo.m_processor.m_curves.m_bass.m_previous = v105;
            state.m_processor.m_stereo.m_processor.m_curves.m_bass.m_mapped = v104;
            v107 = v104;
        }
        else
        {
            const Number v106 = state.m_processor.m_stereo.m_processor.m_curves.m_bass.m_mapped;
            v107 = v106;
        }

        const bool v108 = (state.m_processor.m_stereo.m_processor.m_curves.m_midFactor.m_previous != input.m_encoders.m_getValue[414]);
        const bool v109 = (v108 == true);
        Number v115;
        if (v109)
        {
            const Number v110 = (input.m_encoders.m_getValue[414] * static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50));
            const Number v111 = MultiChannelNumber<Number, 1>::Splat(v110).Exp2()[0];
            const Number v112 = (v111 * static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Number v113 = input.m_encoders.m_getValue[414];
            state.m_processor.m_stereo.m_processor.m_curves.m_midFactor.m_previous = v113;
            state.m_processor.m_stereo.m_processor.m_curves.m_midFactor.m_mapped = v112;
            v115 = v112;
        }
        else
        {
            const Number v114 = state.m_processor.m_stereo.m_processor.m_curves.m_midFactor.m_mapped;
            v115 = v114;
        }

        const bool v116 = (state.m_processor.m_stereo.m_processor.m_curves.m_highFactor.m_previous != input.m_encoders.m_getValue[417]);
        const bool v117 = (v116 == true);
        Number v123;
        if (v117)
        {
            const Number v118 = (input.m_encoders.m_getValue[417] * static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50));
            const Number v119 = MultiChannelNumber<Number, 1>::Splat(v118).Exp2()[0];
            const Number v120 = (v119 * static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Number v121 = input.m_encoders.m_getValue[417];
            state.m_processor.m_stereo.m_processor.m_curves.m_highFactor.m_previous = v121;
            state.m_processor.m_stereo.m_processor.m_curves.m_highFactor.m_mapped = v120;
            v123 = v120;
        }
        else
        {
            const Number v122 = state.m_processor.m_stereo.m_processor.m_curves.m_highFactor.m_mapped;
            v123 = v122;
        }

        const bool v124 = (state.m_processor.m_stereo.m_processor.m_curves.m_gain.m_previous != input.m_encoders.m_getValue[420]);
        const bool v125 = (v124 == true);
        Number v131;
        if (v125)
        {
            const Number v126 = (input.m_encoders.m_getValue[420] * static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51));
            const Number v127 = MultiChannelNumber<Number, 1>::Splat(v126).Exp2()[0];
            const Number v128 = (v127 * static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54));
            const Number v129 = input.m_encoders.m_getValue[420];
            state.m_processor.m_stereo.m_processor.m_curves.m_gain.m_previous = v129;
            state.m_processor.m_stereo.m_processor.m_curves.m_gain.m_mapped = v128;
            v131 = v128;
        }
        else
        {
            const Number v130 = state.m_processor.m_stereo.m_processor.m_curves.m_gain.m_mapped;
            v131 = v130;
        }

        typename MasteringInstallBus<Number, 4>::Input v132;
        v132.m_low = v9;
        v132.m_lowMid = v17;
        v132.m_highMid = v25;
        v132.m_high = v33;
        v132.m_bass = v41;
        v132.m_midFactor = v49;
        v132.m_highFactor = v57;
        v132.m_gain = v65;
        MasteringInstallBus<Number, 4>::Process(state.m_processor.m_quad, v132);
        typename MasteringInstallBus<Number, 2>::Input v133;
        v133.m_low = v75;
        v133.m_lowMid = v83;
        v133.m_highMid = v91;
        v133.m_high = v99;
        v133.m_bass = v107;
        v133.m_midFactor = v115;
        v133.m_highFactor = v123;
        v133.m_gain = v131;
        MasteringInstallBus<Number, 2>::Process(state.m_processor.m_stereo, v133);
        typename MasteringProcessBus<Number, 4>::Input v134;
        v134.m_x = input.m_live.m_quad;
        v134.m_monoBass = true;
        [[maybe_unused]] const auto v135 = MasteringProcessBus<Number, 4>::Process(state.m_processor.m_quad, v134);
        typename MasteringProcessBus<Number, 2>::Input v136;
        v136.m_x = input.m_live.m_stereo;
        v136.m_monoBass = true;
        [[maybe_unused]] const auto v137 = MasteringProcessBus<Number, 2>::Process(state.m_processor.m_stereo, v136);
        Output output;
        output.m_quad.m_bands[0].m_before = v135.m_bands[0].m_before;
        output.m_quad.m_bands[0].m_after = v135.m_bands[0].m_after;
        output.m_quad.m_bands[1].m_before = v135.m_bands[1].m_before;
        output.m_quad.m_bands[1].m_after = v135.m_bands[1].m_after;
        output.m_quad.m_bands[2].m_before = v135.m_bands[2].m_before;
        output.m_quad.m_bands[2].m_after = v135.m_bands[2].m_after;
        output.m_quad.m_bands[3].m_before = v135.m_bands[3].m_before;
        output.m_quad.m_bands[3].m_after = v135.m_bands[3].m_after;
        output.m_quad.m_master.m_before = v135.m_master.m_before;
        output.m_quad.m_master.m_after = v135.m_master.m_after;
        output.m_quad.m_sub = v135.m_sub;
        output.m_stereo.m_bands[0].m_before = v137.m_bands[0].m_before;
        output.m_stereo.m_bands[0].m_after = v137.m_bands[0].m_after;
        output.m_stereo.m_bands[1].m_before = v137.m_bands[1].m_before;
        output.m_stereo.m_bands[1].m_after = v137.m_bands[1].m_after;
        output.m_stereo.m_bands[2].m_before = v137.m_bands[2].m_before;
        output.m_stereo.m_bands[2].m_after = v137.m_bands[2].m_after;
        output.m_stereo.m_bands[3].m_before = v137.m_bands[3].m_before;
        output.m_stereo.m_bands[3].m_after = v137.m_bands[3].m_after;
        output.m_stereo.m_master.m_before = v137.m_master.m_before;
        output.m_stereo.m_master.m_after = v137.m_master.m_after;
        output.m_stereo.m_sub = v137.m_sub;
        return output;
    }

};
