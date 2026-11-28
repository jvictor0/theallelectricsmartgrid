#pragma once

// Generated from Nonagon.Runtime.voiceAt. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "SelectNonagonPitch.hpp"
struct NonagonVoicePoint
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        struct
        {
            struct
            {
                std::array<size_t, 6> m_period;
                struct m_rhythm_Element
                {
                    struct
                    {
                        size_t m_size;
                        unsigned short m_gate;
                    } m_gates;

                    struct
                    {
                        bool m_present;
                        size_t m_value;
                    } m_reset{};

                };

                std::array<m_rhythm_Element, 6> m_rhythm;
            } m_time;

            struct
            {
                struct m_settings_Element
                {
                    double m_offset;
                    double m_interval;
                    double m_pageInterval;
                    double m_min;
                    double m_max;
                    bool m_invert;
                    bool m_retro;
                    bool m_cycle;
                    struct
                    {
                        size_t m_size;
                        unsigned char m_gate;
                    } m_rhythm;

                };

                std::array<m_settings_Element, 9> m_settings;
                struct m_clock_Element
                {
                    bool m_present;
                    size_t m_value;
                };

                std::array<m_clock_Element, 3> m_clock{};
                struct m_reset_Element
                {
                    bool m_present;
                    size_t m_value;
                };

                std::array<m_reset_Element, 3> m_reset{};
            } m_arp;

            struct
            {
                std::array<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, size_t, double>>, 64> m_entries;
                struct m_chooser_Element
                {
                    unsigned char m_lens;
                    unsigned m_baseStrategy;
                    unsigned m_strategy;
                };

                std::array<m_chooser_Element, 9> m_chooser;
                std::array<size_t, 64> m_pitchOrder;
            } m_harmonic;

        } m_config;

        size_t m_voice;
        std::int64_t m_tick;
    };

    struct Output
    {
        struct
        {
            std::int64_t m_tick;
            unsigned char m_timeSlice;
            struct
            {
                size_t m_reset;
                std::int64_t m_position;
            } m_clock;

        } m_time;

        double m_choice;
        struct
        {
            struct
            {
                std::array<std::uint8_t, 3> m_high;
                std::array<std::uint8_t, 3> m_total;
            } m_selectedSection;

            struct
            {
                struct
                {
                    size_t m_numerator;
                    size_t m_denominator;
                } m_fraction;

                std::int64_t m_octave;
                double m_fractionOctaves;
            } m_value;

        } m_pitch;

        struct
        {
            std::int64_t m_fst;
            std::int64_t m_snd;
        } m_motive;

    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        const size_t v0 = CodegenInteger::NatDiv(input.m_voice, 3);
        const bool v1 = !input.m_config.m_arp.m_clock[v0].m_present;
        const bool v2 = (v1 == true);
        double v474;
        if (v2)
        {
            const bool v3 = (input.m_config.m_arp.m_settings[input.m_voice].m_cycle == true);
            double v85;
            if (v3)
            {
                [[maybe_unused]] size_t loop_v4;
                loop_v4 = 0;
                for (std::size_t v5 = 0; v5 < 8; ++v5)
                {
                    const bool v6 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v5) & 1u) != 0) == true);
                    size_t v8;
                    if (v6)
                    {
                        const size_t v7 = CodegenInteger::Add<size_t>(loop_v4, 1);
                        v8 = v7;
                    }
                    else
                    {
                        v8 = loop_v4;
                    }

                    loop_v4 = v8;
                }

                const bool v9 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v14;
                if (v9)
                {
                    const std::int64_t v10 = CodegenInteger::FromIndex(loop_v4);
                    const std::int64_t v11 = CodegenInteger::FromIndex(0);
                    const std::int64_t v12 = CodegenInteger::Subtract(v10, v11);
                    v14 = v12;
                }
                else
                {
                    const std::int64_t v13 = CodegenInteger::FromIndex(0);
                    v14 = v13;
                }

                const double v15 = static_cast<double>(v14);
                const double v16 = (v15 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v17 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v16);
                const std::int64_t v18 = CodegenInteger::FromIndex(0);
                const double v19 = static_cast<double>(v18);
                const double v20 = (v19 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v21 = (v17 + v20);
                [[maybe_unused]] size_t loop_v22;
                loop_v22 = 0;
                for (std::size_t v23 = 0; v23 < 8; ++v23)
                {
                    const bool v24 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v23) & 1u) != 0) == true);
                    size_t v26;
                    if (v24)
                    {
                        const size_t v25 = CodegenInteger::Add<size_t>(loop_v22, 1);
                        v26 = v25;
                    }
                    else
                    {
                        v26 = loop_v22;
                    }

                    loop_v22 = v26;
                }

                const bool v27 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v32;
                if (v27)
                {
                    const std::int64_t v28 = CodegenInteger::FromIndex(loop_v22);
                    const std::int64_t v29 = CodegenInteger::FromIndex(0);
                    const std::int64_t v30 = CodegenInteger::Subtract(v28, v29);
                    v32 = v30;
                }
                else
                {
                    const std::int64_t v31 = CodegenInteger::FromIndex(0);
                    v32 = v31;
                }

                const double v33 = static_cast<double>(v32);
                const double v34 = (v33 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v35 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v34);
                const std::int64_t v36 = CodegenInteger::FromIndex(0);
                const double v37 = static_cast<double>(v36);
                const double v38 = (v37 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v39 = (v35 + v38);
                const double v40 = (v39 / 0x10000000000000p-51);
                const double v41 = std::floor(v40);
                const double v42 = (0x10000000000000p-51 * v41);
                const double v43 = (v21 - v42);
                const bool v44 = (1.0 < v43);
                double v46;
                if (v44)
                {
                    const double v45 = (0x10000000000000p-51 - v43);
                    v46 = v45;
                }
                else
                {
                    v46 = v43;
                }

                v85 = v46;
            }
            else
            {
                [[maybe_unused]] size_t loop_v47;
                loop_v47 = 0;
                for (std::size_t v48 = 0; v48 < 8; ++v48)
                {
                    const bool v49 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v48) & 1u) != 0) == true);
                    size_t v51;
                    if (v49)
                    {
                        const size_t v50 = CodegenInteger::Add<size_t>(loop_v47, 1);
                        v51 = v50;
                    }
                    else
                    {
                        v51 = loop_v47;
                    }

                    loop_v47 = v51;
                }

                const bool v52 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v57;
                if (v52)
                {
                    const std::int64_t v53 = CodegenInteger::FromIndex(loop_v47);
                    const std::int64_t v54 = CodegenInteger::FromIndex(0);
                    const std::int64_t v55 = CodegenInteger::Subtract(v53, v54);
                    v57 = v55;
                }
                else
                {
                    const std::int64_t v56 = CodegenInteger::FromIndex(0);
                    v57 = v56;
                }

                const double v58 = static_cast<double>(v57);
                const double v59 = (v58 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v60 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v59);
                const std::int64_t v61 = CodegenInteger::FromIndex(0);
                const double v62 = static_cast<double>(v61);
                const double v63 = (v62 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v64 = (v60 + v63);
                [[maybe_unused]] size_t loop_v65;
                loop_v65 = 0;
                for (std::size_t v66 = 0; v66 < 8; ++v66)
                {
                    const bool v67 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v66) & 1u) != 0) == true);
                    size_t v69;
                    if (v67)
                    {
                        const size_t v68 = CodegenInteger::Add<size_t>(loop_v65, 1);
                        v69 = v68;
                    }
                    else
                    {
                        v69 = loop_v65;
                    }

                    loop_v65 = v69;
                }

                const bool v70 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v75;
                if (v70)
                {
                    const std::int64_t v71 = CodegenInteger::FromIndex(loop_v65);
                    const std::int64_t v72 = CodegenInteger::FromIndex(0);
                    const std::int64_t v73 = CodegenInteger::Subtract(v71, v72);
                    v75 = v73;
                }
                else
                {
                    const std::int64_t v74 = CodegenInteger::FromIndex(0);
                    v75 = v74;
                }

                const double v76 = static_cast<double>(v75);
                const double v77 = (v76 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v78 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v77);
                const std::int64_t v79 = CodegenInteger::FromIndex(0);
                const double v80 = static_cast<double>(v79);
                const double v81 = (v80 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v82 = (v78 + v81);
                const double v83 = std::floor(v82);
                const double v84 = (v64 - v83);
                v85 = v84;
            }

            const bool v86 = (input.m_config.m_arp.m_settings[input.m_voice].m_invert == true);
            double v88;
            if (v86)
            {
                const double v87 = (1.0 - v85);
                v88 = v87;
            }
            else
            {
                v88 = v85;
            }

            const double v89 = (input.m_config.m_arp.m_settings[input.m_voice].m_max - input.m_config.m_arp.m_settings[input.m_voice].m_min);
            const double v90 = (v88 * v89);
            const double v91 = (input.m_config.m_arp.m_settings[input.m_voice].m_min + v90);
            v474 = v91;
        }
        else
        {
            const size_t v92 = CodegenInteger::NatDiv(input.m_voice, 3);
            std::int64_t v112;
            if (input.m_config.m_arp.m_clock[v92].m_present)
            {
                const std::int64_t v93 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v92].m_value]);
                const std::int64_t v94 = CodegenInteger::FloorDiv(input.m_tick, v93);
                const size_t v95 = CodegenInteger::NatDiv(input.m_voice, 3);
                bool v96;
                size_t v97;
                if (input.m_config.m_arp.m_reset[v95].m_present)
                {
                    v96 = true;
                    v97 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v95].m_value];
                }
                else
                {
                    v96 = false;
                    v97 = size_t{};
                }

                size_t v104;
                if (v96)
                {
                    const size_t v98 = CodegenInteger::NatMod(v97, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v92].m_value]);
                    const bool v99 = (v98 == 0);
                    bool v100;
                    if (v99)
                    {
                        v100 = true;
                    }
                    else
                    {
                        v100 = false;
                    }

                    const bool v101 = (v100 == true);
                    size_t v103;
                    if (v101)
                    {
                        const size_t v102 = CodegenInteger::NatDiv(v97, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v92].m_value]);
                        v103 = v102;
                    }
                    else
                    {
                        v103 = 0;
                    }

                    v104 = v103;
                }
                else
                {
                    v104 = 0;
                }

                const bool v105 = (0 < v104);
                std::int64_t v109;
                if (v105)
                {
                    const std::int64_t v106 = static_cast<std::int64_t>(v104);
                    const std::int64_t v107 = CodegenInteger::EuclideanMod(v94, v106);
                    v109 = v107;
                }
                else
                {
                    v109 = v94;
                }

                v112 = v109;
            }
            else
            {
                const std::int64_t v110 = CodegenInteger::FromIndex(0);
                v112 = v110;
            }

            const std::int64_t v113 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
            const std::int64_t v114 = CodegenInteger::EuclideanMod(v112, v113);
            const size_t v115 = static_cast<size_t>(v114);
            const size_t v116 = CodegenInteger::NatDiv(input.m_voice, 3);
            std::int64_t v136;
            if (input.m_config.m_arp.m_clock[v116].m_present)
            {
                const std::int64_t v117 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v116].m_value]);
                const std::int64_t v118 = CodegenInteger::FloorDiv(input.m_tick, v117);
                const size_t v119 = CodegenInteger::NatDiv(input.m_voice, 3);
                bool v120;
                size_t v121;
                if (input.m_config.m_arp.m_reset[v119].m_present)
                {
                    v120 = true;
                    v121 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v119].m_value];
                }
                else
                {
                    v120 = false;
                    v121 = size_t{};
                }

                size_t v128;
                if (v120)
                {
                    const size_t v122 = CodegenInteger::NatMod(v121, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v116].m_value]);
                    const bool v123 = (v122 == 0);
                    bool v124;
                    if (v123)
                    {
                        v124 = true;
                    }
                    else
                    {
                        v124 = false;
                    }

                    const bool v125 = (v124 == true);
                    size_t v127;
                    if (v125)
                    {
                        const size_t v126 = CodegenInteger::NatDiv(v121, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v116].m_value]);
                        v127 = v126;
                    }
                    else
                    {
                        v127 = 0;
                    }

                    v128 = v127;
                }
                else
                {
                    v128 = 0;
                }

                const bool v129 = (0 < v128);
                std::int64_t v133;
                if (v129)
                {
                    const std::int64_t v130 = static_cast<std::int64_t>(v128);
                    const std::int64_t v131 = CodegenInteger::EuclideanMod(v118, v130);
                    v133 = v131;
                }
                else
                {
                    v133 = v118;
                }

                v136 = v133;
            }
            else
            {
                const std::int64_t v134 = CodegenInteger::FromIndex(0);
                v136 = v134;
            }

            const std::int64_t v137 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
            const std::int64_t v138 = CodegenInteger::EuclideanDiv(v136, v137);
            [[maybe_unused]] size_t loop_v139;
            loop_v139 = 0;
            for (std::size_t v140 = 0; v140 < 8; ++v140)
            {
                const bool v141 = (v140 <= v115);
                bool v142;
                if (v141)
                {
                    v142 = true;
                }
                else
                {
                    v142 = false;
                }

                bool v143;
                if (v142)
                {
                    v143 = ((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v140) & 1u) != 0);
                }
                else
                {
                    v143 = false;
                }

                const bool v144 = (v143 == true);
                size_t v146;
                if (v144)
                {
                    const size_t v145 = CodegenInteger::Add<size_t>(loop_v139, 1);
                    v146 = v145;
                }
                else
                {
                    v146 = loop_v139;
                }

                loop_v139 = v146;
            }

            const std::int64_t v147 = CodegenInteger::FromIndex(loop_v139);
            const std::int64_t v148 = CodegenInteger::FromIndex(1);
            const std::int64_t v149 = CodegenInteger::Subtract(v147, v148);
            const bool v150 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v115) & 1u) != 0) == true);
            std::int64_t v395;
            std::int64_t v396;
            if (v150)
            {
                v395 = v138;
                v396 = v149;
            }
            else
            {
                const size_t v151 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size));
                const size_t v152 = CodegenInteger::NatDiv(input.m_voice, 3);
                size_t v171;
                if (input.m_config.m_arp.m_clock[v152].m_present)
                {
                    const size_t v155 = CodegenInteger::NatDiv(input.m_voice, 3);
                    bool v156;
                    size_t v157;
                    if (input.m_config.m_arp.m_reset[v155].m_present)
                    {
                        v156 = true;
                        v157 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v155].m_value];
                    }
                    else
                    {
                        v156 = false;
                        v157 = size_t{};
                    }

                    size_t v164;
                    if (v156)
                    {
                        const size_t v158 = CodegenInteger::NatMod(v157, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v152].m_value]);
                        const bool v159 = (v158 == 0);
                        bool v160;
                        if (v159)
                        {
                            v160 = true;
                        }
                        else
                        {
                            v160 = false;
                        }

                        const bool v161 = (v160 == true);
                        size_t v163;
                        if (v161)
                        {
                            const size_t v162 = CodegenInteger::NatDiv(v157, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v152].m_value]);
                            v163 = v162;
                        }
                        else
                        {
                            v163 = 0;
                        }

                        v164 = v163;
                    }
                    else
                    {
                        v164 = 0;
                    }

                    const bool v165 = (0 < v164);
                    size_t v168;
                    if (v165)
                    {
                        v168 = v164;
                    }
                    else
                    {
                        v168 = v164;
                    }

                    v171 = v168;
                }
                else
                {
                    v171 = 0;
                }

                const bool v173 = (v171 == 0);
                bool v174;
                if (v173)
                {
                    v174 = true;
                }
                else
                {
                    v174 = false;
                }

                const bool v175 = (v174 == true);
                size_t v220;
                if (v175)
                {
                    v220 = input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size;
                }
                else
                {
                    const size_t v176 = CodegenInteger::NatDiv(input.m_voice, 3);
                    size_t v195;
                    if (input.m_config.m_arp.m_clock[v176].m_present)
                    {
                        const size_t v179 = CodegenInteger::NatDiv(input.m_voice, 3);
                        bool v180;
                        size_t v181;
                        if (input.m_config.m_arp.m_reset[v179].m_present)
                        {
                            v180 = true;
                            v181 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v179].m_value];
                        }
                        else
                        {
                            v180 = false;
                            v181 = size_t{};
                        }

                        size_t v188;
                        if (v180)
                        {
                            const size_t v182 = CodegenInteger::NatMod(v181, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v176].m_value]);
                            const bool v183 = (v182 == 0);
                            bool v184;
                            if (v183)
                            {
                                v184 = true;
                            }
                            else
                            {
                                v184 = false;
                            }

                            const bool v185 = (v184 == true);
                            size_t v187;
                            if (v185)
                            {
                                const size_t v186 = CodegenInteger::NatDiv(v181, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v176].m_value]);
                                v187 = v186;
                            }
                            else
                            {
                                v187 = 0;
                            }

                            v188 = v187;
                        }
                        else
                        {
                            v188 = 0;
                        }

                        const bool v189 = (0 < v188);
                        size_t v192;
                        if (v189)
                        {
                            v192 = v188;
                        }
                        else
                        {
                            v192 = v188;
                        }

                        v195 = v192;
                    }
                    else
                    {
                        v195 = 0;
                    }

                    const bool v197 = (v151 <= v195);
                    size_t v219;
                    if (v197)
                    {
                        v219 = v151;
                    }
                    else
                    {
                        const size_t v198 = CodegenInteger::NatDiv(input.m_voice, 3);
                        size_t v217;
                        if (input.m_config.m_arp.m_clock[v198].m_present)
                        {
                            const size_t v201 = CodegenInteger::NatDiv(input.m_voice, 3);
                            bool v202;
                            size_t v203;
                            if (input.m_config.m_arp.m_reset[v201].m_present)
                            {
                                v202 = true;
                                v203 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v201].m_value];
                            }
                            else
                            {
                                v202 = false;
                                v203 = size_t{};
                            }

                            size_t v210;
                            if (v202)
                            {
                                const size_t v204 = CodegenInteger::NatMod(v203, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v198].m_value]);
                                const bool v205 = (v204 == 0);
                                bool v206;
                                if (v205)
                                {
                                    v206 = true;
                                }
                                else
                                {
                                    v206 = false;
                                }

                                const bool v207 = (v206 == true);
                                size_t v209;
                                if (v207)
                                {
                                    const size_t v208 = CodegenInteger::NatDiv(v203, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v198].m_value]);
                                    v209 = v208;
                                }
                                else
                                {
                                    v209 = 0;
                                }

                                v210 = v209;
                            }
                            else
                            {
                                v210 = 0;
                            }

                            const bool v211 = (0 < v210);
                            size_t v214;
                            if (v211)
                            {
                                v214 = v210;
                            }
                            else
                            {
                                v214 = v210;
                            }

                            v217 = v214;
                        }
                        else
                        {
                            v217 = 0;
                        }

                        v219 = v217;
                    }

                    v220 = v219;
                }

                const std::int64_t v221 = CodegenInteger::FromIndex(0);
                const std::int64_t v222 = CodegenInteger::FromIndex(0);
                struct loop_v223_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v223_Type loop_v223;
                loop_v223.m_rhythmSlot = v115;
                loop_v223.m_motivePosition = v221;
                loop_v223.m_noteIndex = v222;
                for (std::size_t v224 = 0; v224 < 15; ++v224)
                {
                    const size_t v225 = (15 < v224 ? 0 : 15 - v224);
                    const bool v226 = (v225 < v220);
                    size_t v391;
                    std::int64_t v392;
                    std::int64_t v393;
                    if (v226)
                    {
                        const std::int64_t v227 = static_cast<std::int64_t>(v225);
                        const size_t v228 = CodegenInteger::NatDiv(input.m_voice, 3);
                        std::int64_t v248;
                        if (input.m_config.m_arp.m_clock[v228].m_present)
                        {
                            const std::int64_t v229 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v228].m_value]);
                            const std::int64_t v230 = CodegenInteger::FloorDiv(input.m_tick, v229);
                            const size_t v231 = CodegenInteger::NatDiv(input.m_voice, 3);
                            bool v232;
                            size_t v233;
                            if (input.m_config.m_arp.m_reset[v231].m_present)
                            {
                                v232 = true;
                                v233 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v231].m_value];
                            }
                            else
                            {
                                v232 = false;
                                v233 = size_t{};
                            }

                            size_t v240;
                            if (v232)
                            {
                                const size_t v234 = CodegenInteger::NatMod(v233, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v228].m_value]);
                                const bool v235 = (v234 == 0);
                                bool v236;
                                if (v235)
                                {
                                    v236 = true;
                                }
                                else
                                {
                                    v236 = false;
                                }

                                const bool v237 = (v236 == true);
                                size_t v239;
                                if (v237)
                                {
                                    const size_t v238 = CodegenInteger::NatDiv(v233, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v228].m_value]);
                                    v239 = v238;
                                }
                                else
                                {
                                    v239 = 0;
                                }

                                v240 = v239;
                            }
                            else
                            {
                                v240 = 0;
                            }

                            const bool v241 = (0 < v240);
                            std::int64_t v245;
                            if (v241)
                            {
                                const std::int64_t v242 = static_cast<std::int64_t>(v240);
                                const std::int64_t v243 = CodegenInteger::EuclideanMod(v230, v242);
                                v245 = v243;
                            }
                            else
                            {
                                v245 = v230;
                            }

                            v248 = v245;
                        }
                        else
                        {
                            const std::int64_t v246 = CodegenInteger::FromIndex(0);
                            v248 = v246;
                        }

                        const std::int64_t v249 = (v248 - v227);
                        const size_t v250 = CodegenInteger::NatDiv(input.m_voice, 3);
                        size_t v269;
                        if (input.m_config.m_arp.m_clock[v250].m_present)
                        {
                            const size_t v253 = CodegenInteger::NatDiv(input.m_voice, 3);
                            bool v254;
                            size_t v255;
                            if (input.m_config.m_arp.m_reset[v253].m_present)
                            {
                                v254 = true;
                                v255 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v253].m_value];
                            }
                            else
                            {
                                v254 = false;
                                v255 = size_t{};
                            }

                            size_t v262;
                            if (v254)
                            {
                                const size_t v256 = CodegenInteger::NatMod(v255, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v250].m_value]);
                                const bool v257 = (v256 == 0);
                                bool v258;
                                if (v257)
                                {
                                    v258 = true;
                                }
                                else
                                {
                                    v258 = false;
                                }

                                const bool v259 = (v258 == true);
                                size_t v261;
                                if (v259)
                                {
                                    const size_t v260 = CodegenInteger::NatDiv(v255, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v250].m_value]);
                                    v261 = v260;
                                }
                                else
                                {
                                    v261 = 0;
                                }

                                v262 = v261;
                            }
                            else
                            {
                                v262 = 0;
                            }

                            const bool v263 = (0 < v262);
                            size_t v266;
                            if (v263)
                            {
                                v266 = v262;
                            }
                            else
                            {
                                v266 = v262;
                            }

                            v269 = v266;
                        }
                        else
                        {
                            v269 = 0;
                        }

                        const bool v271 = (0 < v269);
                        std::int64_t v298;
                        if (v271)
                        {
                            const std::int64_t v272 = CodegenInteger::FromIndex(0);
                            const bool v273 = (v249 < v272);
                            std::int64_t v297;
                            if (v273)
                            {
                                const size_t v274 = CodegenInteger::NatDiv(input.m_voice, 3);
                                size_t v293;
                                if (input.m_config.m_arp.m_clock[v274].m_present)
                                {
                                    const size_t v277 = CodegenInteger::NatDiv(input.m_voice, 3);
                                    bool v278;
                                    size_t v279;
                                    if (input.m_config.m_arp.m_reset[v277].m_present)
                                    {
                                        v278 = true;
                                        v279 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v277].m_value];
                                    }
                                    else
                                    {
                                        v278 = false;
                                        v279 = size_t{};
                                    }

                                    size_t v286;
                                    if (v278)
                                    {
                                        const size_t v280 = CodegenInteger::NatMod(v279, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v274].m_value]);
                                        const bool v281 = (v280 == 0);
                                        bool v282;
                                        if (v281)
                                        {
                                            v282 = true;
                                        }
                                        else
                                        {
                                            v282 = false;
                                        }

                                        const bool v283 = (v282 == true);
                                        size_t v285;
                                        if (v283)
                                        {
                                            const size_t v284 = CodegenInteger::NatDiv(v279, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v274].m_value]);
                                            v285 = v284;
                                        }
                                        else
                                        {
                                            v285 = 0;
                                        }

                                        v286 = v285;
                                    }
                                    else
                                    {
                                        v286 = 0;
                                    }

                                    const bool v287 = (0 < v286);
                                    size_t v290;
                                    if (v287)
                                    {
                                        v290 = v286;
                                    }
                                    else
                                    {
                                        v290 = v286;
                                    }

                                    v293 = v290;
                                }
                                else
                                {
                                    v293 = 0;
                                }

                                const std::int64_t v295 = static_cast<std::int64_t>(v293);
                                const std::int64_t v296 = (v249 + v295);
                                v297 = v296;
                            }
                            else
                            {
                                v297 = v249;
                            }

                            v298 = v297;
                        }
                        else
                        {
                            v298 = v249;
                        }

                        const std::int64_t v299 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
                        const std::int64_t v300 = CodegenInteger::EuclideanMod(v298, v299);
                        const size_t v301 = static_cast<size_t>(v300);
                        const std::int64_t v302 = static_cast<std::int64_t>(v225);
                        const size_t v303 = CodegenInteger::NatDiv(input.m_voice, 3);
                        std::int64_t v323;
                        if (input.m_config.m_arp.m_clock[v303].m_present)
                        {
                            const std::int64_t v304 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v303].m_value]);
                            const std::int64_t v305 = CodegenInteger::FloorDiv(input.m_tick, v304);
                            const size_t v306 = CodegenInteger::NatDiv(input.m_voice, 3);
                            bool v307;
                            size_t v308;
                            if (input.m_config.m_arp.m_reset[v306].m_present)
                            {
                                v307 = true;
                                v308 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v306].m_value];
                            }
                            else
                            {
                                v307 = false;
                                v308 = size_t{};
                            }

                            size_t v315;
                            if (v307)
                            {
                                const size_t v309 = CodegenInteger::NatMod(v308, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v303].m_value]);
                                const bool v310 = (v309 == 0);
                                bool v311;
                                if (v310)
                                {
                                    v311 = true;
                                }
                                else
                                {
                                    v311 = false;
                                }

                                const bool v312 = (v311 == true);
                                size_t v314;
                                if (v312)
                                {
                                    const size_t v313 = CodegenInteger::NatDiv(v308, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v303].m_value]);
                                    v314 = v313;
                                }
                                else
                                {
                                    v314 = 0;
                                }

                                v315 = v314;
                            }
                            else
                            {
                                v315 = 0;
                            }

                            const bool v316 = (0 < v315);
                            std::int64_t v320;
                            if (v316)
                            {
                                const std::int64_t v317 = static_cast<std::int64_t>(v315);
                                const std::int64_t v318 = CodegenInteger::EuclideanMod(v305, v317);
                                v320 = v318;
                            }
                            else
                            {
                                v320 = v305;
                            }

                            v323 = v320;
                        }
                        else
                        {
                            const std::int64_t v321 = CodegenInteger::FromIndex(0);
                            v323 = v321;
                        }

                        const std::int64_t v324 = (v323 - v302);
                        const size_t v325 = CodegenInteger::NatDiv(input.m_voice, 3);
                        size_t v344;
                        if (input.m_config.m_arp.m_clock[v325].m_present)
                        {
                            const size_t v328 = CodegenInteger::NatDiv(input.m_voice, 3);
                            bool v329;
                            size_t v330;
                            if (input.m_config.m_arp.m_reset[v328].m_present)
                            {
                                v329 = true;
                                v330 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v328].m_value];
                            }
                            else
                            {
                                v329 = false;
                                v330 = size_t{};
                            }

                            size_t v337;
                            if (v329)
                            {
                                const size_t v331 = CodegenInteger::NatMod(v330, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v325].m_value]);
                                const bool v332 = (v331 == 0);
                                bool v333;
                                if (v332)
                                {
                                    v333 = true;
                                }
                                else
                                {
                                    v333 = false;
                                }

                                const bool v334 = (v333 == true);
                                size_t v336;
                                if (v334)
                                {
                                    const size_t v335 = CodegenInteger::NatDiv(v330, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v325].m_value]);
                                    v336 = v335;
                                }
                                else
                                {
                                    v336 = 0;
                                }

                                v337 = v336;
                            }
                            else
                            {
                                v337 = 0;
                            }

                            const bool v338 = (0 < v337);
                            size_t v341;
                            if (v338)
                            {
                                v341 = v337;
                            }
                            else
                            {
                                v341 = v337;
                            }

                            v344 = v341;
                        }
                        else
                        {
                            v344 = 0;
                        }

                        const bool v346 = (0 < v344);
                        std::int64_t v373;
                        if (v346)
                        {
                            const std::int64_t v347 = CodegenInteger::FromIndex(0);
                            const bool v348 = (v324 < v347);
                            std::int64_t v372;
                            if (v348)
                            {
                                const size_t v349 = CodegenInteger::NatDiv(input.m_voice, 3);
                                size_t v368;
                                if (input.m_config.m_arp.m_clock[v349].m_present)
                                {
                                    const size_t v352 = CodegenInteger::NatDiv(input.m_voice, 3);
                                    bool v353;
                                    size_t v354;
                                    if (input.m_config.m_arp.m_reset[v352].m_present)
                                    {
                                        v353 = true;
                                        v354 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v352].m_value];
                                    }
                                    else
                                    {
                                        v353 = false;
                                        v354 = size_t{};
                                    }

                                    size_t v361;
                                    if (v353)
                                    {
                                        const size_t v355 = CodegenInteger::NatMod(v354, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v349].m_value]);
                                        const bool v356 = (v355 == 0);
                                        bool v357;
                                        if (v356)
                                        {
                                            v357 = true;
                                        }
                                        else
                                        {
                                            v357 = false;
                                        }

                                        const bool v358 = (v357 == true);
                                        size_t v360;
                                        if (v358)
                                        {
                                            const size_t v359 = CodegenInteger::NatDiv(v354, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v349].m_value]);
                                            v360 = v359;
                                        }
                                        else
                                        {
                                            v360 = 0;
                                        }

                                        v361 = v360;
                                    }
                                    else
                                    {
                                        v361 = 0;
                                    }

                                    const bool v362 = (0 < v361);
                                    size_t v365;
                                    if (v362)
                                    {
                                        v365 = v361;
                                    }
                                    else
                                    {
                                        v365 = v361;
                                    }

                                    v368 = v365;
                                }
                                else
                                {
                                    v368 = 0;
                                }

                                const std::int64_t v370 = static_cast<std::int64_t>(v368);
                                const std::int64_t v371 = (v324 + v370);
                                v372 = v371;
                            }
                            else
                            {
                                v372 = v324;
                            }

                            v373 = v372;
                        }
                        else
                        {
                            v373 = v324;
                        }

                        const std::int64_t v374 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
                        const std::int64_t v375 = CodegenInteger::EuclideanDiv(v373, v374);
                        [[maybe_unused]] size_t loop_v376;
                        loop_v376 = 0;
                        for (std::size_t v377 = 0; v377 < 8; ++v377)
                        {
                            const bool v378 = (v377 <= v301);
                            bool v379;
                            if (v378)
                            {
                                v379 = true;
                            }
                            else
                            {
                                v379 = false;
                            }

                            bool v380;
                            if (v379)
                            {
                                v380 = ((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v377) & 1u) != 0);
                            }
                            else
                            {
                                v380 = false;
                            }

                            const bool v381 = (v380 == true);
                            size_t v383;
                            if (v381)
                            {
                                const size_t v382 = CodegenInteger::Add<size_t>(loop_v376, 1);
                                v383 = v382;
                            }
                            else
                            {
                                v383 = loop_v376;
                            }

                            loop_v376 = v383;
                        }

                        const std::int64_t v384 = CodegenInteger::FromIndex(loop_v376);
                        const std::int64_t v385 = CodegenInteger::FromIndex(1);
                        const std::int64_t v386 = CodegenInteger::Subtract(v384, v385);
                        const bool v387 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v301) & 1u) != 0) == true);
                        size_t v388;
                        std::int64_t v389;
                        std::int64_t v390;
                        if (v387)
                        {
                            v388 = v301;
                            v389 = v375;
                            v390 = v386;
                        }
                        else
                        {
                            v388 = loop_v223.m_rhythmSlot;
                            v389 = loop_v223.m_motivePosition;
                            v390 = loop_v223.m_noteIndex;
                        }

                        v391 = v388;
                        v392 = v389;
                        v393 = v390;
                    }
                    else
                    {
                        v391 = loop_v223.m_rhythmSlot;
                        v392 = loop_v223.m_motivePosition;
                        v393 = loop_v223.m_noteIndex;
                    }

                    loop_v223.m_rhythmSlot = v391;
                    loop_v223.m_motivePosition = v392;
                    loop_v223.m_noteIndex = v393;
                }

                v395 = loop_v223.m_motivePosition;
                v396 = loop_v223.m_noteIndex;
            }

            const bool v397 = (input.m_config.m_arp.m_settings[input.m_voice].m_cycle == true);
            double v467;
            if (v397)
            {
                [[maybe_unused]] size_t loop_v398;
                loop_v398 = 0;
                for (std::size_t v399 = 0; v399 < 8; ++v399)
                {
                    const bool v400 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v399) & 1u) != 0) == true);
                    size_t v402;
                    if (v400)
                    {
                        const size_t v401 = CodegenInteger::Add<size_t>(loop_v398, 1);
                        v402 = v401;
                    }
                    else
                    {
                        v402 = loop_v398;
                    }

                    loop_v398 = v402;
                }

                const bool v403 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v406;
                if (v403)
                {
                    const std::int64_t v404 = CodegenInteger::FromIndex(loop_v398);
                    const std::int64_t v405 = CodegenInteger::Subtract(v404, v396);
                    v406 = v405;
                }
                else
                {
                    v406 = v396;
                }

                const double v407 = static_cast<double>(v406);
                const double v408 = (v407 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v409 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v408);
                const double v410 = static_cast<double>(v395);
                const double v411 = (v410 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v412 = (v409 + v411);
                [[maybe_unused]] size_t loop_v413;
                loop_v413 = 0;
                for (std::size_t v414 = 0; v414 < 8; ++v414)
                {
                    const bool v415 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v414) & 1u) != 0) == true);
                    size_t v417;
                    if (v415)
                    {
                        const size_t v416 = CodegenInteger::Add<size_t>(loop_v413, 1);
                        v417 = v416;
                    }
                    else
                    {
                        v417 = loop_v413;
                    }

                    loop_v413 = v417;
                }

                const bool v418 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v421;
                if (v418)
                {
                    const std::int64_t v419 = CodegenInteger::FromIndex(loop_v413);
                    const std::int64_t v420 = CodegenInteger::Subtract(v419, v396);
                    v421 = v420;
                }
                else
                {
                    v421 = v396;
                }

                const double v422 = static_cast<double>(v421);
                const double v423 = (v422 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v424 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v423);
                const double v425 = static_cast<double>(v395);
                const double v426 = (v425 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v427 = (v424 + v426);
                const double v428 = (v427 / 0x10000000000000p-51);
                const double v429 = std::floor(v428);
                const double v430 = (0x10000000000000p-51 * v429);
                const double v431 = (v412 - v430);
                const bool v432 = (1.0 < v431);
                double v434;
                if (v432)
                {
                    const double v433 = (0x10000000000000p-51 - v431);
                    v434 = v433;
                }
                else
                {
                    v434 = v431;
                }

                v467 = v434;
            }
            else
            {
                [[maybe_unused]] size_t loop_v435;
                loop_v435 = 0;
                for (std::size_t v436 = 0; v436 < 8; ++v436)
                {
                    const bool v437 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v436) & 1u) != 0) == true);
                    size_t v439;
                    if (v437)
                    {
                        const size_t v438 = CodegenInteger::Add<size_t>(loop_v435, 1);
                        v439 = v438;
                    }
                    else
                    {
                        v439 = loop_v435;
                    }

                    loop_v435 = v439;
                }

                const bool v440 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v443;
                if (v440)
                {
                    const std::int64_t v441 = CodegenInteger::FromIndex(loop_v435);
                    const std::int64_t v442 = CodegenInteger::Subtract(v441, v396);
                    v443 = v442;
                }
                else
                {
                    v443 = v396;
                }

                const double v444 = static_cast<double>(v443);
                const double v445 = (v444 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v446 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v445);
                const double v447 = static_cast<double>(v395);
                const double v448 = (v447 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v449 = (v446 + v448);
                [[maybe_unused]] size_t loop_v450;
                loop_v450 = 0;
                for (std::size_t v451 = 0; v451 < 8; ++v451)
                {
                    const bool v452 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v451) & 1u) != 0) == true);
                    size_t v454;
                    if (v452)
                    {
                        const size_t v453 = CodegenInteger::Add<size_t>(loop_v450, 1);
                        v454 = v453;
                    }
                    else
                    {
                        v454 = loop_v450;
                    }

                    loop_v450 = v454;
                }

                const bool v455 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v458;
                if (v455)
                {
                    const std::int64_t v456 = CodegenInteger::FromIndex(loop_v450);
                    const std::int64_t v457 = CodegenInteger::Subtract(v456, v396);
                    v458 = v457;
                }
                else
                {
                    v458 = v396;
                }

                const double v459 = static_cast<double>(v458);
                const double v460 = (v459 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v461 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v460);
                const double v462 = static_cast<double>(v395);
                const double v463 = (v462 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v464 = (v461 + v463);
                const double v465 = std::floor(v464);
                const double v466 = (v449 - v465);
                v467 = v466;
            }

            const bool v468 = (input.m_config.m_arp.m_settings[input.m_voice].m_invert == true);
            double v470;
            if (v468)
            {
                const double v469 = (1.0 - v467);
                v470 = v469;
            }
            else
            {
                v470 = v467;
            }

            const double v471 = (input.m_config.m_arp.m_settings[input.m_voice].m_max - input.m_config.m_arp.m_settings[input.m_voice].m_min);
            const double v472 = (v470 * v471);
            const double v473 = (input.m_config.m_arp.m_settings[input.m_voice].m_min + v472);
            v474 = v473;
        }

        [[maybe_unused]] unsigned char loop_v475;
        loop_v475 = static_cast<unsigned char>(0ULL);
        for (std::size_t v476 = 0; v476 < 6; ++v476)
        {
            const std::int64_t v477 = static_cast<std::int64_t>(input.m_config.m_time.m_period[v476]);
            const std::int64_t v478 = CodegenInteger::FloorDiv(input.m_tick, v477);
            bool v479;
            size_t v480;
            if (input.m_config.m_time.m_rhythm[v476].m_reset.m_present)
            {
                v479 = true;
                v480 = input.m_config.m_time.m_period[input.m_config.m_time.m_rhythm[v476].m_reset.m_value];
            }
            else
            {
                v479 = false;
                v480 = size_t{};
            }

            size_t v487;
            if (v479)
            {
                const size_t v481 = CodegenInteger::NatMod(v480, input.m_config.m_time.m_period[v476]);
                const bool v482 = (v481 == 0);
                bool v483;
                if (v482)
                {
                    v483 = true;
                }
                else
                {
                    v483 = false;
                }

                const bool v484 = (v483 == true);
                size_t v486;
                if (v484)
                {
                    const size_t v485 = CodegenInteger::NatDiv(v480, input.m_config.m_time.m_period[v476]);
                    v486 = v485;
                }
                else
                {
                    v486 = 0;
                }

                v487 = v486;
            }
            else
            {
                v487 = 0;
            }

            const bool v488 = (0 < v487);
            std::int64_t v492;
            if (v488)
            {
                const std::int64_t v489 = static_cast<std::int64_t>(v487);
                const std::int64_t v490 = CodegenInteger::EuclideanMod(v478, v489);
                v492 = v490;
            }
            else
            {
                v492 = v478;
            }

            const std::int64_t v493 = CodegenInteger::FromIndex(input.m_config.m_time.m_rhythm[v476].m_gates.m_size);
            const std::int64_t v494 = CodegenInteger::EuclideanMod(v492, v493);
            const size_t v495 = static_cast<size_t>(v494);
            const bool v496 = (((((input.m_config.m_time.m_rhythm[v476].m_gates.m_gate) >> v495) & 1u) != 0) == true);
            unsigned char v499;
            if (v496)
            {
                const unsigned char v497 = static_cast<unsigned char>((v476 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v476 : 0ULL) & 63ULL);
                const unsigned char v498 = (loop_v475 | v497);
                v499 = v498;
            }
            else
            {
                v499 = loop_v475;
            }

            loop_v475 = v499;
        }

        const size_t v500 = CodegenInteger::NatDiv(input.m_voice, 3);
        size_t v519;
        std::int64_t v520;
        if (input.m_config.m_arp.m_clock[v500].m_present)
        {
            const std::int64_t v501 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v500].m_value]);
            const std::int64_t v502 = CodegenInteger::FloorDiv(input.m_tick, v501);
            const size_t v503 = CodegenInteger::NatDiv(input.m_voice, 3);
            bool v504;
            size_t v505;
            if (input.m_config.m_arp.m_reset[v503].m_present)
            {
                v504 = true;
                v505 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v503].m_value];
            }
            else
            {
                v504 = false;
                v505 = size_t{};
            }

            size_t v512;
            if (v504)
            {
                const size_t v506 = CodegenInteger::NatMod(v505, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v500].m_value]);
                const bool v507 = (v506 == 0);
                bool v508;
                if (v507)
                {
                    v508 = true;
                }
                else
                {
                    v508 = false;
                }

                const bool v509 = (v508 == true);
                size_t v511;
                if (v509)
                {
                    const size_t v510 = CodegenInteger::NatDiv(v505, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v500].m_value]);
                    v511 = v510;
                }
                else
                {
                    v511 = 0;
                }

                v512 = v511;
            }
            else
            {
                v512 = 0;
            }

            const bool v513 = (0 < v512);
            size_t v516;
            std::int64_t v517;
            if (v513)
            {
                const std::int64_t v514 = static_cast<std::int64_t>(v512);
                const std::int64_t v515 = CodegenInteger::EuclideanMod(v502, v514);
                v516 = v512;
                v517 = v515;
            }
            else
            {
                v516 = v512;
                v517 = v502;
            }

            v519 = v516;
            v520 = v517;
        }
        else
        {
            const std::int64_t v518 = CodegenInteger::FromIndex(0);
            v519 = 0;
            v520 = v518;
        }

        [[maybe_unused]] unsigned char loop_v521;
        loop_v521 = static_cast<unsigned char>(0ULL);
        for (std::size_t v522 = 0; v522 < 6; ++v522)
        {
            const std::int64_t v523 = static_cast<std::int64_t>(input.m_config.m_time.m_period[v522]);
            const std::int64_t v524 = CodegenInteger::FloorDiv(input.m_tick, v523);
            bool v525;
            size_t v526;
            if (input.m_config.m_time.m_rhythm[v522].m_reset.m_present)
            {
                v525 = true;
                v526 = input.m_config.m_time.m_period[input.m_config.m_time.m_rhythm[v522].m_reset.m_value];
            }
            else
            {
                v525 = false;
                v526 = size_t{};
            }

            size_t v533;
            if (v525)
            {
                const size_t v527 = CodegenInteger::NatMod(v526, input.m_config.m_time.m_period[v522]);
                const bool v528 = (v527 == 0);
                bool v529;
                if (v528)
                {
                    v529 = true;
                }
                else
                {
                    v529 = false;
                }

                const bool v530 = (v529 == true);
                size_t v532;
                if (v530)
                {
                    const size_t v531 = CodegenInteger::NatDiv(v526, input.m_config.m_time.m_period[v522]);
                    v532 = v531;
                }
                else
                {
                    v532 = 0;
                }

                v533 = v532;
            }
            else
            {
                v533 = 0;
            }

            const bool v534 = (0 < v533);
            std::int64_t v538;
            if (v534)
            {
                const std::int64_t v535 = static_cast<std::int64_t>(v533);
                const std::int64_t v536 = CodegenInteger::EuclideanMod(v524, v535);
                v538 = v536;
            }
            else
            {
                v538 = v524;
            }

            const std::int64_t v539 = CodegenInteger::FromIndex(input.m_config.m_time.m_rhythm[v522].m_gates.m_size);
            const std::int64_t v540 = CodegenInteger::EuclideanMod(v538, v539);
            const size_t v541 = static_cast<size_t>(v540);
            const bool v542 = (((((input.m_config.m_time.m_rhythm[v522].m_gates.m_gate) >> v541) & 1u) != 0) == true);
            unsigned char v545;
            if (v542)
            {
                const unsigned char v543 = static_cast<unsigned char>((v522 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v522 : 0ULL) & 63ULL);
                const unsigned char v544 = (loop_v521 | v543);
                v545 = v544;
            }
            else
            {
                v545 = loop_v521;
            }

            loop_v521 = v545;
        }

        [[maybe_unused]] const auto v546 = SelectNonagonPitch::EvaluateFields(input.m_config.m_harmonic, input.m_voice, loop_v521, v474);
        const size_t v547 = CodegenInteger::NatDiv(input.m_voice, 3);
        const bool v548 = !input.m_config.m_arp.m_clock[v547].m_present;
        const bool v549 = (v548 == true);
        std::int64_t v662;
        std::int64_t v663;
        if (v549)
        {
            const std::int64_t v550 = CodegenInteger::FromIndex(0);
            const std::int64_t v551 = CodegenInteger::FromIndex(0);
            v662 = v550;
            v663 = v551;
        }
        else
        {
            const std::int64_t v552 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
            const std::int64_t v553 = CodegenInteger::EuclideanMod(v520, v552);
            const size_t v554 = static_cast<size_t>(v553);
            const std::int64_t v555 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
            const std::int64_t v556 = CodegenInteger::EuclideanDiv(v520, v555);
            [[maybe_unused]] size_t loop_v557;
            loop_v557 = 0;
            for (std::size_t v558 = 0; v558 < 8; ++v558)
            {
                const bool v559 = (v558 <= v554);
                bool v560;
                if (v559)
                {
                    v560 = true;
                }
                else
                {
                    v560 = false;
                }

                bool v561;
                if (v560)
                {
                    v561 = ((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v558) & 1u) != 0);
                }
                else
                {
                    v561 = false;
                }

                const bool v562 = (v561 == true);
                size_t v564;
                if (v562)
                {
                    const size_t v563 = CodegenInteger::Add<size_t>(loop_v557, 1);
                    v564 = v563;
                }
                else
                {
                    v564 = loop_v557;
                }

                loop_v557 = v564;
            }

            const bool v568 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v554) & 1u) != 0) == true);
            size_t v623;
            std::int64_t v624;
            if (v568)
            {
                v623 = v554;
                v624 = v556;
            }
            else
            {
                const size_t v569 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size));
                const bool v570 = (v519 == 0);
                bool v571;
                if (v570)
                {
                    v571 = true;
                }
                else
                {
                    v571 = false;
                }

                const bool v572 = (v571 == true);
                size_t v575;
                if (v572)
                {
                    v575 = input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size;
                }
                else
                {
                    const bool v573 = (v569 <= v519);
                    size_t v574;
                    if (v573)
                    {
                        v574 = v569;
                    }
                    else
                    {
                        v574 = v519;
                    }

                    v575 = v574;
                }

                const std::int64_t v576 = CodegenInteger::FromIndex(0);
                const std::int64_t v577 = CodegenInteger::FromIndex(0);
                struct loop_v578_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v578_Type loop_v578;
                loop_v578.m_rhythmSlot = v554;
                loop_v578.m_motivePosition = v576;
                loop_v578.m_noteIndex = v577;
                for (std::size_t v579 = 0; v579 < 15; ++v579)
                {
                    const size_t v580 = (15 < v579 ? 0 : 15 - v579);
                    const bool v581 = (v580 < v575);
                    size_t v620;
                    std::int64_t v621;
                    std::int64_t v622;
                    if (v581)
                    {
                        const std::int64_t v582 = static_cast<std::int64_t>(v580);
                        const std::int64_t v583 = (v520 - v582);
                        const bool v584 = (0 < v519);
                        std::int64_t v590;
                        if (v584)
                        {
                            const std::int64_t v585 = CodegenInteger::FromIndex(0);
                            const bool v586 = (v583 < v585);
                            std::int64_t v589;
                            if (v586)
                            {
                                const std::int64_t v587 = static_cast<std::int64_t>(v519);
                                const std::int64_t v588 = (v583 + v587);
                                v589 = v588;
                            }
                            else
                            {
                                v589 = v583;
                            }

                            v590 = v589;
                        }
                        else
                        {
                            v590 = v583;
                        }

                        const std::int64_t v591 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
                        const std::int64_t v592 = CodegenInteger::EuclideanMod(v590, v591);
                        const size_t v593 = static_cast<size_t>(v592);
                        const std::int64_t v594 = static_cast<std::int64_t>(v580);
                        const std::int64_t v595 = (v520 - v594);
                        const bool v596 = (0 < v519);
                        std::int64_t v602;
                        if (v596)
                        {
                            const std::int64_t v597 = CodegenInteger::FromIndex(0);
                            const bool v598 = (v595 < v597);
                            std::int64_t v601;
                            if (v598)
                            {
                                const std::int64_t v599 = static_cast<std::int64_t>(v519);
                                const std::int64_t v600 = (v595 + v599);
                                v601 = v600;
                            }
                            else
                            {
                                v601 = v595;
                            }

                            v602 = v601;
                        }
                        else
                        {
                            v602 = v595;
                        }

                        const std::int64_t v603 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
                        const std::int64_t v604 = CodegenInteger::EuclideanDiv(v602, v603);
                        [[maybe_unused]] size_t loop_v605;
                        loop_v605 = 0;
                        for (std::size_t v606 = 0; v606 < 8; ++v606)
                        {
                            const bool v607 = (v606 <= v593);
                            bool v608;
                            if (v607)
                            {
                                v608 = true;
                            }
                            else
                            {
                                v608 = false;
                            }

                            bool v609;
                            if (v608)
                            {
                                v609 = ((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v606) & 1u) != 0);
                            }
                            else
                            {
                                v609 = false;
                            }

                            const bool v610 = (v609 == true);
                            size_t v612;
                            if (v610)
                            {
                                const size_t v611 = CodegenInteger::Add<size_t>(loop_v605, 1);
                                v612 = v611;
                            }
                            else
                            {
                                v612 = loop_v605;
                            }

                            loop_v605 = v612;
                        }

                        const std::int64_t v613 = CodegenInteger::FromIndex(loop_v605);
                        const std::int64_t v614 = CodegenInteger::FromIndex(1);
                        const std::int64_t v615 = CodegenInteger::Subtract(v613, v614);
                        const bool v616 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v593) & 1u) != 0) == true);
                        size_t v617;
                        std::int64_t v618;
                        std::int64_t v619;
                        if (v616)
                        {
                            v617 = v593;
                            v618 = v604;
                            v619 = v615;
                        }
                        else
                        {
                            v617 = loop_v578.m_rhythmSlot;
                            v618 = loop_v578.m_motivePosition;
                            v619 = loop_v578.m_noteIndex;
                        }

                        v620 = v617;
                        v621 = v618;
                        v622 = v619;
                    }
                    else
                    {
                        v620 = loop_v578.m_rhythmSlot;
                        v621 = loop_v578.m_motivePosition;
                        v622 = loop_v578.m_noteIndex;
                    }

                    loop_v578.m_rhythmSlot = v620;
                    loop_v578.m_motivePosition = v621;
                    loop_v578.m_noteIndex = v622;
                }

                v623 = loop_v578.m_rhythmSlot;
                v624 = loop_v578.m_motivePosition;
            }

            const size_t v626 = CodegenInteger::NatDiv(input.m_voice, 3);
            std::int64_t v661;
            if (input.m_config.m_arp.m_reset[v626].m_present)
            {
                const bool v627 = (0 < v519);
                std::int64_t v659;
                if (v627)
                {
                    const std::int64_t v628 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v626].m_value]);
                    const std::int64_t v629 = CodegenInteger::FloorDiv(input.m_tick, v628);
                    const std::int64_t v630 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
                    const std::int64_t v631 = CodegenInteger::EuclideanMod(v520, v630);
                    const size_t v632 = static_cast<size_t>(v631);
                    const std::int64_t v633 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
                    const std::int64_t v634 = CodegenInteger::EuclideanDiv(v520, v633);
                    [[maybe_unused]] size_t loop_v635;
                    loop_v635 = 0;
                    for (std::size_t v636 = 0; v636 < 8; ++v636)
                    {
                        const bool v637 = (v636 <= v632);
                        bool v638;
                        if (v637)
                        {
                            v638 = true;
                        }
                        else
                        {
                            v638 = false;
                        }

                        bool v639;
                        if (v638)
                        {
                            v639 = ((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v636) & 1u) != 0);
                        }
                        else
                        {
                            v639 = false;
                        }

                        const bool v640 = (v639 == true);
                        size_t v642;
                        if (v640)
                        {
                            const size_t v641 = CodegenInteger::Add<size_t>(loop_v635, 1);
                            v642 = v641;
                        }
                        else
                        {
                            v642 = loop_v635;
                        }

                        loop_v635 = v642;
                    }

                    const bool v646 = (v634 < v624);
                    bool v647;
                    if (v646)
                    {
                        v647 = true;
                    }
                    else
                    {
                        v647 = false;
                    }

                    bool v653;
                    if (v647)
                    {
                        v653 = true;
                    }
                    else
                    {
                        const bool v648 = (v624 == v634);
                        bool v649;
                        if (v648)
                        {
                            v649 = true;
                        }
                        else
                        {
                            v649 = false;
                        }

                        bool v652;
                        if (v649)
                        {
                            const bool v650 = (v632 < v623);
                            bool v651;
                            if (v650)
                            {
                                v651 = true;
                            }
                            else
                            {
                                v651 = false;
                            }

                            v652 = v651;
                        }
                        else
                        {
                            v652 = false;
                        }

                        v653 = v652;
                    }

                    const bool v654 = (v653 == true);
                    std::int64_t v657;
                    if (v654)
                    {
                        const std::int64_t v655 = CodegenInteger::FromIndex(1);
                        const std::int64_t v656 = (v629 - v655);
                        v657 = v656;
                    }
                    else
                    {
                        v657 = v629;
                    }

                    v659 = v657;
                }
                else
                {
                    const std::int64_t v658 = CodegenInteger::FromIndex(0);
                    v659 = v658;
                }

                v661 = v659;
            }
            else
            {
                const std::int64_t v660 = CodegenInteger::FromIndex(0);
                v661 = v660;
            }

            v662 = v661;
            v663 = v624;
        }

        Output output;
        output.m_time.m_tick = input.m_tick;
        output.m_time.m_timeSlice = loop_v475;
        output.m_time.m_clock.m_reset = v519;
        output.m_time.m_clock.m_position = v520;
        output.m_choice = v474;
        output.m_pitch.m_selectedSection.m_high[0] = v546.m_selectedSection.m_high[0];
        output.m_pitch.m_selectedSection.m_high[1] = v546.m_selectedSection.m_high[1];
        output.m_pitch.m_selectedSection.m_high[2] = v546.m_selectedSection.m_high[2];
        output.m_pitch.m_selectedSection.m_total[0] = v546.m_selectedSection.m_total[0];
        output.m_pitch.m_selectedSection.m_total[1] = v546.m_selectedSection.m_total[1];
        output.m_pitch.m_selectedSection.m_total[2] = v546.m_selectedSection.m_total[2];
        output.m_pitch.m_value.m_fraction.m_numerator = v546.m_value.m_fraction.m_numerator;
        output.m_pitch.m_value.m_fraction.m_denominator = v546.m_value.m_fraction.m_denominator;
        output.m_pitch.m_value.m_octave = v546.m_value.m_octave;
        output.m_pitch.m_value.m_fractionOctaves = v546.m_value.m_fractionOctaves;
        output.m_motive.m_fst = v662;
        output.m_motive.m_snd = v663;
        return output;
    }

    template<typename Field0>
    struct InputView
    {
        const Field0& m_config;
        size_t m_voice;
        std::int64_t m_tick;
    };

    template<typename Field0>
    static Output EvaluateFields(const Field0& field0, size_t field1, std::int64_t field2)
    {
        return Evaluate(InputView<Field0>{field0, field1, field2});
    }

};
