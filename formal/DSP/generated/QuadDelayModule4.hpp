#pragma once

// Generated from SmartGridOne.Delay.run4. Do not edit.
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

#include "FourierStorage.hpp"
#include "QuadDelayInverseRead.hpp"
#include "QuadDelayFrame4.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct QuadDelayModule4
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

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
                                        Vector m_gain;
                                        Vector m_feedback1;
                                        Vector m_feedback2;
                                    } m_coefficients;

                                    Vector m_delay1;
                                    Vector m_delay2;
                                } m_first;

                                struct
                                {
                                    struct
                                    {
                                        Vector m_gain;
                                        Vector m_feedback1;
                                        Vector m_feedback2;
                                    } m_coefficients;

                                    Vector m_delay1;
                                    Vector m_delay2;
                                } m_second;

                            } m_first;

                            struct
                            {
                                struct
                                {
                                    struct
                                    {
                                        Vector m_gain;
                                        Vector m_feedback1;
                                        Vector m_feedback2;
                                    } m_coefficients;

                                    Vector m_delay1;
                                    Vector m_delay2;
                                } m_first;

                                struct
                                {
                                    struct
                                    {
                                        Vector m_gain;
                                        Vector m_feedback1;
                                        Vector m_feedback2;
                                    } m_coefficients;

                                    Vector m_delay1;
                                    Vector m_delay2;
                                } m_second;

                            } m_second;

                        } m_decimator;

                        size_t m_subSample;
                        struct
                        {
                            std::array<Vector, 16777216> m_delayLine;
                            double m_firstSampleTime;
                            double m_latestSampleTime;
                        } m_tape;

                        Vector m_envelope;
                    } m_writer;

                    struct
                    {
                        struct
                        {
                            std::array<Vector, 24576> m_buffer;
                            size_t m_index;
                        } m_ola;

                        struct
                        {
                            size_t m_remaining;
                        } m_clock;

                    } m_playback;

                    struct
                    {
                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    Vector m_G;
                                    Vector m_s;
                                } m_lowPass;

                            } m_highPass;

                            struct
                            {
                                Vector m_G;
                                Vector m_s;
                            } m_lowPass;

                        } m_state;

                    } m_damping;

                } m_audio;

                struct
                {
                    std::array<size_t, 4> m_loopSelector;
                } m_heads;

                struct
                {
                    std::array<double, 4> m_readPhase;
                    std::array<float, 4> m_relativeReadPosition;
                    std::array<double, 4> m_loopPeriod;
                } m_headOutput;

                struct
                {
                    std::array<std::tuple<size_t, size_t>, 4> m_shift;
                    Vector m_shiftFade;
                    Vector m_unisonDetune;
                    Vector m_unisonGain;
                    Vector m_slew;
                } m_grain;

                struct
                {
                    struct
                    {
                        FourierOwnedSamples<float, 4, 4096> m_previous;
                        FourierOwnedSamples<float, 4, 4096> m_current;
                        FourierOwnedSpectrum<float, 4, 4096> m_analysis;
                        FourierOwnedSpectrum<float, 4, 4096> m_synthesis;
                        FourierOwnedSamples<float, 4, 16384> m_output;
                        FourierOwnedWorkspace<float, 4, 16384> m_workspace;
                    } m_transform;

                    std::array<std::array<float, 4>, 2048> m_analysisMagnitude;
                    std::array<std::array<float, 4>, 2048> m_previousMagnitude;
                    std::array<std::array<float, 4>, 2048> m_analysisPhase;
                    std::array<std::array<float, 4>, 2048> m_previousPhase;
                    std::array<std::array<double, 4>, 2048> m_omega;
                    std::array<std::array<float, 4>, 2048> m_synthesisMagnitude;
                    std::array<std::array<std::array<double, 4>, 2048>, 3> m_oscillatorPhase;
                    std::array<std::tuple<std::array<std::uint8_t, 2048>, std::array<std::tuple<std::int16_t, std::int16_t, double, bool>, 2048>, std::array<std::uint16_t, 2048>, size_t>, 4> m_graph;
                    std::array<std::uint64_t, 4> m_rng;
                    std::array<float, 4> m_slew;
                } m_resynth;

            } m_core;

            struct
            {
                struct
                {
                    float m_relativeWrite;
                    std::array<float, 4> m_rotation;
                    Vector m_base;
                    Vector m_width;
                    Vector m_feedback;
                    Vector m_phaseModulation;
                } m_mapped;

            } m_spec;

        } m_processor;

        struct
        {
            double m_alpha;
            std::array<double, 4> m_phases;
        } m_rotation;

        Vector m_unisonLog2Base;
    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2, typename Borrowed3, typename Borrowed4, typename Borrowed5>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            struct
            {
                struct
                {
                    const Borrowed1& m_value;
                } m_sample;

                struct
                {
                    const Borrowed2& m_value;
                } m_tail;

                size_t m_hostSample;
                struct
                {
                    double m_phase;
                    std::array<double, 6> m_cycleRatio;
                    std::array<bool, 6> m_crossed;
                } m_time;

                double m_missing;
                double m_cutoff;
                struct
                {
                    const Borrowed3& m_value;
                } m_inverse;

                struct
                {
                    const Borrowed4& m_value;
                } m_hannCosine;

                struct
                {
                    const Borrowed5& m_value;
                } m_synthesisCosine;

            } m_signal;

            struct
            {
                std::array<size_t, 4> m_rotate;
                std::array<size_t, 4> m_loop;
                std::array<size_t, 4> m_speed;
                std::array<size_t, 4> m_shift;
            } m_switches;

        } m_live;

    };

    struct Output
    {
        Vector m_sample;
        double m_writeHead;
        Vector m_loopTicks;
    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2, typename Borrowed3, typename Borrowed4, typename Borrowed5>
    static Output Process(State& state, [[maybe_unused]] const Input<EncoderReader, Borrowed1, Borrowed2, Borrowed3, Borrowed4, Borrowed5>& input)
    {
        const Vector v0 = state.m_unisonLog2Base;
        const double v1 = state.m_rotation.m_alpha;
        std::array<double, 4> v3;
        for (std::size_t v4 = 0; v4 < 4; ++v4)
        {
            const double v5 = static_cast<double>(input.m_live.m_switches.m_rotate[v4]);
            const double v6 = (v5 * 0x10000000000000p-54);
            const double v7 = (1.0 - v1);
            const double v8 = state.m_rotation.m_phases[v4];
            const double v9 = (v7 * v8);
            const double v10 = std::fma(v1, v6, v9);
            v3[v4] = v10;
        }

        state.m_rotation.m_phases = v3;
        const Vector v11 = (input.m_encoders.m_getValue[219] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-20f : 0x14000000000000p-49)));
        const Vector v12 = v11.Exp2();
        const Vector v13 = (v12 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-36f : 0x10000000000000p-65)));
        const Vector v14 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb00000p-20f : 0x16000000000000p-49)) * input.m_encoders.m_getValue[222]);
        const Vector v15 = v14.Exp2();
        const Vector v16 = (input.m_encoders.m_getValue[216] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcae00dp-22f : 0x195c01a39fbd68p-51)));
        const Vector v17 = v16.Exp2();
        const Vector v18 = (v17 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v19 = (v18 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-20f : 0x10000000000000p-49)));
        const Vector v20 = (v19 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-23f : 0x14000000000000p-52)));
        const Vector v21 = (input.m_encoders.m_getValue[234] * v0);
        const Vector v22 = v21.Exp2();
        const Vector v23 = Vector::Splat(static_cast<Number>(3));
        const Vector v24 = (input.m_encoders.m_getValue[234] * v23);
        const Vector v25 = Vector::Splat(static_cast<Number>(3));
        const Vector v26 = (input.m_encoders.m_getValue[234] * v25);
        const Vector v27 = Vector::IfLess(v24, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v26, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v28 = (v27 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8a4d3cp-21f : 0x1149a784bcd1b9p-50)));
        const Vector v29 = v28.Exp2();
        const Vector v30 = (v29 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v31 = (v30 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x980000p-19f : 0x13000000000000p-48)));
        const Vector v32 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[225]);
        const Vector v33 = (v32 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb00000p-20f : 0x16000000000000p-49)));
        const Vector v34 = v33.Exp2();
        const Vector v35 = (v34 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-35f : 0x10000000000000p-64)));
        const Vector v36 = Vector::IfLess(input.m_encoders.m_getValue[225], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-28f : 0x1999999999999ap-57)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v35);
        const Vector v37 = (input.m_encoders.m_getValue[240] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffe000p-12f : 0x1ffc0000000000p-41)));
        const double v38 = std::floor(input.m_live.m_signal.m_time.m_phase);
        const double v39 = (input.m_live.m_signal.m_time.m_phase - v38);
        const float v40 = static_cast<float>(v39);
        std::array<size_t, 4> v41;
        for (std::size_t v42 = 0; v42 < 4; ++v42)
        {
            const size_t v43 = (static_cast<size_t>(5) - static_cast<size_t>(input.m_live.m_switches.m_loop[v42]));
            v41[v42] = v43;
        }

        std::array<double, 4> v44;
        for (std::size_t v45 = 0; v45 < 4; ++v45)
        {
            const bool v46 = (input.m_live.m_switches.m_speed[v45] == 0);
            bool v47;
            if (v46)
            {
                v47 = true;
            }
            else
            {
                v47 = false;
            }

            const bool v48 = (v47 == true);
            double v115;
            if (v48)
            {
                const double v49 = (-0x10000000000000p-50);
                v115 = v49;
            }
            else
            {
                const bool v50 = (input.m_live.m_switches.m_speed[v45] == 1);
                bool v51;
                if (v50)
                {
                    v51 = true;
                }
                else
                {
                    v51 = false;
                }

                const bool v52 = (v51 == true);
                double v114;
                if (v52)
                {
                    const double v53 = (-0x18000000000000p-51);
                    v114 = v53;
                }
                else
                {
                    const bool v54 = (input.m_live.m_switches.m_speed[v45] == 2);
                    bool v55;
                    if (v54)
                    {
                        v55 = true;
                    }
                    else
                    {
                        v55 = false;
                    }

                    const bool v56 = (v55 == true);
                    double v113;
                    if (v56)
                    {
                        const double v57 = (-0x10000000000000p-51);
                        v113 = v57;
                    }
                    else
                    {
                        const bool v58 = (input.m_live.m_switches.m_speed[v45] == 3);
                        bool v59;
                        if (v58)
                        {
                            v59 = true;
                        }
                        else
                        {
                            v59 = false;
                        }

                        const bool v60 = (v59 == true);
                        double v112;
                        if (v60)
                        {
                            const double v61 = (-0x18000000000000p-52);
                            v112 = v61;
                        }
                        else
                        {
                            const bool v62 = (input.m_live.m_switches.m_speed[v45] == 4);
                            bool v63;
                            if (v62)
                            {
                                v63 = true;
                            }
                            else
                            {
                                v63 = false;
                            }

                            const bool v64 = (v63 == true);
                            double v111;
                            if (v64)
                            {
                                const double v65 = (-0x10000000000000p-50);
                                const double v66 = (v65 / 0x18000000000000p-51);
                                v111 = v66;
                            }
                            else
                            {
                                const bool v67 = (input.m_live.m_switches.m_speed[v45] == 5);
                                bool v68;
                                if (v67)
                                {
                                    v68 = true;
                                }
                                else
                                {
                                    v68 = false;
                                }

                                const bool v69 = (v68 == true);
                                double v110;
                                if (v69)
                                {
                                    const double v70 = (-1.0);
                                    v110 = v70;
                                }
                                else
                                {
                                    const bool v71 = (input.m_live.m_switches.m_speed[v45] == 6);
                                    bool v72;
                                    if (v71)
                                    {
                                        v72 = true;
                                    }
                                    else
                                    {
                                        v72 = false;
                                    }

                                    const bool v73 = (v72 == true);
                                    double v109;
                                    if (v73)
                                    {
                                        const double v74 = (-0x10000000000000p-53);
                                        v109 = v74;
                                    }
                                    else
                                    {
                                        const bool v75 = (input.m_live.m_switches.m_speed[v45] == 7);
                                        bool v76;
                                        if (v75)
                                        {
                                            v76 = true;
                                        }
                                        else
                                        {
                                            v76 = false;
                                        }

                                        const bool v77 = (v76 == true);
                                        double v108;
                                        if (v77)
                                        {
                                            const double v78 = (-0x10000000000000p-54);
                                            v108 = v78;
                                        }
                                        else
                                        {
                                            const bool v79 = (input.m_live.m_switches.m_speed[v45] == 8);
                                            bool v80;
                                            if (v79)
                                            {
                                                v80 = true;
                                            }
                                            else
                                            {
                                                v80 = false;
                                            }

                                            const bool v81 = (v80 == true);
                                            double v107;
                                            if (v81)
                                            {
                                                v107 = 0x10000000000000p-54;
                                            }
                                            else
                                            {
                                                const bool v82 = (input.m_live.m_switches.m_speed[v45] == 9);
                                                bool v83;
                                                if (v82)
                                                {
                                                    v83 = true;
                                                }
                                                else
                                                {
                                                    v83 = false;
                                                }

                                                const bool v84 = (v83 == true);
                                                double v106;
                                                if (v84)
                                                {
                                                    v106 = 0x10000000000000p-53;
                                                }
                                                else
                                                {
                                                    const bool v85 = (input.m_live.m_switches.m_speed[v45] == 10);
                                                    bool v86;
                                                    if (v85)
                                                    {
                                                        v86 = true;
                                                    }
                                                    else
                                                    {
                                                        v86 = false;
                                                    }

                                                    const bool v87 = (v86 == true);
                                                    double v105;
                                                    if (v87)
                                                    {
                                                        v105 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        const bool v88 = (input.m_live.m_switches.m_speed[v45] == 11);
                                                        bool v89;
                                                        if (v88)
                                                        {
                                                            v89 = true;
                                                        }
                                                        else
                                                        {
                                                            v89 = false;
                                                        }

                                                        const bool v90 = (v89 == true);
                                                        double v104;
                                                        if (v90)
                                                        {
                                                            const double v91 = (0x10000000000000p-50 / 0x18000000000000p-51);
                                                            v104 = v91;
                                                        }
                                                        else
                                                        {
                                                            const bool v92 = (input.m_live.m_switches.m_speed[v45] == 12);
                                                            bool v93;
                                                            if (v92)
                                                            {
                                                                v93 = true;
                                                            }
                                                            else
                                                            {
                                                                v93 = false;
                                                            }

                                                            const bool v94 = (v93 == true);
                                                            double v103;
                                                            if (v94)
                                                            {
                                                                v103 = 0x18000000000000p-52;
                                                            }
                                                            else
                                                            {
                                                                const bool v95 = (input.m_live.m_switches.m_speed[v45] == 13);
                                                                bool v96;
                                                                if (v95)
                                                                {
                                                                    v96 = true;
                                                                }
                                                                else
                                                                {
                                                                    v96 = false;
                                                                }

                                                                const bool v97 = (v96 == true);
                                                                double v102;
                                                                if (v97)
                                                                {
                                                                    v102 = 0x10000000000000p-51;
                                                                }
                                                                else
                                                                {
                                                                    const bool v98 = (input.m_live.m_switches.m_speed[v45] == 14);
                                                                    bool v99;
                                                                    if (v98)
                                                                    {
                                                                        v99 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v99 = false;
                                                                    }

                                                                    const bool v100 = (v99 == true);
                                                                    double v101;
                                                                    if (v100)
                                                                    {
                                                                        v101 = 0x18000000000000p-51;
                                                                    }
                                                                    else
                                                                    {
                                                                        v101 = 0x10000000000000p-50;
                                                                    }

                                                                    v102 = v101;
                                                                }

                                                                v103 = v102;
                                                            }

                                                            v104 = v103;
                                                        }

                                                        v105 = v104;
                                                    }

                                                    v106 = v105;
                                                }

                                                v107 = v106;
                                            }

                                            v108 = v107;
                                        }

                                        v109 = v108;
                                    }

                                    v110 = v109;
                                }

                                v111 = v110;
                            }

                            v112 = v111;
                        }

                        v113 = v112;
                    }

                    v114 = v113;
                }

                v115 = v114;
            }

            v44[v45] = v115;
        }

        std::array<std::tuple<size_t, size_t>, 4> v116;
        for (std::size_t v117 = 0; v117 < 4; ++v117)
        {
            const bool v118 = (input.m_live.m_switches.m_shift[v117] == 0);
            bool v119;
            if (v118)
            {
                v119 = true;
            }
            else
            {
                v119 = false;
            }

            const bool v120 = (v119 == true);
            size_t v161;
            size_t v162;
            if (v120)
            {
                v161 = 1;
                v162 = 2;
            }
            else
            {
                const bool v121 = (input.m_live.m_switches.m_shift[v117] == 1);
                bool v122;
                if (v121)
                {
                    v122 = true;
                }
                else
                {
                    v122 = false;
                }

                const bool v123 = (v122 == true);
                size_t v159;
                size_t v160;
                if (v123)
                {
                    v159 = 2;
                    v160 = 3;
                }
                else
                {
                    const bool v124 = (input.m_live.m_switches.m_shift[v117] == 2);
                    bool v125;
                    if (v124)
                    {
                        v125 = true;
                    }
                    else
                    {
                        v125 = false;
                    }

                    const bool v126 = (v125 == true);
                    size_t v157;
                    size_t v158;
                    if (v126)
                    {
                        v157 = 3;
                        v158 = 4;
                    }
                    else
                    {
                        const bool v127 = (input.m_live.m_switches.m_shift[v117] == 3);
                        bool v128;
                        if (v127)
                        {
                            v128 = true;
                        }
                        else
                        {
                            v128 = false;
                        }

                        const bool v129 = (v128 == true);
                        size_t v155;
                        size_t v156;
                        if (v129)
                        {
                            v155 = 3;
                            v156 = 5;
                        }
                        else
                        {
                            const bool v130 = (input.m_live.m_switches.m_shift[v117] == 4);
                            bool v131;
                            if (v130)
                            {
                                v131 = true;
                            }
                            else
                            {
                                v131 = false;
                            }

                            const bool v132 = (v131 == true);
                            size_t v153;
                            size_t v154;
                            if (v132)
                            {
                                v153 = 4;
                                v154 = 5;
                            }
                            else
                            {
                                const bool v133 = (input.m_live.m_switches.m_shift[v117] == 5);
                                bool v134;
                                if (v133)
                                {
                                    v134 = true;
                                }
                                else
                                {
                                    v134 = false;
                                }

                                const bool v135 = (v134 == true);
                                size_t v151;
                                size_t v152;
                                if (v135)
                                {
                                    v151 = 5;
                                    v152 = 4;
                                }
                                else
                                {
                                    const bool v136 = (input.m_live.m_switches.m_shift[v117] == 6);
                                    bool v137;
                                    if (v136)
                                    {
                                        v137 = true;
                                    }
                                    else
                                    {
                                        v137 = false;
                                    }

                                    const bool v138 = (v137 == true);
                                    size_t v149;
                                    size_t v150;
                                    if (v138)
                                    {
                                        v149 = 5;
                                        v150 = 3;
                                    }
                                    else
                                    {
                                        const bool v139 = (input.m_live.m_switches.m_shift[v117] == 7);
                                        bool v140;
                                        if (v139)
                                        {
                                            v140 = true;
                                        }
                                        else
                                        {
                                            v140 = false;
                                        }

                                        const bool v141 = (v140 == true);
                                        size_t v147;
                                        size_t v148;
                                        if (v141)
                                        {
                                            v147 = 4;
                                            v148 = 3;
                                        }
                                        else
                                        {
                                            const bool v142 = (input.m_live.m_switches.m_shift[v117] == 8);
                                            bool v143;
                                            if (v142)
                                            {
                                                v143 = true;
                                            }
                                            else
                                            {
                                                v143 = false;
                                            }

                                            const bool v144 = (v143 == true);
                                            size_t v145;
                                            size_t v146;
                                            if (v144)
                                            {
                                                v145 = 3;
                                                v146 = 2;
                                            }
                                            else
                                            {
                                                v145 = 2;
                                                v146 = 1;
                                            }

                                            v147 = v145;
                                            v148 = v146;
                                        }

                                        v149 = v147;
                                        v150 = v148;
                                    }

                                    v151 = v149;
                                    v152 = v150;
                                }

                                v153 = v151;
                                v154 = v152;
                            }

                            v155 = v153;
                            v156 = v154;
                        }

                        v157 = v155;
                        v158 = v156;
                    }

                    v159 = v157;
                    v160 = v158;
                }

                v161 = v159;
                v162 = v160;
            }

            const size_t v163 = std::gcd<size_t, size_t>(v161, v162);
            const size_t v164 = (static_cast<size_t>(v161) / static_cast<size_t>(v163));
            const size_t v165 = (static_cast<size_t>(v162) / static_cast<size_t>(v163));
            std::get<0>(v116[v117]) = v164;
            std::get<1>(v116[v117]) = v165;
        }

        std::array<float, 4> v166;
        for (std::size_t v167 = 0; v167 < 4; ++v167)
        {
            const float v168 = static_cast<float>(v3[v167]);
            v166[v167] = v168;
        }

        state.m_processor.m_spec.m_mapped.m_relativeWrite = v40;
        state.m_processor.m_spec.m_mapped.m_rotation = v166;
        state.m_processor.m_spec.m_mapped.m_base = v13;
        state.m_processor.m_spec.m_mapped.m_width = v15;
        state.m_processor.m_spec.m_mapped.m_feedback = v20;
        state.m_processor.m_spec.m_mapped.m_phaseModulation = v37;
        const Vector v174 = input.m_encoders.m_getValue[243];
        state.m_processor.m_core.m_grain.m_shift = v116;
        state.m_processor.m_core.m_grain.m_shiftFade = v174;
        state.m_processor.m_core.m_grain.m_unisonDetune = v22;
        state.m_processor.m_core.m_grain.m_unisonGain = v31;
        state.m_processor.m_core.m_grain.m_slew = v36;
        const Vector v175 = Vector::IfLess(v13, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v13, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v176 = Math4096::TanPi(v175);
        const Vector v177 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v176);
        const Vector v178 = (v176 / v177);
        state.m_processor.m_core.m_audio.m_damping.m_state.m_highPass.m_lowPass.m_G = v178;
        const Vector v181 = (v13 * v15);
        const Vector v182 = (v13 * v15);
        const Vector v183 = Vector::IfLess(v181, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v182, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v184 = Math4096::TanPi(v183);
        const Vector v185 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v184);
        const Vector v186 = (v184 / v185);
        state.m_processor.m_core.m_audio.m_damping.m_state.m_lowPass.m_G = v186;
        std::array<size_t, 4> v192;
        for (std::size_t v193 = 0; v193 < 4; ++v193)
        {
            const size_t v194 = state.m_processor.m_core.m_heads.m_loopSelector[v193];
            const bool v195 = (v194 == v41[v193]);
            size_t v202;
            if (v195)
            {
                const size_t v196 = state.m_processor.m_core.m_heads.m_loopSelector[v193];
                v202 = v196;
            }
            else
            {
                const size_t v197 = state.m_processor.m_core.m_heads.m_loopSelector[v193];
                bool v198;
                if (input.m_live.m_signal.m_time.m_crossed[v197])
                {
                    v198 = input.m_live.m_signal.m_time.m_crossed[v41[v193]];
                }
                else
                {
                    v198 = false;
                }

                const bool v199 = (v198 == true);
                size_t v201;
                if (v199)
                {
                    v201 = v41[v193];
                }
                else
                {
                    const size_t v200 = state.m_processor.m_core.m_heads.m_loopSelector[v193];
                    v201 = v200;
                }

                v202 = v201;
            }

            v192[v193] = v202;
        }

        std::array<double, 4> v203;
        for (std::size_t v204 = 0; v204 < 4; ++v204)
        {
            const double v205 = (1.0 / input.m_live.m_signal.m_time.m_cycleRatio[v192[v204]]);
            v203[v204] = v205;
        }

        std::array<double, 4> v206;
        for (std::size_t v207 = 0; v207 < 4; ++v207)
        {
            std::array<float, 4> v208;
            for (std::size_t v209 = 0; v209 < 4; ++v209)
            {
                static_assert(Size == 4);
                const float v210 = static_cast<float>(input.m_encoders.m_getValue[210][v209]);
                v208[v209] = v210;
            }

            const bool v211 = (v208[v207] == 0.0f);
            const bool v212 = (v211 == true);
            double v214;
            if (v212)
            {
                v214 = 1.0;
            }
            else
            {
                const double v213 = static_cast<double>(v208[v207]);
                v214 = v213;
            }

            const double v215 = (input.m_live.m_signal.m_time.m_phase * v44[v207]);
            const double v216 = (v203[v207] * v214);
            const double v217 = (v215 - v216);
            const double v218 = (input.m_live.m_signal.m_time.m_phase - v203[v207]);
            const double v219 = (input.m_live.m_signal.m_time.m_phase - v218);
            const double v220 = (v217 - v218);
            const double v221 = (v220 / v219);
            const double v222 = std::floor(v221);
            const double v223 = (v219 * v222);
            const double v224 = (v217 - v223);
            v206[v207] = v224;
        }

        std::array<float, 4> v225;
        for (std::size_t v226 = 0; v226 < 4; ++v226)
        {
            const double v227 = std::floor(v206[v226]);
            const double v228 = (v206[v226] - v227);
            const float v229 = static_cast<float>(v228);
            v225[v226] = v229;
        }

        state.m_processor.m_core.m_heads.m_loopSelector = v192;
        state.m_processor.m_core.m_headOutput.m_readPhase = v206;
        state.m_processor.m_core.m_headOutput.m_relativeReadPosition = v225;
        state.m_processor.m_core.m_headOutput.m_loopPeriod = v203;
        const std::array<float, 4> v231 = state.m_processor.m_spec.m_mapped.m_rotation;
        const Vector v234 = state.m_processor.m_spec.m_mapped.m_feedback;
        const Vector v235 = state.m_processor.m_spec.m_mapped.m_phaseModulation;
        const Vector v236 = (input.m_live.m_signal.m_tail.m_value * v234);
        const Vector v237 = (input.m_live.m_signal.m_sample.m_value + v236);
        const Vector v238 = (v237 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v239 = (v238 * v238);
        const Vector v240 = (v238 * (v239 + Vector::Splat(27)));
        const Vector v241 = Vector::FusedMultiplyAdd(v238 * Vector::Splat(9), v238, Vector::Splat(27));
        const Vector v242 = (v240 / v241);
        const Vector v243 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v242));
        const Vector v244 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v245 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * (v244 + Vector::Splat(27)));
        const Vector v246 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * Vector::Splat(9), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(27));
        const Vector v247 = (v245 / v246);
        const Vector v248 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v247));
        const Vector v249 = (v243 / v248);
        const bool v250 = (4 == 1);
        if (v250)
        {
            const size_t v251 = state.m_processor.m_core.m_audio.m_writer.m_subSample;
            const bool v252 = (v251 < 3);
            if (v252)
            {
                const size_t v253 = (static_cast<size_t>(v251) + static_cast<size_t>(1));
                state.m_processor.m_core.m_audio.m_writer.m_subSample = v253;
            }
            else
            {
                const size_t v254 = 0;
                state.m_processor.m_core.m_audio.m_writer.m_subSample = v254;
                const size_t v255 = (static_cast<size_t>(input.m_live.m_signal.m_hostSample) % static_cast<size_t>(16777216));
                const double v256 = static_cast<double>(input.m_live.m_signal.m_hostSample);
                const bool v257 = (v256 < state.m_processor.m_core.m_audio.m_writer.m_tape.m_firstSampleTime);
                double v258;
                if (v257)
                {
                    v258 = v256;
                }
                else
                {
                    v258 = state.m_processor.m_core.m_audio.m_writer.m_tape.m_firstSampleTime;
                }

                state.m_processor.m_core.m_audio.m_writer.m_tape.m_delayLine[v255] = v249;
                state.m_processor.m_core.m_audio.m_writer.m_tape.m_firstSampleTime = v258;
                state.m_processor.m_core.m_audio.m_writer.m_tape.m_latestSampleTime = v256;
                const Vector v259 = v249.Abs();
                state.m_processor.m_core.m_audio.m_writer.m_envelope = v259;
            }

        }
        else
        {
            const Vector v260 = (state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_first.m_coefficients.m_gain * v249);
            const Vector v261 = (v260 + state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_first.m_delay1);
            const Vector v262 = (v260 + v260);
            const Vector v263 = (v262 + state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_first.m_delay2);
            const Vector v264 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_first.m_coefficients.m_feedback1, v261, v263);
            const Vector v265 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_first.m_coefficients.m_feedback2, v261, v260);
            const Vector v266 = (state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_second.m_coefficients.m_gain * v261);
            const Vector v267 = (v266 + state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_second.m_delay1);
            const Vector v268 = (v266 + v266);
            const Vector v269 = (v268 + state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_second.m_delay2);
            const Vector v270 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_second.m_coefficients.m_feedback1, v267, v269);
            const Vector v271 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_second.m_coefficients.m_feedback2, v267, v266);
            const Vector v272 = (state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_first.m_coefficients.m_gain * v267);
            const Vector v273 = (v272 + state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_first.m_delay1);
            const Vector v274 = (v272 + v272);
            const Vector v275 = (v274 + state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_first.m_delay2);
            const Vector v276 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_first.m_coefficients.m_feedback1, v273, v275);
            const Vector v277 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_first.m_coefficients.m_feedback2, v273, v272);
            const Vector v278 = (state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_second.m_coefficients.m_gain * v273);
            const Vector v279 = (v278 + state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_second.m_delay1);
            const Vector v280 = (v278 + v278);
            const Vector v281 = (v280 + state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_second.m_delay2);
            const Vector v282 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_second.m_coefficients.m_feedback1, v279, v281);
            const Vector v283 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_second.m_coefficients.m_feedback2, v279, v278);
            state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_first.m_delay1 = v264;
            state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_first.m_delay2 = v265;
            state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_second.m_delay1 = v270;
            state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_second.m_delay2 = v271;
            state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_first.m_delay1 = v276;
            state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_first.m_delay2 = v277;
            state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_second.m_delay1 = v282;
            state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_second.m_delay2 = v283;
            const size_t v284 = state.m_processor.m_core.m_audio.m_writer.m_subSample;
            const bool v285 = (v284 < 3);
            if (v285)
            {
                const size_t v286 = (static_cast<size_t>(v284) + static_cast<size_t>(1));
                state.m_processor.m_core.m_audio.m_writer.m_subSample = v286;
            }
            else
            {
                const size_t v287 = 0;
                state.m_processor.m_core.m_audio.m_writer.m_subSample = v287;
                const size_t v288 = (static_cast<size_t>(input.m_live.m_signal.m_hostSample) % static_cast<size_t>(16777216));
                const double v289 = static_cast<double>(input.m_live.m_signal.m_hostSample);
                const bool v290 = (v289 < state.m_processor.m_core.m_audio.m_writer.m_tape.m_firstSampleTime);
                double v291;
                if (v290)
                {
                    v291 = v289;
                }
                else
                {
                    v291 = state.m_processor.m_core.m_audio.m_writer.m_tape.m_firstSampleTime;
                }

                state.m_processor.m_core.m_audio.m_writer.m_tape.m_delayLine[v288] = v279;
                state.m_processor.m_core.m_audio.m_writer.m_tape.m_firstSampleTime = v291;
                state.m_processor.m_core.m_audio.m_writer.m_tape.m_latestSampleTime = v289;
                const Vector v292 = v279.Abs();
                state.m_processor.m_core.m_audio.m_writer.m_envelope = v292;
            }

        }

        const size_t v294 = state.m_processor.m_core.m_audio.m_playback.m_ola.m_index;
        const Vector v295 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(4096ULL)));
        const Vector v296 = (v295 - v235);
        const Vector v297 = (-v296);
        const Vector v298 = v297.Floor();
        const Vector v299 = (-v298);
        const Vector v300 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(4096ULL)));
        const Vector v301 = (v300 - v235);
        const Vector v302 = (v299 - v301);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v303 = v299.template Convert<std::uint32_t>();
        static_assert(Size == 4);
        Vector v304{};
        Vector v305{};
        Vector v306{};
        Vector v307{};
        for (std::size_t v308 = 0; v308 < 4; ++v308)
        {
            const bool v309 = (v303[v308] < 8192);
            size_t v311;
            if (v309)
            {
                v311 = v303[v308];
            }
            else
            {
                const size_t v310 = (static_cast<size_t>(8192) - static_cast<size_t>(2));
                v311 = v310;
            }

            const bool v312 = (v311 <= v294);
            size_t v316;
            if (v312)
            {
                const size_t v313 = (static_cast<size_t>(v294) - static_cast<size_t>(v311));
                v316 = v313;
            }
            else
            {
                const size_t v314 = (static_cast<size_t>(24576) - static_cast<size_t>(v311));
                const size_t v315 = (static_cast<size_t>(v294) + static_cast<size_t>(v314));
                v316 = v315;
            }

            const bool v317 = (0 < v316);
            size_t v320;
            if (v317)
            {
                const size_t v318 = (static_cast<size_t>(v316) - static_cast<size_t>(1));
                v320 = v318;
            }
            else
            {
                const size_t v319 = (static_cast<size_t>(24576) - static_cast<size_t>(1));
                v320 = v319;
            }

            const size_t v321 = (static_cast<size_t>(v316) + static_cast<size_t>(1));
            const bool v322 = (v321 < 24576);
            size_t v326;
            if (v322)
            {
                const size_t v323 = (static_cast<size_t>(v316) + static_cast<size_t>(1));
                v326 = v323;
            }
            else
            {
                const size_t v324 = (static_cast<size_t>(v316) + static_cast<size_t>(1));
                const size_t v325 = (static_cast<size_t>(v324) - static_cast<size_t>(24576));
                v326 = v325;
            }

            const size_t v327 = (static_cast<size_t>(v316) + static_cast<size_t>(2));
            const bool v328 = (v327 < 24576);
            size_t v332;
            if (v328)
            {
                const size_t v329 = (static_cast<size_t>(v316) + static_cast<size_t>(2));
                v332 = v329;
            }
            else
            {
                const size_t v330 = (static_cast<size_t>(v316) + static_cast<size_t>(2));
                const size_t v331 = (static_cast<size_t>(v330) - static_cast<size_t>(24576));
                v332 = v331;
            }

            const Vector v333 = state.m_processor.m_core.m_audio.m_playback.m_ola.m_buffer[v320];
            const Vector v334 = state.m_processor.m_core.m_audio.m_playback.m_ola.m_buffer[v316];
            const Vector v335 = state.m_processor.m_core.m_audio.m_playback.m_ola.m_buffer[v326];
            const Vector v336 = state.m_processor.m_core.m_audio.m_playback.m_ola.m_buffer[v332];
            v304[v308] = v333[v308];
            v305[v308] = v334[v308];
            v306[v308] = v335[v308];
            v307[v308] = v336[v308];
        }

        const Vector v338 = (v304 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-24f : -0x10000000000000p-53)));
        const Vector v339 = (v305 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-23f : 0x18000000000000p-52)));
        const Vector v340 = (v338 + v339);
        const Vector v341 = (v306 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-23f : 0x18000000000000p-52)));
        const Vector v342 = (v340 - v341);
        const Vector v343 = (v307 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v344 = (v342 + v343);
        const Vector v345 = (v305 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-22f : 0x14000000000000p-51)));
        const Vector v346 = (v304 - v345);
        const Vector v347 = (v306 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v348 = (v346 + v347);
        const Vector v349 = (v307 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v350 = (v348 - v349);
        const Vector v352 = (v304 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-24f : -0x10000000000000p-53)));
        const Vector v353 = (v306 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v354 = (v352 + v353);
        const Vector v355 = (v344 * v302);
        const Vector v356 = (v355 + v350);
        const Vector v357 = (v356 * v302);
        const Vector v358 = (v357 + v354);
        const Vector v359 = (v358 * v302);
        const Vector v360 = (v359 + v305);
        const size_t v362 = state.m_processor.m_core.m_audio.m_playback.m_ola.m_index;
        const size_t v363 = (static_cast<size_t>(v362) + static_cast<size_t>(16384));
        const bool v364 = (v363 < 24576);
        size_t v368;
        if (v364)
        {
            const size_t v365 = (static_cast<size_t>(v362) + static_cast<size_t>(16384));
            v368 = v365;
        }
        else
        {
            const size_t v366 = (static_cast<size_t>(v362) + static_cast<size_t>(16384));
            const size_t v367 = (static_cast<size_t>(v366) - static_cast<size_t>(24576));
            v368 = v367;
        }

        const size_t v369 = (static_cast<size_t>(v362) + static_cast<size_t>(1));
        const bool v370 = (v369 < 24576);
        size_t v374;
        if (v370)
        {
            const size_t v371 = (static_cast<size_t>(v362) + static_cast<size_t>(1));
            v374 = v371;
        }
        else
        {
            const size_t v372 = (static_cast<size_t>(v362) + static_cast<size_t>(1));
            const size_t v373 = (static_cast<size_t>(v372) - static_cast<size_t>(24576));
            v374 = v373;
        }

        const Vector v375 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_processor.m_core.m_audio.m_playback.m_ola.m_buffer[v368] = v375;
        state.m_processor.m_core.m_audio.m_playback.m_ola.m_index = v374;
        const size_t v376 = state.m_processor.m_core.m_audio.m_playback.m_clock.m_remaining;
        const bool v377 = (v376 <= 1);
        bool v380;
        if (v377)
        {
            const size_t v378 = 4096;
            state.m_processor.m_core.m_audio.m_playback.m_clock.m_remaining = v378;
            v380 = true;
        }
        else
        {
            const size_t v379 = (static_cast<size_t>(v376) - static_cast<size_t>(1));
            state.m_processor.m_core.m_audio.m_playback.m_clock.m_remaining = v379;
            v380 = false;
        }

        const Vector v381 = (v360 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-23f : 0x18000000000000p-52)));
        const bool v382 = (4 == 4);
        Vector v408;
        if (v382)
        {
            std::array<std::tuple<size_t, size_t, float>, 4> v383;
            for (std::size_t v384 = 0; v384 < 4; ++v384)
            {
                const float v385 = (v231[v384] * 0x800000p-21f);
                const double v386 = static_cast<double>(v385);
                const std::int64_t v387 = static_cast<std::int64_t>(v386);
                const std::int64_t v388 = CodegenInteger::FloorMod(v387, static_cast<std::int64_t>(4LL));
                const size_t v389 = static_cast<size_t>(v388);
                const size_t v390 = (static_cast<size_t>(v384) + static_cast<size_t>(v389));
                const size_t v391 = (static_cast<size_t>(v390) % static_cast<size_t>(4));
                const size_t v392 = (static_cast<size_t>(v391) + static_cast<size_t>(1));
                const size_t v393 = (static_cast<size_t>(v392) % static_cast<size_t>(4));
                const double v394 = static_cast<double>(v387);
                const float v395 = static_cast<float>(v394);
                const float v396 = (v385 - v395);
                std::get<0>(v383[v384]) = v391;
                std::get<1>(v383[v384]) = v393;
                std::get<2>(v383[v384]) = v396;
            }

            static_assert(Size == 4);
            Vector v397{};
            Vector v398{};
            for (std::size_t v399 = 0; v399 < 4; ++v399)
            {
                static_assert(Size == 4);
                const Vector v400 = Vector::Splat(v381[std::get<0>(v383[v399])]);
                static_assert(Size == 4);
                const Vector v401 = Vector::Splat(v381[std::get<1>(v383[v399])]);
                v397[v399] = v400[v399];
                v398[v399] = v401[v399];
            }

            static_assert(Size == 4);
            Vector v402{};
            for (std::size_t v403 = 0; v403 < 4; ++v403)
            {
                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                v402[v403] = std::get<2>(v383[v403]);
            }

            const Vector v404 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v402);
            const Vector v405 = (v397 * v404);
            const Vector v406 = (v398 * v402);
            const Vector v407 = (v405 + v406);
            v408 = v407;
        }
        else
        {
            v408 = v381;
        }

        const Vector v409 = (v408 - state.m_processor.m_core.m_audio.m_damping.m_state.m_highPass.m_lowPass.m_s);
        const Vector v410 = Vector::FusedMultiplyAdd(v409, state.m_processor.m_core.m_audio.m_damping.m_state.m_highPass.m_lowPass.m_G, state.m_processor.m_core.m_audio.m_damping.m_state.m_highPass.m_lowPass.m_s);
        const Vector v411 = Vector::FusedMultiplyAdd(v409, state.m_processor.m_core.m_audio.m_damping.m_state.m_highPass.m_lowPass.m_G, v410);
        const Vector v412 = (v408 - v410);
        const Vector v413 = (v412 - state.m_processor.m_core.m_audio.m_damping.m_state.m_lowPass.m_s);
        const Vector v414 = Vector::FusedMultiplyAdd(v413, state.m_processor.m_core.m_audio.m_damping.m_state.m_lowPass.m_G, state.m_processor.m_core.m_audio.m_damping.m_state.m_lowPass.m_s);
        const Vector v415 = Vector::FusedMultiplyAdd(v413, state.m_processor.m_core.m_audio.m_damping.m_state.m_lowPass.m_G, v414);
        state.m_processor.m_core.m_audio.m_damping.m_state.m_highPass.m_lowPass.m_s = v411;
        state.m_processor.m_core.m_audio.m_damping.m_state.m_lowPass.m_s = v415;
        const std::array<size_t, 4> v416 = state.m_processor.m_core.m_heads.m_loopSelector;
        static_assert(Size == 4);
        Vector v417{};
        for (std::size_t v418 = 0; v418 < 4; ++v418)
        {
            const bool v419 = (input.m_live.m_signal.m_time.m_crossed[v416[v418]] == true);
            Number v420;
            if (v419)
            {
                v420 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            }
            else
            {
                v420 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            }

            v417[v418] = v420;
        }

        const bool v421 = (v380 == true);
        if (v421)
        {
            const std::array<double, 4> v422 = state.m_processor.m_core.m_headOutput.m_readPhase;
            const double v425 = state.m_processor.m_core.m_audio.m_writer.m_tape.m_firstSampleTime;
            const double v426 = state.m_processor.m_core.m_audio.m_writer.m_tape.m_latestSampleTime;
            const double v427 = (v426 - 0x1fffffe0000000p-29);
            const bool v428 = (v425 < v427);
            double v429;
            if (v428)
            {
                v429 = v427;
            }
            else
            {
                v429 = v425;
            }

            const auto& v430 = input.m_live.m_signal.m_inverse.m_value;
            double v431;
            for (;;)
            {
                const double v432 = (v422[0] * 0x10000000000000p-34);
                [[maybe_unused]] const auto v433 = QuadDelayInverseRead::Process(v430, v432, input.m_live.m_signal.m_cutoff, input.m_live.m_signal.m_missing);
                if (v433.m_present)
                {
                    v431 = v433.m_value;
                    break;
                }
            }
            const auto& v434 = input.m_live.m_signal.m_inverse.m_value;
            double v435;
            for (;;)
            {
                const double v436 = (v422[1] * 0x10000000000000p-34);
                [[maybe_unused]] const auto v437 = QuadDelayInverseRead::Process(v434, v436, input.m_live.m_signal.m_cutoff, input.m_live.m_signal.m_missing);
                if (v437.m_present)
                {
                    v435 = v437.m_value;
                    break;
                }
            }
            const auto& v438 = input.m_live.m_signal.m_inverse.m_value;
            double v439;
            for (;;)
            {
                const double v440 = (v422[2] * 0x10000000000000p-34);
                [[maybe_unused]] const auto v441 = QuadDelayInverseRead::Process(v438, v440, input.m_live.m_signal.m_cutoff, input.m_live.m_signal.m_missing);
                if (v441.m_present)
                {
                    v439 = v441.m_value;
                    break;
                }
            }
            const auto& v442 = input.m_live.m_signal.m_inverse.m_value;
            double v443;
            for (;;)
            {
                const double v444 = (v422[3] * 0x10000000000000p-34);
                [[maybe_unused]] const auto v445 = QuadDelayInverseRead::Process(v442, v444, input.m_live.m_signal.m_cutoff, input.m_live.m_signal.m_missing);
                if (v445.m_present)
                {
                    v443 = v445.m_value;
                    break;
                }
            }
            std::array<double, 4> v446;
            for (std::size_t v447 = 0; v447 < 4; ++v447)
            {
                v446[v447] = 0.0;
            }

            const double v448 = (v431 / 0x10000000000000p-50);
            std::array<double, 4> v449 = v446;
            v449[0] = v448;
            const double v450 = (v435 / 0x10000000000000p-50);
            std::array<double, 4> v451 = v449;
            v451[1] = v450;
            const double v452 = (v439 / 0x10000000000000p-50);
            std::array<double, 4> v453 = v451;
            v453[2] = v452;
            const double v454 = (v443 / 0x10000000000000p-50);
            std::array<std::tuple<double, bool>, 4> v455;
            for (std::size_t v456 = 0; v456 < 4; ++v456)
            {
                std::array<double, 4> v457 = v453;
                v457[3] = v454;
                const double v458 = (v457[v456] + 0.0);
                const bool v459 = std::isfinite(v458);
                const bool v460 = (v459 == true);
                double v474;
                bool v475;
                if (v460)
                {
                    const bool v461 = (v426 < v458);
                    double v462;
                    if (v461)
                    {
                        v462 = v426;
                    }
                    else
                    {
                        v462 = v458;
                    }

                    const double v463 = (v462 - 0x10000000000000p-40);
                    const bool v464 = std::isfinite(v463);
                    const bool v465 = !v464;
                    bool v470;
                    if (v465)
                    {
                        v470 = true;
                    }
                    else
                    {
                        const double v466 = (v429 + 0x10000000000000p-42);
                        const double v467 = (v466 + 1.0);
                        const bool v468 = (v463 < v467);
                        bool v469;
                        if (v468)
                        {
                            v469 = true;
                        }
                        else
                        {
                            v469 = false;
                        }

                        v470 = v469;
                    }

                    const bool v471 = (v470 == true);
                    double v472;
                    bool v473;
                    if (v471)
                    {
                        v472 = 0.0;
                        v473 = false;
                    }
                    else
                    {
                        v472 = v463;
                        v473 = true;
                    }

                    v474 = v472;
                    v475 = v473;
                }
                else
                {
                    v474 = 0.0;
                    v475 = false;
                }

                std::get<0>(v455[v456]) = v474;
                std::get<1>(v455[v456]) = v475;
            }

            std::array<bool, 4> v476;
            for (std::size_t v477 = 0; v477 < 4; ++v477)
            {
                v476[v477] = std::get<1>(v455[v477]);
            }

            [[maybe_unused]] bool loop_v478;
            loop_v478 = false;
            for (std::size_t v479 = 0; v479 < 4; ++v479)
            {
                bool v480;
                if (loop_v478)
                {
                    v480 = true;
                }
                else
                {
                    v480 = v476[v479];
                }

                loop_v478 = v480;
            }

            const bool v481 = (loop_v478 == true);
            if (v481)
            {
                const bool v482 = (4 == 4);
                if (v482)
                {
                    std::array<std::tuple<size_t, float, bool>, 4> v483;
                    for (std::size_t v484 = 0; v484 < 4; ++v484)
                    {
                        const bool v485 = (std::get<1>(v455[v484]) == true);
                        size_t v492;
                        float v493;
                        bool v494;
                        if (v485)
                        {
                            const double v486 = std::floor(std::get<0>(v455[v484]));
                            const std::int64_t v487 = static_cast<std::int64_t>(v486);
                            const std::int64_t v488 = CodegenInteger::FloorMod(v487, static_cast<std::int64_t>(16777216LL));
                            const size_t v489 = static_cast<size_t>(v488);
                            const double v490 = (std::get<0>(v455[v484]) - v486);
                            const float v491 = static_cast<float>(v490);
                            v492 = v489;
                            v493 = v491;
                            v494 = true;
                        }
                        else
                        {
                            v492 = 0;
                            v493 = 0.0f;
                            v494 = false;
                        }

                        std::get<0>(v483[v484]) = v492;
                        std::get<1>(v483[v484]) = v493;
                        std::get<2>(v483[v484]) = v494;
                    }

                    static_assert(Size == 4);
                    Vector v495{};
                    for (std::size_t v496 = 0; v496 < 4; ++v496)
                    {
                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v495[v496] = std::get<1>(v483[v496]);
                    }

                    struct loop_v497_Type
                    {
                    };

                    [[maybe_unused]] loop_v497_Type loop_v497;
                    for (std::size_t v498 = 0; v498 < 4096; ++v498)
                    {
                        const float v499 = (1.0f - input.m_live.m_signal.m_hannCosine.m_value[v498]);
                        const float v500 = (0x800000p-24f * v499);
                        static_assert(Size == 4);
                        Vector v501{};
                        for (std::size_t v502 = 0; v502 < 4; ++v502)
                        {
                            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                            v501[v502] = v500;
                        }

                        static_assert(Size == 4);
                        Vector v504{};
                        Vector v505{};
                        Vector v506{};
                        Vector v507{};
                        for (std::size_t v508 = 0; v508 < 4; ++v508)
                        {
                            const bool v509 = (std::get<2>(v483[v508]) == true);
                            Vector v529;
                            Vector v530;
                            Vector v531;
                            Vector v532;
                            if (v509)
                            {
                                const size_t v510 = (static_cast<size_t>(std::get<0>(v483[v508])) + static_cast<size_t>(16776192));
                                const size_t v511 = (static_cast<size_t>(v510) % static_cast<size_t>(16777216));
                                const size_t v512 = (static_cast<size_t>(v511) + static_cast<size_t>(v498));
                                const size_t v513 = (static_cast<size_t>(v512) % static_cast<size_t>(16777216));
                                const Vector v514 = state.m_processor.m_core.m_audio.m_writer.m_tape.m_delayLine[v513];
                                const bool v515 = (std::get<1>(v483[v508]) == 0.0f);
                                const bool v516 = (v515 == true);
                                Vector v526;
                                Vector v527;
                                Vector v528;
                                if (v516)
                                {
                                    v526 = v514;
                                    v527 = v514;
                                    v528 = v514;
                                }
                                else
                                {
                                    const size_t v517 = (static_cast<size_t>(v513) + static_cast<size_t>(16777215));
                                    const size_t v518 = (static_cast<size_t>(v517) % static_cast<size_t>(16777216));
                                    const Vector v519 = state.m_processor.m_core.m_audio.m_writer.m_tape.m_delayLine[v518];
                                    const size_t v520 = (static_cast<size_t>(v513) + static_cast<size_t>(1));
                                    const size_t v521 = (static_cast<size_t>(v520) % static_cast<size_t>(16777216));
                                    const Vector v522 = state.m_processor.m_core.m_audio.m_writer.m_tape.m_delayLine[v521];
                                    const size_t v523 = (static_cast<size_t>(v513) + static_cast<size_t>(2));
                                    const size_t v524 = (static_cast<size_t>(v523) % static_cast<size_t>(16777216));
                                    const Vector v525 = state.m_processor.m_core.m_audio.m_writer.m_tape.m_delayLine[v524];
                                    v526 = v519;
                                    v527 = v522;
                                    v528 = v525;
                                }

                                v529 = v526;
                                v530 = v514;
                                v531 = v527;
                                v532 = v528;
                            }
                            else
                            {
                                v529 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                                v530 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                                v531 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                                v532 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                            }

                            v504[v508] = v529[v508];
                            v505[v508] = v530[v508];
                            v506[v508] = v531[v508];
                            v507[v508] = v532[v508];
                        }

                        const Vector v533 = (v506 - v504);
                        const Vector v534 = (v504 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                        const Vector v535 = (v505 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)));
                        const Vector v536 = (v534 - v535);
                        const Vector v537 = (v506 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                        const Vector v538 = (v536 + v537);
                        const Vector v539 = (v538 - v507);
                        const Vector v540 = (-v504);
                        const Vector v541 = (v505 - v506);
                        const Vector v542 = (v541 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
                        const Vector v543 = (v540 + v542);
                        const Vector v544 = (v543 + v507);
                        const Vector v545 = (v544 * v495);
                        const Vector v546 = (v539 + v545);
                        const Vector v547 = (v546 * v495);
                        const Vector v548 = (v533 + v547);
                        const Vector v549 = (v548 * v495);
                        const Vector v550 = (v549 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                        const Vector v551 = (v505 + v550);
                        const Vector v552 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v495, v551, v505);
                        const Vector v553 = (v501 * v552);
                        static_assert(Size == 4);
                        Vector v555{};
                        Vector v556{};
                        Vector v557{};
                        Vector v558{};
                        for (std::size_t v559 = 0; v559 < 4; ++v559)
                        {
                            const bool v560 = (std::get<2>(v483[v559]) == true);
                            Vector v578;
                            Vector v579;
                            Vector v580;
                            Vector v581;
                            if (v560)
                            {
                                const size_t v561 = (static_cast<size_t>(std::get<0>(v483[v559])) + static_cast<size_t>(v498));
                                const size_t v562 = (static_cast<size_t>(v561) % static_cast<size_t>(16777216));
                                const Vector v563 = state.m_processor.m_core.m_audio.m_writer.m_tape.m_delayLine[v562];
                                const bool v564 = (std::get<1>(v483[v559]) == 0.0f);
                                const bool v565 = (v564 == true);
                                Vector v575;
                                Vector v576;
                                Vector v577;
                                if (v565)
                                {
                                    v575 = v563;
                                    v576 = v563;
                                    v577 = v563;
                                }
                                else
                                {
                                    const size_t v566 = (static_cast<size_t>(v562) + static_cast<size_t>(16777215));
                                    const size_t v567 = (static_cast<size_t>(v566) % static_cast<size_t>(16777216));
                                    const Vector v568 = state.m_processor.m_core.m_audio.m_writer.m_tape.m_delayLine[v567];
                                    const size_t v569 = (static_cast<size_t>(v562) + static_cast<size_t>(1));
                                    const size_t v570 = (static_cast<size_t>(v569) % static_cast<size_t>(16777216));
                                    const Vector v571 = state.m_processor.m_core.m_audio.m_writer.m_tape.m_delayLine[v570];
                                    const size_t v572 = (static_cast<size_t>(v562) + static_cast<size_t>(2));
                                    const size_t v573 = (static_cast<size_t>(v572) % static_cast<size_t>(16777216));
                                    const Vector v574 = state.m_processor.m_core.m_audio.m_writer.m_tape.m_delayLine[v573];
                                    v575 = v568;
                                    v576 = v571;
                                    v577 = v574;
                                }

                                v578 = v575;
                                v579 = v563;
                                v580 = v576;
                                v581 = v577;
                            }
                            else
                            {
                                v578 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                                v579 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                                v580 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                                v581 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                            }

                            v555[v559] = v578[v559];
                            v556[v559] = v579[v559];
                            v557[v559] = v580[v559];
                            v558[v559] = v581[v559];
                        }

                        const Vector v582 = (v557 - v555);
                        const Vector v583 = (v555 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                        const Vector v584 = (v556 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)));
                        const Vector v585 = (v583 - v584);
                        const Vector v586 = (v557 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                        const Vector v587 = (v585 + v586);
                        const Vector v588 = (v587 - v558);
                        const Vector v589 = (-v555);
                        const Vector v590 = (v556 - v557);
                        const Vector v591 = (v590 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
                        const Vector v592 = (v589 + v591);
                        const Vector v593 = (v592 + v558);
                        const Vector v594 = (v593 * v495);
                        const Vector v595 = (v588 + v594);
                        const Vector v596 = (v595 * v495);
                        const Vector v597 = (v582 + v596);
                        const Vector v598 = (v597 * v495);
                        const Vector v599 = (v598 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                        const Vector v600 = (v556 + v599);
                        const Vector v601 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v495, v600, v556);
                        const Vector v602 = (v501 * v601);
                        std::array<float, 4> v603;
                        for (std::size_t v604 = 0; v604 < 4; ++v604)
                        {
                            static_assert(Size == 4);
                            const float v605 = static_cast<float>(v553[v604]);
                            v603[v604] = v605;
                        }

                        state.m_processor.m_core.m_resynth.m_transform.m_previous.m_table[v498] = std::remove_extent_t<decltype(state.m_processor.m_core.m_resynth.m_transform.m_previous.m_table)>(v603.data());
                        std::array<float, 4> v606;
                        for (std::size_t v607 = 0; v607 < 4; ++v607)
                        {
                            static_assert(Size == 4);
                            const float v608 = static_cast<float>(v602[v607]);
                            v606[v607] = v608;
                        }

                        state.m_processor.m_core.m_resynth.m_transform.m_current.m_table[v498] = std::remove_extent_t<decltype(state.m_processor.m_core.m_resynth.m_transform.m_current.m_table)>(v606.data());
                    }

                }
                else
                {
                }

                std::array<float, 4> v614;
                for (std::size_t v615 = 0; v615 < 4; ++v615)
                {
                    static_assert(Size == 4);
                    const float v616 = static_cast<float>(state.m_processor.m_core.m_grain.m_shiftFade[v615]);
                    v614[v615] = v616;
                }

                std::array<float, 4> v617;
                for (std::size_t v618 = 0; v618 < 4; ++v618)
                {
                    static_assert(Size == 4);
                    const float v619 = static_cast<float>(state.m_processor.m_core.m_grain.m_unisonGain[v618]);
                    v617[v618] = v619;
                }

                std::array<float, 4> v620;
                for (std::size_t v621 = 0; v621 < 4; ++v621)
                {
                    static_assert(Size == 4);
                    const float v622 = static_cast<float>(state.m_processor.m_core.m_grain.m_unisonDetune[v621]);
                    v620[v621] = v622;
                }

                std::array<float, 4> v623;
                for (std::size_t v624 = 0; v624 < 4; ++v624)
                {
                    static_assert(Size == 4);
                    const float v625 = static_cast<float>(state.m_processor.m_core.m_grain.m_slew[v624]);
                    v623[v624] = v625;
                }

                std::array<std::tuple<std::tuple<std::int64_t, std::int64_t>, float, float, float, float>, 4> v626;
                for (std::size_t v627 = 0; v627 < 4; ++v627)
                {
                    const size_t v628 = std::get<0>(state.m_processor.m_core.m_grain.m_shift[v627]);
                    const size_t v629 = std::get<1>(state.m_processor.m_core.m_grain.m_shift[v627]);
                    const std::int64_t v630 = static_cast<std::int64_t>(v628);
                    const std::int64_t v631 = static_cast<std::int64_t>(v629);
                    std::get<0>(std::get<0>(v626[v627])) = v630;
                    std::get<1>(std::get<0>(v626[v627])) = v631;
                    std::get<1>(v626[v627]) = v614[v627];
                    std::get<2>(v626[v627]) = v617[v627];
                    std::get<3>(v626[v627]) = v620[v627];
                    std::get<4>(v626[v627]) = v623[v627];
                }

                QuadDelayFrame4::Input v632;
                v632.m_controls = v626;
                v632.m_present = v476;
                [[maybe_unused]] const auto v633 = QuadDelayFrame4::Process(state.m_processor.m_core.m_resynth, v632);
                const bool v634 = (v633 == true);
                if (v634)
                {
                    struct loop_v635_Type
                    {
                    };

                    [[maybe_unused]] loop_v635_Type loop_v635;
                    for (std::size_t v636 = 0; v636 < 16384; ++v636)
                    {
                        const float v637 = (1.0f - input.m_live.m_signal.m_synthesisCosine.m_value[v636]);
                        const float v638 = (0x800000p-24f * v637);
                        struct loop_v639_Type
                        {
                        };

                        [[maybe_unused]] loop_v639_Type loop_v639;
                        for (std::size_t v640 = 0; v640 < 4; ++v640)
                        {
                            [[maybe_unused]] const auto v641 = state.m_processor.m_core.m_resynth.m_transform.m_output.m_table[v636][v640];
                            const float v642 = (v641 * v638);
                            state.m_processor.m_core.m_resynth.m_transform.m_output.m_table[v636][v640] = v642;
                        }

                    }

                    const size_t v643 = state.m_processor.m_core.m_audio.m_playback.m_ola.m_index;
                    const size_t v644 = (static_cast<size_t>(24576) - static_cast<size_t>(v643));
                    const bool v645 = (v644 < 16384);
                    size_t v646;
                    if (v645)
                    {
                        v646 = v644;
                    }
                    else
                    {
                        v646 = 16384;
                    }

                    struct loop_v647_Type
                    {
                    };

                    [[maybe_unused]] loop_v647_Type loop_v647;
                    for (std::size_t v648 = 0; v648 < v646; ++v648)
                    {
                        const size_t v649 = (static_cast<size_t>(v643) + static_cast<size_t>(v648));
                        static_assert(Size == 4);
                        static_assert(std::is_same_v<Number, float>);
                        [[maybe_unused]] const auto v650 = state.m_processor.m_core.m_resynth.m_transform.m_output.m_table[v648];
                        const Vector v651 = (state.m_processor.m_core.m_audio.m_playback.m_ola.m_buffer[v649] + v650);
                        state.m_processor.m_core.m_audio.m_playback.m_ola.m_buffer[v649] = v651;
                    }

                    const size_t v652 = (static_cast<size_t>(16384) - static_cast<size_t>(v646));
                    struct loop_v653_Type
                    {
                    };

                    [[maybe_unused]] loop_v653_Type loop_v653;
                    for (std::size_t v654 = 0; v654 < v652; ++v654)
                    {
                        const size_t v655 = (static_cast<size_t>(v646) + static_cast<size_t>(v654));
                        static_assert(Size == 4);
                        static_assert(std::is_same_v<Number, float>);
                        [[maybe_unused]] const auto v656 = state.m_processor.m_core.m_resynth.m_transform.m_output.m_table[v655];
                        const Vector v657 = (state.m_processor.m_core.m_audio.m_playback.m_ola.m_buffer[v654] + v656);
                        state.m_processor.m_core.m_audio.m_playback.m_ola.m_buffer[v654] = v657;
                    }

                }
                else
                {
                }

            }
            else
            {
                std::array<float, 4> v663;
                for (std::size_t v664 = 0; v664 < 4; ++v664)
                {
                    static_assert(Size == 4);
                    const float v665 = static_cast<float>(state.m_processor.m_core.m_grain.m_shiftFade[v664]);
                    v663[v664] = v665;
                }

                std::array<float, 4> v666;
                for (std::size_t v667 = 0; v667 < 4; ++v667)
                {
                    static_assert(Size == 4);
                    const float v668 = static_cast<float>(state.m_processor.m_core.m_grain.m_unisonGain[v667]);
                    v666[v667] = v668;
                }

                std::array<float, 4> v669;
                for (std::size_t v670 = 0; v670 < 4; ++v670)
                {
                    static_assert(Size == 4);
                    const float v671 = static_cast<float>(state.m_processor.m_core.m_grain.m_unisonDetune[v670]);
                    v669[v670] = v671;
                }

                std::array<float, 4> v672;
                for (std::size_t v673 = 0; v673 < 4; ++v673)
                {
                    static_assert(Size == 4);
                    const float v674 = static_cast<float>(state.m_processor.m_core.m_grain.m_slew[v673]);
                    v672[v673] = v674;
                }

                std::array<std::tuple<std::tuple<std::int64_t, std::int64_t>, float, float, float, float>, 4> v675;
                for (std::size_t v676 = 0; v676 < 4; ++v676)
                {
                    const size_t v677 = std::get<0>(state.m_processor.m_core.m_grain.m_shift[v676]);
                    const size_t v678 = std::get<1>(state.m_processor.m_core.m_grain.m_shift[v676]);
                    const std::int64_t v679 = static_cast<std::int64_t>(v677);
                    const std::int64_t v680 = static_cast<std::int64_t>(v678);
                    std::get<0>(std::get<0>(v675[v676])) = v679;
                    std::get<1>(std::get<0>(v675[v676])) = v680;
                    std::get<1>(v675[v676]) = v663[v676];
                    std::get<2>(v675[v676]) = v666[v676];
                    std::get<3>(v675[v676]) = v669[v676];
                    std::get<4>(v675[v676]) = v672[v676];
                }

                QuadDelayFrame4::Input v681;
                v681.m_controls = v675;
                v681.m_present = v476;
                [[maybe_unused]] const auto v682 = QuadDelayFrame4::Process(state.m_processor.m_core.m_resynth, v681);
                const bool v683 = (v682 == true);
                if (v683)
                {
                    struct loop_v684_Type
                    {
                    };

                    [[maybe_unused]] loop_v684_Type loop_v684;
                    for (std::size_t v685 = 0; v685 < 16384; ++v685)
                    {
                        const float v686 = (1.0f - input.m_live.m_signal.m_synthesisCosine.m_value[v685]);
                        const float v687 = (0x800000p-24f * v686);
                        struct loop_v688_Type
                        {
                        };

                        [[maybe_unused]] loop_v688_Type loop_v688;
                        for (std::size_t v689 = 0; v689 < 4; ++v689)
                        {
                            [[maybe_unused]] const auto v690 = state.m_processor.m_core.m_resynth.m_transform.m_output.m_table[v685][v689];
                            const float v691 = (v690 * v687);
                            state.m_processor.m_core.m_resynth.m_transform.m_output.m_table[v685][v689] = v691;
                        }

                    }

                    const size_t v692 = state.m_processor.m_core.m_audio.m_playback.m_ola.m_index;
                    const size_t v693 = (static_cast<size_t>(24576) - static_cast<size_t>(v692));
                    const bool v694 = (v693 < 16384);
                    size_t v695;
                    if (v694)
                    {
                        v695 = v693;
                    }
                    else
                    {
                        v695 = 16384;
                    }

                    struct loop_v696_Type
                    {
                    };

                    [[maybe_unused]] loop_v696_Type loop_v696;
                    for (std::size_t v697 = 0; v697 < v695; ++v697)
                    {
                        const size_t v698 = (static_cast<size_t>(v692) + static_cast<size_t>(v697));
                        static_assert(Size == 4);
                        static_assert(std::is_same_v<Number, float>);
                        [[maybe_unused]] const auto v699 = state.m_processor.m_core.m_resynth.m_transform.m_output.m_table[v697];
                        const Vector v700 = (state.m_processor.m_core.m_audio.m_playback.m_ola.m_buffer[v698] + v699);
                        state.m_processor.m_core.m_audio.m_playback.m_ola.m_buffer[v698] = v700;
                    }

                    const size_t v701 = (static_cast<size_t>(16384) - static_cast<size_t>(v695));
                    struct loop_v702_Type
                    {
                    };

                    [[maybe_unused]] loop_v702_Type loop_v702;
                    for (std::size_t v703 = 0; v703 < v701; ++v703)
                    {
                        const size_t v704 = (static_cast<size_t>(v695) + static_cast<size_t>(v703));
                        static_assert(Size == 4);
                        static_assert(std::is_same_v<Number, float>);
                        [[maybe_unused]] const auto v705 = state.m_processor.m_core.m_resynth.m_transform.m_output.m_table[v704];
                        const Vector v706 = (state.m_processor.m_core.m_audio.m_playback.m_ola.m_buffer[v703] + v705);
                        state.m_processor.m_core.m_audio.m_playback.m_ola.m_buffer[v703] = v706;
                    }

                }
                else
                {
                }

            }

        }
        else
        {
        }

        Output output;
        output.m_sample = v414;
        output.m_writeHead = input.m_live.m_signal.m_time.m_phase;
        output.m_loopTicks = v417;
        return output;
    }

};
