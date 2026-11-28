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
        const size_t v0 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
        const bool v1 = !input.m_config.m_arp.m_clock[v0].m_present;
        const bool v2 = (v1 == true);
        double v475;
        if (v2)
        {
            const bool v3 = (input.m_config.m_arp.m_settings[input.m_voice].m_cycle == true);
            double v85;
            if (v3)
            {
                [[maybe_unused]] unsigned char loop_v4;
                loop_v4 = static_cast<unsigned char>(0ULL);
                for (std::size_t v5 = 0; v5 < 8; ++v5)
                {
                    const bool v6 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v5) & 1u) != 0) == true);
                    unsigned char v10;
                    if (v6)
                    {
                        const size_t v7 = static_cast<size_t>(loop_v4);
                        const size_t v8 = (static_cast<size_t>(v7) + static_cast<size_t>(1));
                        const unsigned char v9 = static_cast<unsigned char>((static_cast<unsigned long long>(v8)) & 127ULL);
                        v10 = v9;
                    }
                    else
                    {
                        v10 = loop_v4;
                    }

                    loop_v4 = v10;
                }

                const size_t v11 = static_cast<size_t>(loop_v4);
                const bool v12 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v15;
                if (v12)
                {
                    const std::int64_t v13 = static_cast<std::int64_t>(v11);
                    const std::int64_t v14 = (static_cast<std::int64_t>(v13) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                    v15 = v14;
                }
                else
                {
                    v15 = static_cast<std::int64_t>(0LL);
                }

                const double v16 = static_cast<double>(v15);
                const double v17 = (v16 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v18 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v17);
                const double v19 = static_cast<double>(static_cast<std::int64_t>(0LL));
                const double v20 = (v19 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v21 = (v18 + v20);
                [[maybe_unused]] unsigned char loop_v22;
                loop_v22 = static_cast<unsigned char>(0ULL);
                for (std::size_t v23 = 0; v23 < 8; ++v23)
                {
                    const bool v24 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v23) & 1u) != 0) == true);
                    unsigned char v28;
                    if (v24)
                    {
                        const size_t v25 = static_cast<size_t>(loop_v22);
                        const size_t v26 = (static_cast<size_t>(v25) + static_cast<size_t>(1));
                        const unsigned char v27 = static_cast<unsigned char>((static_cast<unsigned long long>(v26)) & 127ULL);
                        v28 = v27;
                    }
                    else
                    {
                        v28 = loop_v22;
                    }

                    loop_v22 = v28;
                }

                const size_t v29 = static_cast<size_t>(loop_v22);
                const bool v30 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v33;
                if (v30)
                {
                    const std::int64_t v31 = static_cast<std::int64_t>(v29);
                    const std::int64_t v32 = (static_cast<std::int64_t>(v31) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                    v33 = v32;
                }
                else
                {
                    v33 = static_cast<std::int64_t>(0LL);
                }

                const double v34 = static_cast<double>(v33);
                const double v35 = (v34 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v36 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v35);
                const double v37 = static_cast<double>(static_cast<std::int64_t>(0LL));
                const double v38 = (v37 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v39 = (v36 + v38);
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
                [[maybe_unused]] unsigned char loop_v47;
                loop_v47 = static_cast<unsigned char>(0ULL);
                for (std::size_t v48 = 0; v48 < 8; ++v48)
                {
                    const bool v49 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v48) & 1u) != 0) == true);
                    unsigned char v53;
                    if (v49)
                    {
                        const size_t v50 = static_cast<size_t>(loop_v47);
                        const size_t v51 = (static_cast<size_t>(v50) + static_cast<size_t>(1));
                        const unsigned char v52 = static_cast<unsigned char>((static_cast<unsigned long long>(v51)) & 127ULL);
                        v53 = v52;
                    }
                    else
                    {
                        v53 = loop_v47;
                    }

                    loop_v47 = v53;
                }

                const size_t v54 = static_cast<size_t>(loop_v47);
                const bool v55 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v58;
                if (v55)
                {
                    const std::int64_t v56 = static_cast<std::int64_t>(v54);
                    const std::int64_t v57 = (static_cast<std::int64_t>(v56) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                    v58 = v57;
                }
                else
                {
                    v58 = static_cast<std::int64_t>(0LL);
                }

                const double v59 = static_cast<double>(v58);
                const double v60 = (v59 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v61 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v60);
                const double v62 = static_cast<double>(static_cast<std::int64_t>(0LL));
                const double v63 = (v62 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v64 = (v61 + v63);
                [[maybe_unused]] unsigned char loop_v65;
                loop_v65 = static_cast<unsigned char>(0ULL);
                for (std::size_t v66 = 0; v66 < 8; ++v66)
                {
                    const bool v67 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v66) & 1u) != 0) == true);
                    unsigned char v71;
                    if (v67)
                    {
                        const size_t v68 = static_cast<size_t>(loop_v65);
                        const size_t v69 = (static_cast<size_t>(v68) + static_cast<size_t>(1));
                        const unsigned char v70 = static_cast<unsigned char>((static_cast<unsigned long long>(v69)) & 127ULL);
                        v71 = v70;
                    }
                    else
                    {
                        v71 = loop_v65;
                    }

                    loop_v65 = v71;
                }

                const size_t v72 = static_cast<size_t>(loop_v65);
                const bool v73 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v76;
                if (v73)
                {
                    const std::int64_t v74 = static_cast<std::int64_t>(v72);
                    const std::int64_t v75 = (static_cast<std::int64_t>(v74) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                    v76 = v75;
                }
                else
                {
                    v76 = static_cast<std::int64_t>(0LL);
                }

                const double v77 = static_cast<double>(v76);
                const double v78 = (v77 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v79 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v78);
                const double v80 = static_cast<double>(static_cast<std::int64_t>(0LL));
                const double v81 = (v80 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v82 = (v79 + v81);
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
            v475 = v91;
        }
        else
        {
            const std::int64_t v92 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
            const size_t v93 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
            std::int64_t v112;
            if (input.m_config.m_arp.m_clock[v93].m_present)
            {
                const std::int64_t v94 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v93].m_value]);
                const std::int64_t v95 = CodegenInteger::FloorDiv(input.m_tick, v94);
                const size_t v96 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                bool v97;
                size_t v98;
                if (input.m_config.m_arp.m_reset[v96].m_present)
                {
                    v97 = true;
                    v98 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v96].m_value];
                }
                else
                {
                    v97 = false;
                    v98 = size_t{};
                }

                size_t v105;
                if (v97)
                {
                    const size_t v99 = (static_cast<size_t>(v98) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v93].m_value]));
                    const bool v100 = (v99 == 0);
                    bool v101;
                    if (v100)
                    {
                        v101 = true;
                    }
                    else
                    {
                        v101 = false;
                    }

                    const bool v102 = (v101 == true);
                    size_t v104;
                    if (v102)
                    {
                        const size_t v103 = (static_cast<size_t>(v98) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v93].m_value]));
                        v104 = v103;
                    }
                    else
                    {
                        v104 = 0;
                    }

                    v105 = v104;
                }
                else
                {
                    v105 = 0;
                }

                const bool v106 = (0 < v105);
                std::int64_t v110;
                if (v106)
                {
                    const std::int64_t v107 = static_cast<std::int64_t>(v105);
                    const std::int64_t v108 = CodegenInteger::FloorMod(v95, v107);
                    v110 = v108;
                }
                else
                {
                    v110 = v95;
                }

                v112 = v110;
            }
            else
            {
                v112 = static_cast<std::int64_t>(0LL);
            }

            const std::int64_t v113 = CodegenInteger::FloorMod(v112, v92);
            const size_t v114 = static_cast<size_t>(v113);
            const std::int64_t v115 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
            const size_t v116 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
            std::int64_t v135;
            if (input.m_config.m_arp.m_clock[v116].m_present)
            {
                const std::int64_t v117 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v116].m_value]);
                const std::int64_t v118 = CodegenInteger::FloorDiv(input.m_tick, v117);
                const size_t v119 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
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
                    const size_t v122 = (static_cast<size_t>(v121) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v116].m_value]));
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
                        const size_t v126 = (static_cast<size_t>(v121) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v116].m_value]));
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
                    const std::int64_t v131 = CodegenInteger::FloorMod(v118, v130);
                    v133 = v131;
                }
                else
                {
                    v133 = v118;
                }

                v135 = v133;
            }
            else
            {
                v135 = static_cast<std::int64_t>(0LL);
            }

            const std::int64_t v136 = CodegenInteger::FloorDiv(v135, v115);
            [[maybe_unused]] unsigned char loop_v137;
            loop_v137 = static_cast<unsigned char>(0ULL);
            for (std::size_t v138 = 0; v138 < 8; ++v138)
            {
                const bool v139 = (v138 <= v114);
                bool v140;
                if (v139)
                {
                    v140 = true;
                }
                else
                {
                    v140 = false;
                }

                bool v141;
                if (v140)
                {
                    v141 = ((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v138) & 1u) != 0);
                }
                else
                {
                    v141 = false;
                }

                const bool v142 = (v141 == true);
                unsigned char v146;
                if (v142)
                {
                    const size_t v143 = static_cast<size_t>(loop_v137);
                    const size_t v144 = (static_cast<size_t>(v143) + static_cast<size_t>(1));
                    const unsigned char v145 = static_cast<unsigned char>((static_cast<unsigned long long>(v144)) & 127ULL);
                    v146 = v145;
                }
                else
                {
                    v146 = loop_v137;
                }

                loop_v137 = v146;
            }

            const size_t v147 = static_cast<size_t>(loop_v137);
            const std::int64_t v148 = static_cast<std::int64_t>(v147);
            const std::int64_t v149 = (static_cast<std::int64_t>(v148) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
            const bool v150 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v114) & 1u) != 0) == true);
            std::int64_t v384;
            std::int64_t v385;
            if (v150)
            {
                v384 = v136;
                v385 = v149;
            }
            else
            {
                const size_t v151 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size));
                const size_t v152 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                size_t v170;
                if (input.m_config.m_arp.m_clock[v152].m_present)
                {
                    const size_t v155 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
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
                        const size_t v158 = (static_cast<size_t>(v157) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v152].m_value]));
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
                            const size_t v162 = (static_cast<size_t>(v157) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v152].m_value]));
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

                    v170 = v168;
                }
                else
                {
                    v170 = 0;
                }

                const bool v172 = (v170 == 0);
                bool v173;
                if (v172)
                {
                    v173 = true;
                }
                else
                {
                    v173 = false;
                }

                const bool v174 = (v173 == true);
                size_t v217;
                if (v174)
                {
                    v217 = input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size;
                }
                else
                {
                    const size_t v175 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                    size_t v193;
                    if (input.m_config.m_arp.m_clock[v175].m_present)
                    {
                        const size_t v178 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                        bool v179;
                        size_t v180;
                        if (input.m_config.m_arp.m_reset[v178].m_present)
                        {
                            v179 = true;
                            v180 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v178].m_value];
                        }
                        else
                        {
                            v179 = false;
                            v180 = size_t{};
                        }

                        size_t v187;
                        if (v179)
                        {
                            const size_t v181 = (static_cast<size_t>(v180) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v175].m_value]));
                            const bool v182 = (v181 == 0);
                            bool v183;
                            if (v182)
                            {
                                v183 = true;
                            }
                            else
                            {
                                v183 = false;
                            }

                            const bool v184 = (v183 == true);
                            size_t v186;
                            if (v184)
                            {
                                const size_t v185 = (static_cast<size_t>(v180) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v175].m_value]));
                                v186 = v185;
                            }
                            else
                            {
                                v186 = 0;
                            }

                            v187 = v186;
                        }
                        else
                        {
                            v187 = 0;
                        }

                        const bool v188 = (0 < v187);
                        size_t v191;
                        if (v188)
                        {
                            v191 = v187;
                        }
                        else
                        {
                            v191 = v187;
                        }

                        v193 = v191;
                    }
                    else
                    {
                        v193 = 0;
                    }

                    const bool v195 = (v151 <= v193);
                    size_t v216;
                    if (v195)
                    {
                        v216 = v151;
                    }
                    else
                    {
                        const size_t v196 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                        size_t v214;
                        if (input.m_config.m_arp.m_clock[v196].m_present)
                        {
                            const size_t v199 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                            bool v200;
                            size_t v201;
                            if (input.m_config.m_arp.m_reset[v199].m_present)
                            {
                                v200 = true;
                                v201 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v199].m_value];
                            }
                            else
                            {
                                v200 = false;
                                v201 = size_t{};
                            }

                            size_t v208;
                            if (v200)
                            {
                                const size_t v202 = (static_cast<size_t>(v201) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v196].m_value]));
                                const bool v203 = (v202 == 0);
                                bool v204;
                                if (v203)
                                {
                                    v204 = true;
                                }
                                else
                                {
                                    v204 = false;
                                }

                                const bool v205 = (v204 == true);
                                size_t v207;
                                if (v205)
                                {
                                    const size_t v206 = (static_cast<size_t>(v201) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v196].m_value]));
                                    v207 = v206;
                                }
                                else
                                {
                                    v207 = 0;
                                }

                                v208 = v207;
                            }
                            else
                            {
                                v208 = 0;
                            }

                            const bool v209 = (0 < v208);
                            size_t v212;
                            if (v209)
                            {
                                v212 = v208;
                            }
                            else
                            {
                                v212 = v208;
                            }

                            v214 = v212;
                        }
                        else
                        {
                            v214 = 0;
                        }

                        v216 = v214;
                    }

                    v217 = v216;
                }

                struct loop_v218_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v218_Type loop_v218;
                loop_v218.m_rhythmSlot = v114;
                loop_v218.m_motivePosition = static_cast<std::int64_t>(0LL);
                loop_v218.m_noteIndex = static_cast<std::int64_t>(0LL);
                for (std::size_t v219 = 0; v219 < 15; ++v219)
                {
                    const size_t v220 = (static_cast<size_t>(15) - static_cast<size_t>(v219));
                    const bool v221 = (v220 < v217);
                    size_t v380;
                    std::int64_t v381;
                    std::int64_t v382;
                    if (v221)
                    {
                        const std::int64_t v222 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
                        const std::int64_t v223 = static_cast<std::int64_t>(v220);
                        const size_t v224 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                        std::int64_t v243;
                        if (input.m_config.m_arp.m_clock[v224].m_present)
                        {
                            const std::int64_t v225 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v224].m_value]);
                            const std::int64_t v226 = CodegenInteger::FloorDiv(input.m_tick, v225);
                            const size_t v227 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                            bool v228;
                            size_t v229;
                            if (input.m_config.m_arp.m_reset[v227].m_present)
                            {
                                v228 = true;
                                v229 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v227].m_value];
                            }
                            else
                            {
                                v228 = false;
                                v229 = size_t{};
                            }

                            size_t v236;
                            if (v228)
                            {
                                const size_t v230 = (static_cast<size_t>(v229) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v224].m_value]));
                                const bool v231 = (v230 == 0);
                                bool v232;
                                if (v231)
                                {
                                    v232 = true;
                                }
                                else
                                {
                                    v232 = false;
                                }

                                const bool v233 = (v232 == true);
                                size_t v235;
                                if (v233)
                                {
                                    const size_t v234 = (static_cast<size_t>(v229) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v224].m_value]));
                                    v235 = v234;
                                }
                                else
                                {
                                    v235 = 0;
                                }

                                v236 = v235;
                            }
                            else
                            {
                                v236 = 0;
                            }

                            const bool v237 = (0 < v236);
                            std::int64_t v241;
                            if (v237)
                            {
                                const std::int64_t v238 = static_cast<std::int64_t>(v236);
                                const std::int64_t v239 = CodegenInteger::FloorMod(v226, v238);
                                v241 = v239;
                            }
                            else
                            {
                                v241 = v226;
                            }

                            v243 = v241;
                        }
                        else
                        {
                            v243 = static_cast<std::int64_t>(0LL);
                        }

                        const std::int64_t v244 = (static_cast<std::int64_t>(v243) - static_cast<std::int64_t>(v223));
                        const size_t v245 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                        size_t v263;
                        if (input.m_config.m_arp.m_clock[v245].m_present)
                        {
                            const size_t v248 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                            bool v249;
                            size_t v250;
                            if (input.m_config.m_arp.m_reset[v248].m_present)
                            {
                                v249 = true;
                                v250 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v248].m_value];
                            }
                            else
                            {
                                v249 = false;
                                v250 = size_t{};
                            }

                            size_t v257;
                            if (v249)
                            {
                                const size_t v251 = (static_cast<size_t>(v250) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v245].m_value]));
                                const bool v252 = (v251 == 0);
                                bool v253;
                                if (v252)
                                {
                                    v253 = true;
                                }
                                else
                                {
                                    v253 = false;
                                }

                                const bool v254 = (v253 == true);
                                size_t v256;
                                if (v254)
                                {
                                    const size_t v255 = (static_cast<size_t>(v250) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v245].m_value]));
                                    v256 = v255;
                                }
                                else
                                {
                                    v256 = 0;
                                }

                                v257 = v256;
                            }
                            else
                            {
                                v257 = 0;
                            }

                            const bool v258 = (0 < v257);
                            size_t v261;
                            if (v258)
                            {
                                v261 = v257;
                            }
                            else
                            {
                                v261 = v257;
                            }

                            v263 = v261;
                        }
                        else
                        {
                            v263 = 0;
                        }

                        const bool v265 = (0 < v263);
                        std::int64_t v290;
                        if (v265)
                        {
                            const bool v266 = (v244 < static_cast<std::int64_t>(0LL));
                            std::int64_t v289;
                            if (v266)
                            {
                                const size_t v267 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                                size_t v285;
                                if (input.m_config.m_arp.m_clock[v267].m_present)
                                {
                                    const size_t v270 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                                    bool v271;
                                    size_t v272;
                                    if (input.m_config.m_arp.m_reset[v270].m_present)
                                    {
                                        v271 = true;
                                        v272 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v270].m_value];
                                    }
                                    else
                                    {
                                        v271 = false;
                                        v272 = size_t{};
                                    }

                                    size_t v279;
                                    if (v271)
                                    {
                                        const size_t v273 = (static_cast<size_t>(v272) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v267].m_value]));
                                        const bool v274 = (v273 == 0);
                                        bool v275;
                                        if (v274)
                                        {
                                            v275 = true;
                                        }
                                        else
                                        {
                                            v275 = false;
                                        }

                                        const bool v276 = (v275 == true);
                                        size_t v278;
                                        if (v276)
                                        {
                                            const size_t v277 = (static_cast<size_t>(v272) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v267].m_value]));
                                            v278 = v277;
                                        }
                                        else
                                        {
                                            v278 = 0;
                                        }

                                        v279 = v278;
                                    }
                                    else
                                    {
                                        v279 = 0;
                                    }

                                    const bool v280 = (0 < v279);
                                    size_t v283;
                                    if (v280)
                                    {
                                        v283 = v279;
                                    }
                                    else
                                    {
                                        v283 = v279;
                                    }

                                    v285 = v283;
                                }
                                else
                                {
                                    v285 = 0;
                                }

                                const std::int64_t v287 = static_cast<std::int64_t>(v285);
                                const std::int64_t v288 = (static_cast<std::int64_t>(v244) + static_cast<std::int64_t>(v287));
                                v289 = v288;
                            }
                            else
                            {
                                v289 = v244;
                            }

                            v290 = v289;
                        }
                        else
                        {
                            v290 = v244;
                        }

                        const std::int64_t v291 = CodegenInteger::FloorMod(v290, v222);
                        const size_t v292 = static_cast<size_t>(v291);
                        const std::int64_t v293 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
                        const std::int64_t v294 = static_cast<std::int64_t>(v220);
                        const size_t v295 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                        std::int64_t v314;
                        if (input.m_config.m_arp.m_clock[v295].m_present)
                        {
                            const std::int64_t v296 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v295].m_value]);
                            const std::int64_t v297 = CodegenInteger::FloorDiv(input.m_tick, v296);
                            const size_t v298 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                            bool v299;
                            size_t v300;
                            if (input.m_config.m_arp.m_reset[v298].m_present)
                            {
                                v299 = true;
                                v300 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v298].m_value];
                            }
                            else
                            {
                                v299 = false;
                                v300 = size_t{};
                            }

                            size_t v307;
                            if (v299)
                            {
                                const size_t v301 = (static_cast<size_t>(v300) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v295].m_value]));
                                const bool v302 = (v301 == 0);
                                bool v303;
                                if (v302)
                                {
                                    v303 = true;
                                }
                                else
                                {
                                    v303 = false;
                                }

                                const bool v304 = (v303 == true);
                                size_t v306;
                                if (v304)
                                {
                                    const size_t v305 = (static_cast<size_t>(v300) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v295].m_value]));
                                    v306 = v305;
                                }
                                else
                                {
                                    v306 = 0;
                                }

                                v307 = v306;
                            }
                            else
                            {
                                v307 = 0;
                            }

                            const bool v308 = (0 < v307);
                            std::int64_t v312;
                            if (v308)
                            {
                                const std::int64_t v309 = static_cast<std::int64_t>(v307);
                                const std::int64_t v310 = CodegenInteger::FloorMod(v297, v309);
                                v312 = v310;
                            }
                            else
                            {
                                v312 = v297;
                            }

                            v314 = v312;
                        }
                        else
                        {
                            v314 = static_cast<std::int64_t>(0LL);
                        }

                        const std::int64_t v315 = (static_cast<std::int64_t>(v314) - static_cast<std::int64_t>(v294));
                        const size_t v316 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                        size_t v334;
                        if (input.m_config.m_arp.m_clock[v316].m_present)
                        {
                            const size_t v319 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                            bool v320;
                            size_t v321;
                            if (input.m_config.m_arp.m_reset[v319].m_present)
                            {
                                v320 = true;
                                v321 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v319].m_value];
                            }
                            else
                            {
                                v320 = false;
                                v321 = size_t{};
                            }

                            size_t v328;
                            if (v320)
                            {
                                const size_t v322 = (static_cast<size_t>(v321) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v316].m_value]));
                                const bool v323 = (v322 == 0);
                                bool v324;
                                if (v323)
                                {
                                    v324 = true;
                                }
                                else
                                {
                                    v324 = false;
                                }

                                const bool v325 = (v324 == true);
                                size_t v327;
                                if (v325)
                                {
                                    const size_t v326 = (static_cast<size_t>(v321) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v316].m_value]));
                                    v327 = v326;
                                }
                                else
                                {
                                    v327 = 0;
                                }

                                v328 = v327;
                            }
                            else
                            {
                                v328 = 0;
                            }

                            const bool v329 = (0 < v328);
                            size_t v332;
                            if (v329)
                            {
                                v332 = v328;
                            }
                            else
                            {
                                v332 = v328;
                            }

                            v334 = v332;
                        }
                        else
                        {
                            v334 = 0;
                        }

                        const bool v336 = (0 < v334);
                        std::int64_t v361;
                        if (v336)
                        {
                            const bool v337 = (v315 < static_cast<std::int64_t>(0LL));
                            std::int64_t v360;
                            if (v337)
                            {
                                const size_t v338 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                                size_t v356;
                                if (input.m_config.m_arp.m_clock[v338].m_present)
                                {
                                    const size_t v341 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                                    bool v342;
                                    size_t v343;
                                    if (input.m_config.m_arp.m_reset[v341].m_present)
                                    {
                                        v342 = true;
                                        v343 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v341].m_value];
                                    }
                                    else
                                    {
                                        v342 = false;
                                        v343 = size_t{};
                                    }

                                    size_t v350;
                                    if (v342)
                                    {
                                        const size_t v344 = (static_cast<size_t>(v343) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v338].m_value]));
                                        const bool v345 = (v344 == 0);
                                        bool v346;
                                        if (v345)
                                        {
                                            v346 = true;
                                        }
                                        else
                                        {
                                            v346 = false;
                                        }

                                        const bool v347 = (v346 == true);
                                        size_t v349;
                                        if (v347)
                                        {
                                            const size_t v348 = (static_cast<size_t>(v343) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v338].m_value]));
                                            v349 = v348;
                                        }
                                        else
                                        {
                                            v349 = 0;
                                        }

                                        v350 = v349;
                                    }
                                    else
                                    {
                                        v350 = 0;
                                    }

                                    const bool v351 = (0 < v350);
                                    size_t v354;
                                    if (v351)
                                    {
                                        v354 = v350;
                                    }
                                    else
                                    {
                                        v354 = v350;
                                    }

                                    v356 = v354;
                                }
                                else
                                {
                                    v356 = 0;
                                }

                                const std::int64_t v358 = static_cast<std::int64_t>(v356);
                                const std::int64_t v359 = (static_cast<std::int64_t>(v315) + static_cast<std::int64_t>(v358));
                                v360 = v359;
                            }
                            else
                            {
                                v360 = v315;
                            }

                            v361 = v360;
                        }
                        else
                        {
                            v361 = v315;
                        }

                        const std::int64_t v362 = CodegenInteger::FloorDiv(v361, v293);
                        [[maybe_unused]] unsigned char loop_v363;
                        loop_v363 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v364 = 0; v364 < 8; ++v364)
                        {
                            const bool v365 = (v364 <= v292);
                            bool v366;
                            if (v365)
                            {
                                v366 = true;
                            }
                            else
                            {
                                v366 = false;
                            }

                            bool v367;
                            if (v366)
                            {
                                v367 = ((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v364) & 1u) != 0);
                            }
                            else
                            {
                                v367 = false;
                            }

                            const bool v368 = (v367 == true);
                            unsigned char v372;
                            if (v368)
                            {
                                const size_t v369 = static_cast<size_t>(loop_v363);
                                const size_t v370 = (static_cast<size_t>(v369) + static_cast<size_t>(1));
                                const unsigned char v371 = static_cast<unsigned char>((static_cast<unsigned long long>(v370)) & 127ULL);
                                v372 = v371;
                            }
                            else
                            {
                                v372 = loop_v363;
                            }

                            loop_v363 = v372;
                        }

                        const size_t v373 = static_cast<size_t>(loop_v363);
                        const std::int64_t v374 = static_cast<std::int64_t>(v373);
                        const std::int64_t v375 = (static_cast<std::int64_t>(v374) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const bool v376 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v292) & 1u) != 0) == true);
                        size_t v377;
                        std::int64_t v378;
                        std::int64_t v379;
                        if (v376)
                        {
                            v377 = v292;
                            v378 = v362;
                            v379 = v375;
                        }
                        else
                        {
                            v377 = loop_v218.m_rhythmSlot;
                            v378 = loop_v218.m_motivePosition;
                            v379 = loop_v218.m_noteIndex;
                        }

                        v380 = v377;
                        v381 = v378;
                        v382 = v379;
                    }
                    else
                    {
                        v380 = loop_v218.m_rhythmSlot;
                        v381 = loop_v218.m_motivePosition;
                        v382 = loop_v218.m_noteIndex;
                    }

                    loop_v218.m_rhythmSlot = v380;
                    loop_v218.m_motivePosition = v381;
                    loop_v218.m_noteIndex = v382;
                }

                v384 = loop_v218.m_motivePosition;
                v385 = loop_v218.m_noteIndex;
            }

            const bool v386 = (input.m_config.m_arp.m_settings[input.m_voice].m_cycle == true);
            double v468;
            if (v386)
            {
                [[maybe_unused]] unsigned char loop_v387;
                loop_v387 = static_cast<unsigned char>(0ULL);
                for (std::size_t v388 = 0; v388 < 8; ++v388)
                {
                    const bool v389 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v388) & 1u) != 0) == true);
                    unsigned char v393;
                    if (v389)
                    {
                        const size_t v390 = static_cast<size_t>(loop_v387);
                        const size_t v391 = (static_cast<size_t>(v390) + static_cast<size_t>(1));
                        const unsigned char v392 = static_cast<unsigned char>((static_cast<unsigned long long>(v391)) & 127ULL);
                        v393 = v392;
                    }
                    else
                    {
                        v393 = loop_v387;
                    }

                    loop_v387 = v393;
                }

                const size_t v394 = static_cast<size_t>(loop_v387);
                const bool v395 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v398;
                if (v395)
                {
                    const std::int64_t v396 = static_cast<std::int64_t>(v394);
                    const std::int64_t v397 = (static_cast<std::int64_t>(v396) - static_cast<std::int64_t>(v385));
                    v398 = v397;
                }
                else
                {
                    v398 = v385;
                }

                const double v399 = static_cast<double>(v398);
                const double v400 = (v399 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v401 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v400);
                const double v402 = static_cast<double>(v384);
                const double v403 = (v402 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v404 = (v401 + v403);
                [[maybe_unused]] unsigned char loop_v405;
                loop_v405 = static_cast<unsigned char>(0ULL);
                for (std::size_t v406 = 0; v406 < 8; ++v406)
                {
                    const bool v407 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v406) & 1u) != 0) == true);
                    unsigned char v411;
                    if (v407)
                    {
                        const size_t v408 = static_cast<size_t>(loop_v405);
                        const size_t v409 = (static_cast<size_t>(v408) + static_cast<size_t>(1));
                        const unsigned char v410 = static_cast<unsigned char>((static_cast<unsigned long long>(v409)) & 127ULL);
                        v411 = v410;
                    }
                    else
                    {
                        v411 = loop_v405;
                    }

                    loop_v405 = v411;
                }

                const size_t v412 = static_cast<size_t>(loop_v405);
                const bool v413 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v416;
                if (v413)
                {
                    const std::int64_t v414 = static_cast<std::int64_t>(v412);
                    const std::int64_t v415 = (static_cast<std::int64_t>(v414) - static_cast<std::int64_t>(v385));
                    v416 = v415;
                }
                else
                {
                    v416 = v385;
                }

                const double v417 = static_cast<double>(v416);
                const double v418 = (v417 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v419 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v418);
                const double v420 = static_cast<double>(v384);
                const double v421 = (v420 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v422 = (v419 + v421);
                const double v423 = (v422 / 0x10000000000000p-51);
                const double v424 = std::floor(v423);
                const double v425 = (0x10000000000000p-51 * v424);
                const double v426 = (v404 - v425);
                const bool v427 = (1.0 < v426);
                double v429;
                if (v427)
                {
                    const double v428 = (0x10000000000000p-51 - v426);
                    v429 = v428;
                }
                else
                {
                    v429 = v426;
                }

                v468 = v429;
            }
            else
            {
                [[maybe_unused]] unsigned char loop_v430;
                loop_v430 = static_cast<unsigned char>(0ULL);
                for (std::size_t v431 = 0; v431 < 8; ++v431)
                {
                    const bool v432 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v431) & 1u) != 0) == true);
                    unsigned char v436;
                    if (v432)
                    {
                        const size_t v433 = static_cast<size_t>(loop_v430);
                        const size_t v434 = (static_cast<size_t>(v433) + static_cast<size_t>(1));
                        const unsigned char v435 = static_cast<unsigned char>((static_cast<unsigned long long>(v434)) & 127ULL);
                        v436 = v435;
                    }
                    else
                    {
                        v436 = loop_v430;
                    }

                    loop_v430 = v436;
                }

                const size_t v437 = static_cast<size_t>(loop_v430);
                const bool v438 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v441;
                if (v438)
                {
                    const std::int64_t v439 = static_cast<std::int64_t>(v437);
                    const std::int64_t v440 = (static_cast<std::int64_t>(v439) - static_cast<std::int64_t>(v385));
                    v441 = v440;
                }
                else
                {
                    v441 = v385;
                }

                const double v442 = static_cast<double>(v441);
                const double v443 = (v442 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v444 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v443);
                const double v445 = static_cast<double>(v384);
                const double v446 = (v445 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v447 = (v444 + v446);
                [[maybe_unused]] unsigned char loop_v448;
                loop_v448 = static_cast<unsigned char>(0ULL);
                for (std::size_t v449 = 0; v449 < 8; ++v449)
                {
                    const bool v450 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v449) & 1u) != 0) == true);
                    unsigned char v454;
                    if (v450)
                    {
                        const size_t v451 = static_cast<size_t>(loop_v448);
                        const size_t v452 = (static_cast<size_t>(v451) + static_cast<size_t>(1));
                        const unsigned char v453 = static_cast<unsigned char>((static_cast<unsigned long long>(v452)) & 127ULL);
                        v454 = v453;
                    }
                    else
                    {
                        v454 = loop_v448;
                    }

                    loop_v448 = v454;
                }

                const size_t v455 = static_cast<size_t>(loop_v448);
                const bool v456 = (input.m_config.m_arp.m_settings[input.m_voice].m_retro == true);
                std::int64_t v459;
                if (v456)
                {
                    const std::int64_t v457 = static_cast<std::int64_t>(v455);
                    const std::int64_t v458 = (static_cast<std::int64_t>(v457) - static_cast<std::int64_t>(v385));
                    v459 = v458;
                }
                else
                {
                    v459 = v385;
                }

                const double v460 = static_cast<double>(v459);
                const double v461 = (v460 * input.m_config.m_arp.m_settings[input.m_voice].m_interval);
                const double v462 = (input.m_config.m_arp.m_settings[input.m_voice].m_offset + v461);
                const double v463 = static_cast<double>(v384);
                const double v464 = (v463 * input.m_config.m_arp.m_settings[input.m_voice].m_pageInterval);
                const double v465 = (v462 + v464);
                const double v466 = std::floor(v465);
                const double v467 = (v447 - v466);
                v468 = v467;
            }

            const bool v469 = (input.m_config.m_arp.m_settings[input.m_voice].m_invert == true);
            double v471;
            if (v469)
            {
                const double v470 = (1.0 - v468);
                v471 = v470;
            }
            else
            {
                v471 = v468;
            }

            const double v472 = (input.m_config.m_arp.m_settings[input.m_voice].m_max - input.m_config.m_arp.m_settings[input.m_voice].m_min);
            const double v473 = (v471 * v472);
            const double v474 = (input.m_config.m_arp.m_settings[input.m_voice].m_min + v473);
            v475 = v474;
        }

        [[maybe_unused]] unsigned char loop_v476;
        loop_v476 = static_cast<unsigned char>(0ULL);
        for (std::size_t v477 = 0; v477 < 6; ++v477)
        {
            const std::int64_t v478 = static_cast<std::int64_t>(input.m_config.m_time.m_period[v477]);
            const std::int64_t v479 = CodegenInteger::FloorDiv(input.m_tick, v478);
            bool v480;
            size_t v481;
            if (input.m_config.m_time.m_rhythm[v477].m_reset.m_present)
            {
                v480 = true;
                v481 = input.m_config.m_time.m_period[input.m_config.m_time.m_rhythm[v477].m_reset.m_value];
            }
            else
            {
                v480 = false;
                v481 = size_t{};
            }

            size_t v488;
            if (v480)
            {
                const size_t v482 = (static_cast<size_t>(v481) % static_cast<size_t>(input.m_config.m_time.m_period[v477]));
                const bool v483 = (v482 == 0);
                bool v484;
                if (v483)
                {
                    v484 = true;
                }
                else
                {
                    v484 = false;
                }

                const bool v485 = (v484 == true);
                size_t v487;
                if (v485)
                {
                    const size_t v486 = (static_cast<size_t>(v481) / static_cast<size_t>(input.m_config.m_time.m_period[v477]));
                    v487 = v486;
                }
                else
                {
                    v487 = 0;
                }

                v488 = v487;
            }
            else
            {
                v488 = 0;
            }

            const bool v489 = (0 < v488);
            std::int64_t v493;
            if (v489)
            {
                const std::int64_t v490 = static_cast<std::int64_t>(v488);
                const std::int64_t v491 = CodegenInteger::FloorMod(v479, v490);
                v493 = v491;
            }
            else
            {
                v493 = v479;
            }

            const std::int64_t v494 = static_cast<std::int64_t>(input.m_config.m_time.m_rhythm[v477].m_gates.m_size);
            const std::int64_t v495 = CodegenInteger::FloorMod(v493, v494);
            const size_t v496 = static_cast<size_t>(v495);
            const bool v497 = (((((input.m_config.m_time.m_rhythm[v477].m_gates.m_gate) >> v496) & 1u) != 0) == true);
            unsigned char v500;
            if (v497)
            {
                const unsigned char v498 = static_cast<unsigned char>((v477 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v477 : 0ULL) & 63ULL);
                const unsigned char v499 = (loop_v476 | v498);
                v500 = v499;
            }
            else
            {
                v500 = loop_v476;
            }

            loop_v476 = v500;
        }

        const size_t v501 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
        size_t v519;
        std::int64_t v520;
        if (input.m_config.m_arp.m_clock[v501].m_present)
        {
            const std::int64_t v502 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v501].m_value]);
            const std::int64_t v503 = CodegenInteger::FloorDiv(input.m_tick, v502);
            const size_t v504 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
            bool v505;
            size_t v506;
            if (input.m_config.m_arp.m_reset[v504].m_present)
            {
                v505 = true;
                v506 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v504].m_value];
            }
            else
            {
                v505 = false;
                v506 = size_t{};
            }

            size_t v513;
            if (v505)
            {
                const size_t v507 = (static_cast<size_t>(v506) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v501].m_value]));
                const bool v508 = (v507 == 0);
                bool v509;
                if (v508)
                {
                    v509 = true;
                }
                else
                {
                    v509 = false;
                }

                const bool v510 = (v509 == true);
                size_t v512;
                if (v510)
                {
                    const size_t v511 = (static_cast<size_t>(v506) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v501].m_value]));
                    v512 = v511;
                }
                else
                {
                    v512 = 0;
                }

                v513 = v512;
            }
            else
            {
                v513 = 0;
            }

            const bool v514 = (0 < v513);
            size_t v517;
            std::int64_t v518;
            if (v514)
            {
                const std::int64_t v515 = static_cast<std::int64_t>(v513);
                const std::int64_t v516 = CodegenInteger::FloorMod(v503, v515);
                v517 = v513;
                v518 = v516;
            }
            else
            {
                v517 = v513;
                v518 = v503;
            }

            v519 = v517;
            v520 = v518;
        }
        else
        {
            v519 = 0;
            v520 = static_cast<std::int64_t>(0LL);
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
                const size_t v527 = (static_cast<size_t>(v526) % static_cast<size_t>(input.m_config.m_time.m_period[v522]));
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
                    const size_t v531 = (static_cast<size_t>(v526) / static_cast<size_t>(input.m_config.m_time.m_period[v522]));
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
                const std::int64_t v536 = CodegenInteger::FloorMod(v524, v535);
                v538 = v536;
            }
            else
            {
                v538 = v524;
            }

            const std::int64_t v539 = static_cast<std::int64_t>(input.m_config.m_time.m_rhythm[v522].m_gates.m_size);
            const std::int64_t v540 = CodegenInteger::FloorMod(v538, v539);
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

        [[maybe_unused]] const auto v546 = SelectNonagonPitch::EvaluateFields(input.m_config.m_harmonic, input.m_voice, loop_v521, v475);
        const size_t v547 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
        const bool v548 = !input.m_config.m_arp.m_clock[v547].m_present;
        const bool v549 = (v548 == true);
        std::int64_t v659;
        std::int64_t v660;
        if (v549)
        {
            v659 = static_cast<std::int64_t>(0LL);
            v660 = static_cast<std::int64_t>(0LL);
        }
        else
        {
            const std::int64_t v550 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
            const std::int64_t v551 = CodegenInteger::FloorMod(v520, v550);
            const size_t v552 = static_cast<size_t>(v551);
            const std::int64_t v553 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
            const std::int64_t v554 = CodegenInteger::FloorDiv(v520, v553);
            [[maybe_unused]] unsigned char loop_v555;
            loop_v555 = static_cast<unsigned char>(0ULL);
            for (std::size_t v556 = 0; v556 < 8; ++v556)
            {
                const bool v557 = (v556 <= v552);
                bool v558;
                if (v557)
                {
                    v558 = true;
                }
                else
                {
                    v558 = false;
                }

                bool v559;
                if (v558)
                {
                    v559 = ((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v556) & 1u) != 0);
                }
                else
                {
                    v559 = false;
                }

                const bool v560 = (v559 == true);
                unsigned char v564;
                if (v560)
                {
                    const size_t v561 = static_cast<size_t>(loop_v555);
                    const size_t v562 = (static_cast<size_t>(v561) + static_cast<size_t>(1));
                    const unsigned char v563 = static_cast<unsigned char>((static_cast<unsigned long long>(v562)) & 127ULL);
                    v564 = v563;
                }
                else
                {
                    v564 = loop_v555;
                }

                loop_v555 = v564;
            }

            const bool v568 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v552) & 1u) != 0) == true);
            size_t v621;
            std::int64_t v622;
            if (v568)
            {
                v621 = v552;
                v622 = v554;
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

                struct loop_v576_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v576_Type loop_v576;
                loop_v576.m_rhythmSlot = v552;
                loop_v576.m_motivePosition = static_cast<std::int64_t>(0LL);
                loop_v576.m_noteIndex = static_cast<std::int64_t>(0LL);
                for (std::size_t v577 = 0; v577 < 15; ++v577)
                {
                    const size_t v578 = (static_cast<size_t>(15) - static_cast<size_t>(v577));
                    const bool v579 = (v578 < v575);
                    size_t v618;
                    std::int64_t v619;
                    std::int64_t v620;
                    if (v579)
                    {
                        const std::int64_t v580 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
                        const std::int64_t v581 = static_cast<std::int64_t>(v578);
                        const std::int64_t v582 = (static_cast<std::int64_t>(v520) - static_cast<std::int64_t>(v581));
                        const bool v583 = (0 < v519);
                        std::int64_t v588;
                        if (v583)
                        {
                            const bool v584 = (v582 < static_cast<std::int64_t>(0LL));
                            std::int64_t v587;
                            if (v584)
                            {
                                const std::int64_t v585 = static_cast<std::int64_t>(v519);
                                const std::int64_t v586 = (static_cast<std::int64_t>(v582) + static_cast<std::int64_t>(v585));
                                v587 = v586;
                            }
                            else
                            {
                                v587 = v582;
                            }

                            v588 = v587;
                        }
                        else
                        {
                            v588 = v582;
                        }

                        const std::int64_t v589 = CodegenInteger::FloorMod(v588, v580);
                        const size_t v590 = static_cast<size_t>(v589);
                        const std::int64_t v591 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
                        const std::int64_t v592 = static_cast<std::int64_t>(v578);
                        const std::int64_t v593 = (static_cast<std::int64_t>(v520) - static_cast<std::int64_t>(v592));
                        const bool v594 = (0 < v519);
                        std::int64_t v599;
                        if (v594)
                        {
                            const bool v595 = (v593 < static_cast<std::int64_t>(0LL));
                            std::int64_t v598;
                            if (v595)
                            {
                                const std::int64_t v596 = static_cast<std::int64_t>(v519);
                                const std::int64_t v597 = (static_cast<std::int64_t>(v593) + static_cast<std::int64_t>(v596));
                                v598 = v597;
                            }
                            else
                            {
                                v598 = v593;
                            }

                            v599 = v598;
                        }
                        else
                        {
                            v599 = v593;
                        }

                        const std::int64_t v600 = CodegenInteger::FloorDiv(v599, v591);
                        [[maybe_unused]] unsigned char loop_v601;
                        loop_v601 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v602 = 0; v602 < 8; ++v602)
                        {
                            const bool v603 = (v602 <= v590);
                            bool v604;
                            if (v603)
                            {
                                v604 = true;
                            }
                            else
                            {
                                v604 = false;
                            }

                            bool v605;
                            if (v604)
                            {
                                v605 = ((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v602) & 1u) != 0);
                            }
                            else
                            {
                                v605 = false;
                            }

                            const bool v606 = (v605 == true);
                            unsigned char v610;
                            if (v606)
                            {
                                const size_t v607 = static_cast<size_t>(loop_v601);
                                const size_t v608 = (static_cast<size_t>(v607) + static_cast<size_t>(1));
                                const unsigned char v609 = static_cast<unsigned char>((static_cast<unsigned long long>(v608)) & 127ULL);
                                v610 = v609;
                            }
                            else
                            {
                                v610 = loop_v601;
                            }

                            loop_v601 = v610;
                        }

                        const size_t v611 = static_cast<size_t>(loop_v601);
                        const std::int64_t v612 = static_cast<std::int64_t>(v611);
                        const std::int64_t v613 = (static_cast<std::int64_t>(v612) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const bool v614 = (((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v590) & 1u) != 0) == true);
                        size_t v615;
                        std::int64_t v616;
                        std::int64_t v617;
                        if (v614)
                        {
                            v615 = v590;
                            v616 = v600;
                            v617 = v613;
                        }
                        else
                        {
                            v615 = loop_v576.m_rhythmSlot;
                            v616 = loop_v576.m_motivePosition;
                            v617 = loop_v576.m_noteIndex;
                        }

                        v618 = v615;
                        v619 = v616;
                        v620 = v617;
                    }
                    else
                    {
                        v618 = loop_v576.m_rhythmSlot;
                        v619 = loop_v576.m_motivePosition;
                        v620 = loop_v576.m_noteIndex;
                    }

                    loop_v576.m_rhythmSlot = v618;
                    loop_v576.m_motivePosition = v619;
                    loop_v576.m_noteIndex = v620;
                }

                v621 = loop_v576.m_rhythmSlot;
                v622 = loop_v576.m_motivePosition;
            }

            const size_t v624 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
            std::int64_t v658;
            if (input.m_config.m_arp.m_reset[v624].m_present)
            {
                const bool v625 = (0 < v519);
                std::int64_t v657;
                if (v625)
                {
                    const std::int64_t v626 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v624].m_value]);
                    const std::int64_t v627 = CodegenInteger::FloorDiv(input.m_tick, v626);
                    const std::int64_t v628 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
                    const std::int64_t v629 = CodegenInteger::FloorMod(v520, v628);
                    const size_t v630 = static_cast<size_t>(v629);
                    const std::int64_t v631 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_size);
                    const std::int64_t v632 = CodegenInteger::FloorDiv(v520, v631);
                    [[maybe_unused]] unsigned char loop_v633;
                    loop_v633 = static_cast<unsigned char>(0ULL);
                    for (std::size_t v634 = 0; v634 < 8; ++v634)
                    {
                        const bool v635 = (v634 <= v630);
                        bool v636;
                        if (v635)
                        {
                            v636 = true;
                        }
                        else
                        {
                            v636 = false;
                        }

                        bool v637;
                        if (v636)
                        {
                            v637 = ((((input.m_config.m_arp.m_settings[input.m_voice].m_rhythm.m_gate) >> v634) & 1u) != 0);
                        }
                        else
                        {
                            v637 = false;
                        }

                        const bool v638 = (v637 == true);
                        unsigned char v642;
                        if (v638)
                        {
                            const size_t v639 = static_cast<size_t>(loop_v633);
                            const size_t v640 = (static_cast<size_t>(v639) + static_cast<size_t>(1));
                            const unsigned char v641 = static_cast<unsigned char>((static_cast<unsigned long long>(v640)) & 127ULL);
                            v642 = v641;
                        }
                        else
                        {
                            v642 = loop_v633;
                        }

                        loop_v633 = v642;
                    }

                    const bool v646 = (v632 < v622);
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
                        const bool v648 = (v622 == v632);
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
                            const bool v650 = (v630 < v621);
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
                    std::int64_t v656;
                    if (v654)
                    {
                        const std::int64_t v655 = (static_cast<std::int64_t>(v627) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        v656 = v655;
                    }
                    else
                    {
                        v656 = v627;
                    }

                    v657 = v656;
                }
                else
                {
                    v657 = static_cast<std::int64_t>(0LL);
                }

                v658 = v657;
            }
            else
            {
                v658 = static_cast<std::int64_t>(0LL);
            }

            v659 = v658;
            v660 = v622;
        }

        Output output;
        output.m_time.m_tick = input.m_tick;
        output.m_time.m_timeSlice = loop_v476;
        output.m_time.m_clock.m_reset = v519;
        output.m_time.m_clock.m_position = v520;
        output.m_choice = v475;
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
        output.m_motive.m_fst = v659;
        output.m_motive.m_snd = v660;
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
