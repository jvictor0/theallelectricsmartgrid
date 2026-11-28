#pragma once

// Generated from Nonagon.Runtime.selectPitch. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct SelectNonagonPitch
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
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
        } m_sheaf;

        size_t m_voice;
        unsigned char m_slice;
        double m_choice;
    };

    struct Output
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

    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        const unsigned char v0 = (input.m_sheaf.m_chooser[input.m_voice].m_lens & input.m_slice);
        const size_t v1 = static_cast<size_t>(v0);
        const size_t v2 = static_cast<size_t>(v0);
        const size_t v3 = static_cast<size_t>(v0);
        const std::int64_t v4 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v3])));
        const size_t v5 = static_cast<size_t>(v0);
        std::int64_t v536;
        double v537;
        if (input.m_sheaf.m_chooser[input.m_voice].m_baseStrategy == 0u)
        {
            v536 = static_cast<std::int64_t>(0LL);
            v537 = 0.0;
        }
        else
        {
            std::int64_t v526;
            double v527;
            if (input.m_sheaf.m_chooser[input.m_voice].m_baseStrategy == 1u)
            {
                struct loop_v12_Type
                {
                    unsigned char m_fst;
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

                    } m_snd;

                };

                [[maybe_unused]] loop_v12_Type loop_v12;
                loop_v12.m_fst = static_cast<unsigned char>(0ULL);
                loop_v12.m_snd.m_selectedSection.m_high[0] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v1]))[0];
                loop_v12.m_snd.m_selectedSection.m_high[1] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v1]))[1];
                loop_v12.m_snd.m_selectedSection.m_high[2] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v1]))[2];
                loop_v12.m_snd.m_selectedSection.m_total[0] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v1]))[0];
                loop_v12.m_snd.m_selectedSection.m_total[1] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v1]))[1];
                loop_v12.m_snd.m_selectedSection.m_total[2] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v1]))[2];
                loop_v12.m_snd.m_value.m_fraction.m_numerator = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v2])));
                loop_v12.m_snd.m_value.m_fraction.m_denominator = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v2])));
                loop_v12.m_snd.m_value.m_octave = v4;
                loop_v12.m_snd.m_value.m_fractionOctaves = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v5]));
                for (std::size_t v13 = 0; v13 < 64; ++v13)
                {
                    const size_t v14 = static_cast<size_t>(loop_v12.m_fst);
                    const size_t v15 = static_cast<size_t>(input.m_sheaf.m_chooser[input.m_voice].m_lens);
                    const size_t v16 = (static_cast<size_t>(v15) + static_cast<size_t>(1));
                    const size_t v17 = (static_cast<size_t>(v14) + static_cast<size_t>(v16));
                    const unsigned char v18 = static_cast<unsigned char>((static_cast<unsigned long long>(v17)) & 63ULL);
                    const unsigned char v19 = static_cast<unsigned char>((~static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens)) & 63ULL);
                    const unsigned char v20 = (v18 & v19);
                    const size_t v21 = static_cast<size_t>(v20);
                    const bool v22 = (v21 == 0);
                    bool v23;
                    if (v22)
                    {
                        v23 = true;
                    }
                    else
                    {
                        v23 = false;
                    }

                    const bool v24 = (v23 == true);
                    bool v53;
                    unsigned char v54;
                    std::uint8_t v55;
                    std::uint8_t v56;
                    std::uint8_t v57;
                    std::uint8_t v58;
                    std::uint8_t v59;
                    std::uint8_t v60;
                    size_t v61;
                    size_t v62;
                    std::int64_t v63;
                    double v64;
                    if (v24)
                    {
                        v53 = true;
                        v54 = loop_v12.m_fst;
                        v55 = loop_v12.m_snd.m_selectedSection.m_high[0];
                        v56 = loop_v12.m_snd.m_selectedSection.m_high[1];
                        v57 = loop_v12.m_snd.m_selectedSection.m_high[2];
                        v58 = loop_v12.m_snd.m_selectedSection.m_total[0];
                        v59 = loop_v12.m_snd.m_selectedSection.m_total[1];
                        v60 = loop_v12.m_snd.m_selectedSection.m_total[2];
                        v61 = loop_v12.m_snd.m_value.m_fraction.m_numerator;
                        v62 = loop_v12.m_snd.m_value.m_fraction.m_denominator;
                        v63 = loop_v12.m_snd.m_value.m_octave;
                        v64 = loop_v12.m_snd.m_value.m_fractionOctaves;
                    }
                    else
                    {
                        const unsigned char v25 = (v0 | v20);
                        const size_t v26 = static_cast<size_t>(v25);
                        const unsigned char v27 = (v0 | v20);
                        const size_t v28 = static_cast<size_t>(v27);
                        const unsigned char v29 = (v0 | v20);
                        const size_t v30 = static_cast<size_t>(v29);
                        const std::int64_t v31 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v30])));
                        const unsigned char v32 = (v0 | v20);
                        const size_t v33 = static_cast<size_t>(v32);
                        const bool v34 = (v31 == loop_v12.m_snd.m_value.m_octave);
                        bool v35;
                        if (v34)
                        {
                            v35 = true;
                        }
                        else
                        {
                            v35 = false;
                        }

                        bool v42;
                        if (v35)
                        {
                            const size_t v36 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v28])))) * static_cast<size_t>(loop_v12.m_snd.m_value.m_fraction.m_denominator));
                            const size_t v37 = (static_cast<size_t>(loop_v12.m_snd.m_value.m_fraction.m_numerator) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v28])))));
                            const bool v38 = (v36 < v37);
                            bool v39;
                            if (v38)
                            {
                                v39 = true;
                            }
                            else
                            {
                                v39 = false;
                            }

                            v42 = v39;
                        }
                        else
                        {
                            const bool v40 = (v31 < loop_v12.m_snd.m_value.m_octave);
                            bool v41;
                            if (v40)
                            {
                                v41 = true;
                            }
                            else
                            {
                                v41 = false;
                            }

                            v42 = v41;
                        }

                        std::uint8_t v43;
                        std::uint8_t v44;
                        std::uint8_t v45;
                        std::uint8_t v46;
                        std::uint8_t v47;
                        std::uint8_t v48;
                        size_t v49;
                        size_t v50;
                        std::int64_t v51;
                        double v52;
                        if (v42)
                        {
                            v43 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v26]))[0];
                            v44 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v26]))[1];
                            v45 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v26]))[2];
                            v46 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v26]))[0];
                            v47 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v26]))[1];
                            v48 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v26]))[2];
                            v49 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v28])));
                            v50 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v28])));
                            v51 = v31;
                            v52 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v33]));
                        }
                        else
                        {
                            v43 = loop_v12.m_snd.m_selectedSection.m_high[0];
                            v44 = loop_v12.m_snd.m_selectedSection.m_high[1];
                            v45 = loop_v12.m_snd.m_selectedSection.m_high[2];
                            v46 = loop_v12.m_snd.m_selectedSection.m_total[0];
                            v47 = loop_v12.m_snd.m_selectedSection.m_total[1];
                            v48 = loop_v12.m_snd.m_selectedSection.m_total[2];
                            v49 = loop_v12.m_snd.m_value.m_fraction.m_numerator;
                            v50 = loop_v12.m_snd.m_value.m_fraction.m_denominator;
                            v51 = loop_v12.m_snd.m_value.m_octave;
                            v52 = loop_v12.m_snd.m_value.m_fractionOctaves;
                        }

                        v53 = false;
                        v54 = v20;
                        v55 = v43;
                        v56 = v44;
                        v57 = v45;
                        v58 = v46;
                        v59 = v47;
                        v60 = v48;
                        v61 = v49;
                        v62 = v50;
                        v63 = v51;
                        v64 = v52;
                    }

                    loop_v12.m_fst = v54;
                    loop_v12.m_snd.m_selectedSection.m_high[0] = v55;
                    loop_v12.m_snd.m_selectedSection.m_high[1] = v56;
                    loop_v12.m_snd.m_selectedSection.m_high[2] = v57;
                    loop_v12.m_snd.m_selectedSection.m_total[0] = v58;
                    loop_v12.m_snd.m_selectedSection.m_total[1] = v59;
                    loop_v12.m_snd.m_selectedSection.m_total[2] = v60;
                    loop_v12.m_snd.m_value.m_fraction.m_numerator = v61;
                    loop_v12.m_snd.m_value.m_fraction.m_denominator = v62;
                    loop_v12.m_snd.m_value.m_octave = v63;
                    loop_v12.m_snd.m_value.m_fractionOctaves = v64;
                    if (v53)
                    {
                        break;
                    }
                }

                v526 = loop_v12.m_snd.m_value.m_octave;
                v527 = loop_v12.m_snd.m_value.m_fractionOctaves;
            }
            else
            {
                std::int64_t v516;
                double v517;
                if (input.m_sheaf.m_chooser[input.m_voice].m_baseStrategy == 2u)
                {
                    v516 = static_cast<std::int64_t>(0LL);
                    v517 = 0.0;
                }
                else
                {
                    std::int64_t v506;
                    double v507;
                    if (input.m_sheaf.m_chooser[input.m_voice].m_baseStrategy == 3u)
                    {
                        struct loop_v71_Type
                        {
                            unsigned char m_fst;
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

                            } m_snd;

                        };

                        [[maybe_unused]] loop_v71_Type loop_v71;
                        loop_v71.m_fst = static_cast<unsigned char>(0ULL);
                        loop_v71.m_snd.m_selectedSection.m_high[0] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v1]))[0];
                        loop_v71.m_snd.m_selectedSection.m_high[1] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v1]))[1];
                        loop_v71.m_snd.m_selectedSection.m_high[2] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v1]))[2];
                        loop_v71.m_snd.m_selectedSection.m_total[0] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v1]))[0];
                        loop_v71.m_snd.m_selectedSection.m_total[1] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v1]))[1];
                        loop_v71.m_snd.m_selectedSection.m_total[2] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v1]))[2];
                        loop_v71.m_snd.m_value.m_fraction.m_numerator = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v2])));
                        loop_v71.m_snd.m_value.m_fraction.m_denominator = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v2])));
                        loop_v71.m_snd.m_value.m_octave = v4;
                        loop_v71.m_snd.m_value.m_fractionOctaves = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v5]));
                        for (std::size_t v72 = 0; v72 < 64; ++v72)
                        {
                            const size_t v73 = static_cast<size_t>(loop_v71.m_fst);
                            const size_t v74 = static_cast<size_t>(input.m_sheaf.m_chooser[input.m_voice].m_lens);
                            const size_t v75 = (static_cast<size_t>(v74) + static_cast<size_t>(1));
                            const size_t v76 = (static_cast<size_t>(v73) + static_cast<size_t>(v75));
                            const unsigned char v77 = static_cast<unsigned char>((static_cast<unsigned long long>(v76)) & 63ULL);
                            const unsigned char v78 = static_cast<unsigned char>((~static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens)) & 63ULL);
                            const unsigned char v79 = (v77 & v78);
                            const size_t v80 = static_cast<size_t>(v79);
                            const bool v81 = (v80 == 0);
                            bool v82;
                            if (v81)
                            {
                                v82 = true;
                            }
                            else
                            {
                                v82 = false;
                            }

                            const bool v83 = (v82 == true);
                            bool v216;
                            unsigned char v217;
                            std::uint8_t v218;
                            std::uint8_t v219;
                            std::uint8_t v220;
                            std::uint8_t v221;
                            std::uint8_t v222;
                            std::uint8_t v223;
                            size_t v224;
                            size_t v225;
                            std::int64_t v226;
                            double v227;
                            if (v83)
                            {
                                v216 = true;
                                v217 = loop_v71.m_fst;
                                v218 = loop_v71.m_snd.m_selectedSection.m_high[0];
                                v219 = loop_v71.m_snd.m_selectedSection.m_high[1];
                                v220 = loop_v71.m_snd.m_selectedSection.m_high[2];
                                v221 = loop_v71.m_snd.m_selectedSection.m_total[0];
                                v222 = loop_v71.m_snd.m_selectedSection.m_total[1];
                                v223 = loop_v71.m_snd.m_selectedSection.m_total[2];
                                v224 = loop_v71.m_snd.m_value.m_fraction.m_numerator;
                                v225 = loop_v71.m_snd.m_value.m_fraction.m_denominator;
                                v226 = loop_v71.m_snd.m_value.m_octave;
                                v227 = loop_v71.m_snd.m_value.m_fractionOctaves;
                            }
                            else
                            {
                                const unsigned char v84 = (v0 | v79);
                                const size_t v85 = static_cast<size_t>(v84);
                                const std::int64_t v86 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v85])));
                                const double v87 = static_cast<double>(v86);
                                const unsigned char v88 = (v0 | v79);
                                const size_t v89 = static_cast<size_t>(v88);
                                const double v90 = (v87 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v89])));
                                const double v91 = (v90 - input.m_choice);
                                const bool v92 = (v91 < 0.0);
                                double v110;
                                if (v92)
                                {
                                    const unsigned char v93 = (v0 | v79);
                                    const size_t v94 = static_cast<size_t>(v93);
                                    const std::int64_t v95 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v94])));
                                    const double v96 = static_cast<double>(v95);
                                    const unsigned char v97 = (v0 | v79);
                                    const size_t v98 = static_cast<size_t>(v97);
                                    const double v99 = (v96 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v98])));
                                    const double v100 = (v99 - input.m_choice);
                                    const double v101 = (-v100);
                                    v110 = v101;
                                }
                                else
                                {
                                    const unsigned char v102 = (v0 | v79);
                                    const size_t v103 = static_cast<size_t>(v102);
                                    const std::int64_t v104 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v103])));
                                    const double v105 = static_cast<double>(v104);
                                    const unsigned char v106 = (v0 | v79);
                                    const size_t v107 = static_cast<size_t>(v106);
                                    const double v108 = (v105 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v107])));
                                    const double v109 = (v108 - input.m_choice);
                                    v110 = v109;
                                }

                                const double v111 = static_cast<double>(loop_v71.m_snd.m_value.m_octave);
                                const double v112 = (v111 + loop_v71.m_snd.m_value.m_fractionOctaves);
                                const double v113 = (v112 - input.m_choice);
                                const bool v114 = (v113 < 0.0);
                                double v122;
                                if (v114)
                                {
                                    const double v115 = static_cast<double>(loop_v71.m_snd.m_value.m_octave);
                                    const double v116 = (v115 + loop_v71.m_snd.m_value.m_fractionOctaves);
                                    const double v117 = (v116 - input.m_choice);
                                    const double v118 = (-v117);
                                    v122 = v118;
                                }
                                else
                                {
                                    const double v119 = static_cast<double>(loop_v71.m_snd.m_value.m_octave);
                                    const double v120 = (v119 + loop_v71.m_snd.m_value.m_fractionOctaves);
                                    const double v121 = (v120 - input.m_choice);
                                    v122 = v121;
                                }

                                const unsigned char v123 = (v0 | v79);
                                const size_t v124 = static_cast<size_t>(v123);
                                const std::int64_t v125 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v124])));
                                const bool v126 = (loop_v71.m_snd.m_value.m_octave == v125);
                                bool v127;
                                if (v126)
                                {
                                    v127 = true;
                                }
                                else
                                {
                                    v127 = false;
                                }

                                bool v141;
                                if (v127)
                                {
                                    const unsigned char v128 = (v0 | v79);
                                    const size_t v129 = static_cast<size_t>(v128);
                                    const size_t v130 = (static_cast<size_t>(loop_v71.m_snd.m_value.m_fraction.m_numerator) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v129])))));
                                    const unsigned char v131 = (v0 | v79);
                                    const size_t v132 = static_cast<size_t>(v131);
                                    const size_t v133 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v132])))) * static_cast<size_t>(loop_v71.m_snd.m_value.m_fraction.m_denominator));
                                    const bool v134 = (v130 < v133);
                                    bool v135;
                                    if (v134)
                                    {
                                        v135 = true;
                                    }
                                    else
                                    {
                                        v135 = false;
                                    }

                                    v141 = v135;
                                }
                                else
                                {
                                    const unsigned char v136 = (v0 | v79);
                                    const size_t v137 = static_cast<size_t>(v136);
                                    const std::int64_t v138 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v137])));
                                    const bool v139 = (loop_v71.m_snd.m_value.m_octave < v138);
                                    bool v140;
                                    if (v139)
                                    {
                                        v140 = true;
                                    }
                                    else
                                    {
                                        v140 = false;
                                    }

                                    v141 = v140;
                                }

                                std::uint8_t v206;
                                std::uint8_t v207;
                                std::uint8_t v208;
                                std::uint8_t v209;
                                std::uint8_t v210;
                                std::uint8_t v211;
                                size_t v212;
                                size_t v213;
                                std::int64_t v214;
                                double v215;
                                if (v141)
                                {
                                    const bool v142 = (v110 <= v122);
                                    std::uint8_t v152;
                                    std::uint8_t v153;
                                    std::uint8_t v154;
                                    std::uint8_t v155;
                                    std::uint8_t v156;
                                    std::uint8_t v157;
                                    size_t v158;
                                    size_t v159;
                                    std::int64_t v160;
                                    double v161;
                                    if (v142)
                                    {
                                        const unsigned char v143 = (v0 | v79);
                                        const size_t v144 = static_cast<size_t>(v143);
                                        const unsigned char v145 = (v0 | v79);
                                        const size_t v146 = static_cast<size_t>(v145);
                                        const unsigned char v147 = (v0 | v79);
                                        const size_t v148 = static_cast<size_t>(v147);
                                        const std::int64_t v149 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v148])));
                                        const unsigned char v150 = (v0 | v79);
                                        const size_t v151 = static_cast<size_t>(v150);
                                        v152 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v144]))[0];
                                        v153 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v144]))[1];
                                        v154 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v144]))[2];
                                        v155 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v144]))[0];
                                        v156 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v144]))[1];
                                        v157 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v144]))[2];
                                        v158 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v146])));
                                        v159 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v146])));
                                        v160 = v149;
                                        v161 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v151]));
                                    }
                                    else
                                    {
                                        v152 = loop_v71.m_snd.m_selectedSection.m_high[0];
                                        v153 = loop_v71.m_snd.m_selectedSection.m_high[1];
                                        v154 = loop_v71.m_snd.m_selectedSection.m_high[2];
                                        v155 = loop_v71.m_snd.m_selectedSection.m_total[0];
                                        v156 = loop_v71.m_snd.m_selectedSection.m_total[1];
                                        v157 = loop_v71.m_snd.m_selectedSection.m_total[2];
                                        v158 = loop_v71.m_snd.m_value.m_fraction.m_numerator;
                                        v159 = loop_v71.m_snd.m_value.m_fraction.m_denominator;
                                        v160 = loop_v71.m_snd.m_value.m_octave;
                                        v161 = loop_v71.m_snd.m_value.m_fractionOctaves;
                                    }

                                    v206 = v152;
                                    v207 = v153;
                                    v208 = v154;
                                    v209 = v155;
                                    v210 = v156;
                                    v211 = v157;
                                    v212 = v158;
                                    v213 = v159;
                                    v214 = v160;
                                    v215 = v161;
                                }
                                else
                                {
                                    const bool v162 = (v110 < v122);
                                    std::uint8_t v196;
                                    std::uint8_t v197;
                                    std::uint8_t v198;
                                    std::uint8_t v199;
                                    std::uint8_t v200;
                                    std::uint8_t v201;
                                    size_t v202;
                                    size_t v203;
                                    std::int64_t v204;
                                    double v205;
                                    if (v162)
                                    {
                                        const unsigned char v163 = (v0 | v79);
                                        const size_t v164 = static_cast<size_t>(v163);
                                        const std::int64_t v165 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v164])));
                                        const bool v166 = (loop_v71.m_snd.m_value.m_octave == v165);
                                        bool v167;
                                        if (v166)
                                        {
                                            v167 = true;
                                        }
                                        else
                                        {
                                            v167 = false;
                                        }

                                        bool v176;
                                        if (v167)
                                        {
                                            const unsigned char v168 = (v0 | v79);
                                            const size_t v169 = static_cast<size_t>(v168);
                                            const size_t v170 = (static_cast<size_t>(loop_v71.m_snd.m_value.m_fraction.m_numerator) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v169])))));
                                            const unsigned char v171 = (v0 | v79);
                                            const size_t v172 = static_cast<size_t>(v171);
                                            const size_t v173 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v172])))) * static_cast<size_t>(loop_v71.m_snd.m_value.m_fraction.m_denominator));
                                            const bool v174 = (v170 == v173);
                                            bool v175;
                                            if (v174)
                                            {
                                                v175 = true;
                                            }
                                            else
                                            {
                                                v175 = false;
                                            }

                                            v176 = v175;
                                        }
                                        else
                                        {
                                            v176 = false;
                                        }

                                        std::uint8_t v186;
                                        std::uint8_t v187;
                                        std::uint8_t v188;
                                        std::uint8_t v189;
                                        std::uint8_t v190;
                                        std::uint8_t v191;
                                        size_t v192;
                                        size_t v193;
                                        std::int64_t v194;
                                        double v195;
                                        if (v176)
                                        {
                                            v186 = loop_v71.m_snd.m_selectedSection.m_high[0];
                                            v187 = loop_v71.m_snd.m_selectedSection.m_high[1];
                                            v188 = loop_v71.m_snd.m_selectedSection.m_high[2];
                                            v189 = loop_v71.m_snd.m_selectedSection.m_total[0];
                                            v190 = loop_v71.m_snd.m_selectedSection.m_total[1];
                                            v191 = loop_v71.m_snd.m_selectedSection.m_total[2];
                                            v192 = loop_v71.m_snd.m_value.m_fraction.m_numerator;
                                            v193 = loop_v71.m_snd.m_value.m_fraction.m_denominator;
                                            v194 = loop_v71.m_snd.m_value.m_octave;
                                            v195 = loop_v71.m_snd.m_value.m_fractionOctaves;
                                        }
                                        else
                                        {
                                            const unsigned char v177 = (v0 | v79);
                                            const size_t v178 = static_cast<size_t>(v177);
                                            const unsigned char v179 = (v0 | v79);
                                            const size_t v180 = static_cast<size_t>(v179);
                                            const unsigned char v181 = (v0 | v79);
                                            const size_t v182 = static_cast<size_t>(v181);
                                            const std::int64_t v183 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v182])));
                                            const unsigned char v184 = (v0 | v79);
                                            const size_t v185 = static_cast<size_t>(v184);
                                            v186 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v178]))[0];
                                            v187 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v178]))[1];
                                            v188 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v178]))[2];
                                            v189 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v178]))[0];
                                            v190 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v178]))[1];
                                            v191 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v178]))[2];
                                            v192 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v180])));
                                            v193 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v180])));
                                            v194 = v183;
                                            v195 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v185]));
                                        }

                                        v196 = v186;
                                        v197 = v187;
                                        v198 = v188;
                                        v199 = v189;
                                        v200 = v190;
                                        v201 = v191;
                                        v202 = v192;
                                        v203 = v193;
                                        v204 = v194;
                                        v205 = v195;
                                    }
                                    else
                                    {
                                        v196 = loop_v71.m_snd.m_selectedSection.m_high[0];
                                        v197 = loop_v71.m_snd.m_selectedSection.m_high[1];
                                        v198 = loop_v71.m_snd.m_selectedSection.m_high[2];
                                        v199 = loop_v71.m_snd.m_selectedSection.m_total[0];
                                        v200 = loop_v71.m_snd.m_selectedSection.m_total[1];
                                        v201 = loop_v71.m_snd.m_selectedSection.m_total[2];
                                        v202 = loop_v71.m_snd.m_value.m_fraction.m_numerator;
                                        v203 = loop_v71.m_snd.m_value.m_fraction.m_denominator;
                                        v204 = loop_v71.m_snd.m_value.m_octave;
                                        v205 = loop_v71.m_snd.m_value.m_fractionOctaves;
                                    }

                                    v206 = v196;
                                    v207 = v197;
                                    v208 = v198;
                                    v209 = v199;
                                    v210 = v200;
                                    v211 = v201;
                                    v212 = v202;
                                    v213 = v203;
                                    v214 = v204;
                                    v215 = v205;
                                }

                                v216 = false;
                                v217 = v79;
                                v218 = v206;
                                v219 = v207;
                                v220 = v208;
                                v221 = v209;
                                v222 = v210;
                                v223 = v211;
                                v224 = v212;
                                v225 = v213;
                                v226 = v214;
                                v227 = v215;
                            }

                            loop_v71.m_fst = v217;
                            loop_v71.m_snd.m_selectedSection.m_high[0] = v218;
                            loop_v71.m_snd.m_selectedSection.m_high[1] = v219;
                            loop_v71.m_snd.m_selectedSection.m_high[2] = v220;
                            loop_v71.m_snd.m_selectedSection.m_total[0] = v221;
                            loop_v71.m_snd.m_selectedSection.m_total[1] = v222;
                            loop_v71.m_snd.m_selectedSection.m_total[2] = v223;
                            loop_v71.m_snd.m_value.m_fraction.m_numerator = v224;
                            loop_v71.m_snd.m_value.m_fraction.m_denominator = v225;
                            loop_v71.m_snd.m_value.m_octave = v226;
                            loop_v71.m_snd.m_value.m_fractionOctaves = v227;
                            if (v216)
                            {
                                break;
                            }
                        }

                        v506 = loop_v71.m_snd.m_value.m_octave;
                        v507 = loop_v71.m_snd.m_value.m_fractionOctaves;
                    }
                    else
                    {
                        std::int64_t v496;
                        double v497;
                        if (input.m_sheaf.m_chooser[input.m_voice].m_baseStrategy == 4u)
                        {
                            const double v228 = std::floor(input.m_choice);
                            const std::int64_t v229 = CodegenInteger::SaturatingFromFloat(v228);
                            const bool v230 = (static_cast<std::int64_t>(2147483647LL) <= v229);
                            std::int64_t v233;
                            if (v230)
                            {
                                v233 = static_cast<std::int64_t>(2147483647LL);
                            }
                            else
                            {
                                const double v231 = std::floor(input.m_choice);
                                const std::int64_t v232 = CodegenInteger::SaturatingFromFloat(v231);
                                v233 = v232;
                            }

                            const bool v234 = (static_cast<std::int64_t>(-2147483648LL) <= v233);
                            std::int64_t v241;
                            if (v234)
                            {
                                const double v235 = std::floor(input.m_choice);
                                const std::int64_t v236 = CodegenInteger::SaturatingFromFloat(v235);
                                const bool v237 = (static_cast<std::int64_t>(2147483647LL) <= v236);
                                std::int64_t v240;
                                if (v237)
                                {
                                    v240 = static_cast<std::int64_t>(2147483647LL);
                                }
                                else
                                {
                                    const double v238 = std::floor(input.m_choice);
                                    const std::int64_t v239 = CodegenInteger::SaturatingFromFloat(v238);
                                    v240 = v239;
                                }

                                v241 = v240;
                            }
                            else
                            {
                                v241 = static_cast<std::int64_t>(-2147483648LL);
                            }

                            const double v242 = static_cast<double>(v241);
                            const size_t v243 = static_cast<size_t>(v0);
                            const double v244 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v243])));
                            const double v245 = (v244 - input.m_choice);
                            const bool v246 = (v245 < 0.0);
                            double v252;
                            if (v246)
                            {
                                const double v247 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v243])));
                                const double v248 = (v247 - input.m_choice);
                                const double v249 = (-v248);
                                v252 = v249;
                            }
                            else
                            {
                                const double v250 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v243])));
                                const double v251 = (v250 - input.m_choice);
                                v252 = v251;
                            }

                            const double v253 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v243])));
                            const double v254 = (v253 - input.m_choice);
                            const double v255 = (v254 + 1.0);
                            const bool v256 = (v255 < 0.0);
                            double v264;
                            if (v256)
                            {
                                const double v257 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v243])));
                                const double v258 = (v257 - input.m_choice);
                                const double v259 = (v258 + 1.0);
                                const double v260 = (-v259);
                                v264 = v260;
                            }
                            else
                            {
                                const double v261 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v243])));
                                const double v262 = (v261 - input.m_choice);
                                const double v263 = (v262 + 1.0);
                                v264 = v263;
                            }

                            const bool v265 = (v264 <= v252);
                            std::int64_t v280;
                            if (v265)
                            {
                                v280 = static_cast<std::int64_t>(1LL);
                            }
                            else
                            {
                                const double v266 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v243])));
                                const double v267 = (v266 - input.m_choice);
                                const double v268 = (v267 - 1.0);
                                const bool v269 = (v268 < 0.0);
                                double v277;
                                if (v269)
                                {
                                    const double v270 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v243])));
                                    const double v271 = (v270 - input.m_choice);
                                    const double v272 = (v271 - 1.0);
                                    const double v273 = (-v272);
                                    v277 = v273;
                                }
                                else
                                {
                                    const double v274 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v243])));
                                    const double v275 = (v274 - input.m_choice);
                                    const double v276 = (v275 - 1.0);
                                    v277 = v276;
                                }

                                const bool v278 = (v277 < v252);
                                std::int64_t v279;
                                if (v278)
                                {
                                    v279 = static_cast<std::int64_t>(-1LL);
                                }
                                else
                                {
                                    v279 = static_cast<std::int64_t>(0LL);
                                }

                                v280 = v279;
                            }

                            const double v281 = static_cast<double>(v280);
                            const double v282 = (v242 + v281);
                            const double v283 = (v282 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v243])));
                            const double v284 = (v283 - input.m_choice);
                            const bool v285 = (v284 < 0.0);
                            double v295;
                            if (v285)
                            {
                                const double v286 = static_cast<double>(v280);
                                const double v287 = (v242 + v286);
                                const double v288 = (v287 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v243])));
                                const double v289 = (v288 - input.m_choice);
                                const double v290 = (-v289);
                                v295 = v290;
                            }
                            else
                            {
                                const double v291 = static_cast<double>(v280);
                                const double v292 = (v242 + v291);
                                const double v293 = (v292 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v243])));
                                const double v294 = (v293 - input.m_choice);
                                v295 = v294;
                            }

                            const size_t v296 = static_cast<size_t>(v0);
                            struct loop_v297_Type
                            {
                                unsigned char m_fst;
                                struct
                                {
                                    size_t m_index;
                                    std::int64_t m_offset;
                                    double m_distance;
                                } m_snd;

                            };

                            [[maybe_unused]] loop_v297_Type loop_v297;
                            loop_v297.m_fst = static_cast<unsigned char>(0ULL);
                            loop_v297.m_snd.m_index = v296;
                            loop_v297.m_snd.m_offset = v280;
                            loop_v297.m_snd.m_distance = v295;
                            for (std::size_t v298 = 0; v298 < 64; ++v298)
                            {
                                const size_t v299 = static_cast<size_t>(loop_v297.m_fst);
                                const size_t v300 = static_cast<size_t>(input.m_sheaf.m_chooser[input.m_voice].m_lens);
                                const size_t v301 = (static_cast<size_t>(v300) + static_cast<size_t>(1));
                                const size_t v302 = (static_cast<size_t>(v299) + static_cast<size_t>(v301));
                                const unsigned char v303 = static_cast<unsigned char>((static_cast<unsigned long long>(v302)) & 63ULL);
                                const unsigned char v304 = static_cast<unsigned char>((~static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens)) & 63ULL);
                                const unsigned char v305 = (v303 & v304);
                                const size_t v306 = static_cast<size_t>(v305);
                                const bool v307 = (v306 == 0);
                                bool v308;
                                if (v307)
                                {
                                    v308 = true;
                                }
                                else
                                {
                                    v308 = false;
                                }

                                const bool v309 = (v308 == true);
                                bool v396;
                                unsigned char v397;
                                size_t v398;
                                std::int64_t v399;
                                double v400;
                                if (v309)
                                {
                                    v396 = true;
                                    v397 = loop_v297.m_fst;
                                    v398 = loop_v297.m_snd.m_index;
                                    v399 = loop_v297.m_snd.m_offset;
                                    v400 = loop_v297.m_snd.m_distance;
                                }
                                else
                                {
                                    const unsigned char v310 = (v0 | v305);
                                    const size_t v311 = static_cast<size_t>(v310);
                                    const double v312 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v311])));
                                    const double v313 = (v312 - input.m_choice);
                                    const bool v314 = (v313 < 0.0);
                                    double v320;
                                    if (v314)
                                    {
                                        const double v315 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v311])));
                                        const double v316 = (v315 - input.m_choice);
                                        const double v317 = (-v316);
                                        v320 = v317;
                                    }
                                    else
                                    {
                                        const double v318 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v311])));
                                        const double v319 = (v318 - input.m_choice);
                                        v320 = v319;
                                    }

                                    const double v321 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v311])));
                                    const double v322 = (v321 - input.m_choice);
                                    const double v323 = (v322 + 1.0);
                                    const bool v324 = (v323 < 0.0);
                                    double v332;
                                    if (v324)
                                    {
                                        const double v325 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v311])));
                                        const double v326 = (v325 - input.m_choice);
                                        const double v327 = (v326 + 1.0);
                                        const double v328 = (-v327);
                                        v332 = v328;
                                    }
                                    else
                                    {
                                        const double v329 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v311])));
                                        const double v330 = (v329 - input.m_choice);
                                        const double v331 = (v330 + 1.0);
                                        v332 = v331;
                                    }

                                    const bool v333 = (v332 <= v320);
                                    std::int64_t v348;
                                    if (v333)
                                    {
                                        v348 = static_cast<std::int64_t>(1LL);
                                    }
                                    else
                                    {
                                        const double v334 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v311])));
                                        const double v335 = (v334 - input.m_choice);
                                        const double v336 = (v335 - 1.0);
                                        const bool v337 = (v336 < 0.0);
                                        double v345;
                                        if (v337)
                                        {
                                            const double v338 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v311])));
                                            const double v339 = (v338 - input.m_choice);
                                            const double v340 = (v339 - 1.0);
                                            const double v341 = (-v340);
                                            v345 = v341;
                                        }
                                        else
                                        {
                                            const double v342 = (v242 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v311])));
                                            const double v343 = (v342 - input.m_choice);
                                            const double v344 = (v343 - 1.0);
                                            v345 = v344;
                                        }

                                        const bool v346 = (v345 < v320);
                                        std::int64_t v347;
                                        if (v346)
                                        {
                                            v347 = static_cast<std::int64_t>(-1LL);
                                        }
                                        else
                                        {
                                            v347 = static_cast<std::int64_t>(0LL);
                                        }

                                        v348 = v347;
                                    }

                                    const double v349 = static_cast<double>(v348);
                                    const double v350 = (v242 + v349);
                                    const double v351 = (v350 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v311])));
                                    const double v352 = (v351 - input.m_choice);
                                    const bool v353 = (v352 < 0.0);
                                    double v363;
                                    if (v353)
                                    {
                                        const double v354 = static_cast<double>(v348);
                                        const double v355 = (v242 + v354);
                                        const double v356 = (v355 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v311])));
                                        const double v357 = (v356 - input.m_choice);
                                        const double v358 = (-v357);
                                        v363 = v358;
                                    }
                                    else
                                    {
                                        const double v359 = static_cast<double>(v348);
                                        const double v360 = (v242 + v359);
                                        const double v361 = (v360 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v311])));
                                        const double v362 = (v361 - input.m_choice);
                                        v363 = v362;
                                    }

                                    const unsigned char v364 = (v0 | v305);
                                    const size_t v365 = static_cast<size_t>(v364);
                                    const bool v366 = (v363 < loop_v297.m_snd.m_distance);
                                    size_t v393;
                                    std::int64_t v394;
                                    double v395;
                                    if (v366)
                                    {
                                        const bool v367 = (loop_v297.m_snd.m_offset == v348);
                                        bool v368;
                                        if (v367)
                                        {
                                            v368 = true;
                                        }
                                        else
                                        {
                                            v368 = false;
                                        }

                                        bool v373;
                                        if (v368)
                                        {
                                            const size_t v369 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v297.m_snd.m_index])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v365])))));
                                            const size_t v370 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v365])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v297.m_snd.m_index])))));
                                            const bool v371 = (v369 == v370);
                                            bool v372;
                                            if (v371)
                                            {
                                                v372 = true;
                                            }
                                            else
                                            {
                                                v372 = false;
                                            }

                                            v373 = v372;
                                        }
                                        else
                                        {
                                            v373 = false;
                                        }

                                        size_t v374;
                                        std::int64_t v375;
                                        double v376;
                                        if (v373)
                                        {
                                            v374 = loop_v297.m_snd.m_index;
                                            v375 = loop_v297.m_snd.m_offset;
                                            v376 = loop_v297.m_snd.m_distance;
                                        }
                                        else
                                        {
                                            v374 = v365;
                                            v375 = v348;
                                            v376 = v363;
                                        }

                                        v393 = v374;
                                        v394 = v375;
                                        v395 = v376;
                                    }
                                    else
                                    {
                                        const bool v377 = (v363 <= loop_v297.m_snd.m_distance);
                                        size_t v390;
                                        std::int64_t v391;
                                        double v392;
                                        if (v377)
                                        {
                                            const bool v378 = (loop_v297.m_snd.m_offset == v348);
                                            bool v379;
                                            if (v378)
                                            {
                                                v379 = true;
                                            }
                                            else
                                            {
                                                v379 = false;
                                            }

                                            bool v386;
                                            if (v379)
                                            {
                                                const size_t v380 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v297.m_snd.m_index])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v365])))));
                                                const size_t v381 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v365])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v297.m_snd.m_index])))));
                                                const bool v382 = (v380 < v381);
                                                bool v383;
                                                if (v382)
                                                {
                                                    v383 = true;
                                                }
                                                else
                                                {
                                                    v383 = false;
                                                }

                                                v386 = v383;
                                            }
                                            else
                                            {
                                                const bool v384 = (loop_v297.m_snd.m_offset < v348);
                                                bool v385;
                                                if (v384)
                                                {
                                                    v385 = true;
                                                }
                                                else
                                                {
                                                    v385 = false;
                                                }

                                                v386 = v385;
                                            }

                                            size_t v387;
                                            std::int64_t v388;
                                            double v389;
                                            if (v386)
                                            {
                                                v387 = v365;
                                                v388 = v348;
                                                v389 = v363;
                                            }
                                            else
                                            {
                                                v387 = loop_v297.m_snd.m_index;
                                                v388 = loop_v297.m_snd.m_offset;
                                                v389 = loop_v297.m_snd.m_distance;
                                            }

                                            v390 = v387;
                                            v391 = v388;
                                            v392 = v389;
                                        }
                                        else
                                        {
                                            v390 = loop_v297.m_snd.m_index;
                                            v391 = loop_v297.m_snd.m_offset;
                                            v392 = loop_v297.m_snd.m_distance;
                                        }

                                        v393 = v390;
                                        v394 = v391;
                                        v395 = v392;
                                    }

                                    v396 = false;
                                    v397 = v305;
                                    v398 = v393;
                                    v399 = v394;
                                    v400 = v395;
                                }

                                loop_v297.m_fst = v397;
                                loop_v297.m_snd.m_index = v398;
                                loop_v297.m_snd.m_offset = v399;
                                loop_v297.m_snd.m_distance = v400;
                                if (v396)
                                {
                                    break;
                                }
                            }

                            const std::int64_t v402 = (static_cast<std::int64_t>(v241) + static_cast<std::int64_t>(loop_v297.m_snd.m_offset));
                            v496 = v402;
                            v497 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[loop_v297.m_snd.m_index]));
                        }
                        else
                        {
                            const unsigned char v403 = (input.m_sheaf.m_chooser[input.m_voice].m_lens & input.m_slice);
                            [[maybe_unused]] unsigned char loop_v404;
                            loop_v404 = static_cast<unsigned char>(1ULL);
                            for (std::size_t v405 = 0; v405 < 6; ++v405)
                            {
                                const bool v406 = (((static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens) >> v405) & 1u) != 0);
                                const bool v407 = (v406 == true);
                                unsigned char v409;
                                if (v407)
                                {
                                    v409 = loop_v404;
                                }
                                else
                                {
                                    const unsigned char v408 = static_cast<unsigned char>((1 < 7 ? static_cast<unsigned long long>(loop_v404) << 1 : 0ULL) & 127ULL);
                                    v409 = v408;
                                }

                                loop_v404 = v409;
                            }

                            const size_t v410 = static_cast<size_t>(loop_v404);
                            const double v411 = std::floor(input.m_choice);
                            const double v412 = (input.m_choice - v411);
                            const double v413 = static_cast<double>(v410);
                            const double v414 = (v412 * v413);
                            const double v415 = std::floor(v414);
                            const std::int64_t v416 = CodegenInteger::SaturatingFromFloat(v415);
                            const bool v417 = (static_cast<std::int64_t>(0LL) <= v416);
                            size_t v425;
                            if (v417)
                            {
                                const double v418 = std::floor(input.m_choice);
                                const double v419 = (input.m_choice - v418);
                                const double v420 = static_cast<double>(v410);
                                const double v421 = (v419 * v420);
                                const double v422 = std::floor(v421);
                                const std::int64_t v423 = CodegenInteger::SaturatingFromFloat(v422);
                                const size_t v424 = static_cast<size_t>(v423);
                                v425 = v424;
                            }
                            else
                            {
                                v425 = 0;
                            }

                            const size_t v426 = (static_cast<size_t>(v410) - static_cast<size_t>(1));
                            const bool v427 = (v425 <= v426);
                            size_t v444;
                            if (v427)
                            {
                                const double v428 = std::floor(input.m_choice);
                                const double v429 = (input.m_choice - v428);
                                const double v430 = static_cast<double>(v410);
                                const double v431 = (v429 * v430);
                                const double v432 = std::floor(v431);
                                const std::int64_t v433 = CodegenInteger::SaturatingFromFloat(v432);
                                const bool v434 = (static_cast<std::int64_t>(0LL) <= v433);
                                size_t v442;
                                if (v434)
                                {
                                    const double v435 = std::floor(input.m_choice);
                                    const double v436 = (input.m_choice - v435);
                                    const double v437 = static_cast<double>(v410);
                                    const double v438 = (v436 * v437);
                                    const double v439 = std::floor(v438);
                                    const std::int64_t v440 = CodegenInteger::SaturatingFromFloat(v439);
                                    const size_t v441 = static_cast<size_t>(v440);
                                    v442 = v441;
                                }
                                else
                                {
                                    v442 = 0;
                                }

                                v444 = v442;
                            }
                            else
                            {
                                const size_t v443 = (static_cast<size_t>(v410) - static_cast<size_t>(1));
                                v444 = v443;
                            }

                            const size_t v445 = static_cast<size_t>(v403);
                            struct loop_v446_Type
                            {
                                unsigned char m_fst;
                                struct
                                {
                                    size_t m_fst;
                                    size_t m_snd;
                                } m_snd;

                            };

                            [[maybe_unused]] loop_v446_Type loop_v446;
                            loop_v446.m_fst = static_cast<unsigned char>(0ULL);
                            loop_v446.m_snd.m_fst = v444;
                            loop_v446.m_snd.m_snd = v445;
                            for (std::size_t v447 = 0; v447 < 64; ++v447)
                            {
                                const size_t v448 = static_cast<size_t>(loop_v446.m_fst);
                                const unsigned char v449 = static_cast<unsigned char>(input.m_sheaf.m_pitchOrder[v448]);
                                const unsigned char v450 = (input.m_sheaf.m_chooser[input.m_voice].m_lens & v449);
                                const size_t v451 = static_cast<size_t>(v450);
                                const size_t v452 = static_cast<size_t>(v403);
                                const bool v453 = (v451 == v452);
                                bool v454;
                                if (v453)
                                {
                                    v454 = true;
                                }
                                else
                                {
                                    v454 = false;
                                }

                                const bool v455 = (v454 == true);
                                bool v468;
                                unsigned char v469;
                                size_t v470;
                                size_t v471;
                                if (v455)
                                {
                                    const bool v456 = (loop_v446.m_snd.m_fst == 0);
                                    bool v461;
                                    unsigned char v462;
                                    size_t v463;
                                    size_t v464;
                                    if (v456)
                                    {
                                        v461 = true;
                                        v462 = loop_v446.m_fst;
                                        v463 = 0;
                                        v464 = input.m_sheaf.m_pitchOrder[v448];
                                    }
                                    else
                                    {
                                        const size_t v457 = static_cast<size_t>(loop_v446.m_fst);
                                        const size_t v458 = (static_cast<size_t>(v457) + static_cast<size_t>(1));
                                        const unsigned char v459 = static_cast<unsigned char>((static_cast<unsigned long long>(v458)) & 63ULL);
                                        const size_t v460 = (static_cast<size_t>(loop_v446.m_snd.m_fst) - static_cast<size_t>(1));
                                        v461 = false;
                                        v462 = v459;
                                        v463 = v460;
                                        v464 = loop_v446.m_snd.m_snd;
                                    }

                                    v468 = v461;
                                    v469 = v462;
                                    v470 = v463;
                                    v471 = v464;
                                }
                                else
                                {
                                    const size_t v465 = static_cast<size_t>(loop_v446.m_fst);
                                    const size_t v466 = (static_cast<size_t>(v465) + static_cast<size_t>(1));
                                    const unsigned char v467 = static_cast<unsigned char>((static_cast<unsigned long long>(v466)) & 63ULL);
                                    v468 = false;
                                    v469 = v467;
                                    v470 = loop_v446.m_snd.m_fst;
                                    v471 = loop_v446.m_snd.m_snd;
                                }

                                loop_v446.m_fst = v469;
                                loop_v446.m_snd.m_fst = v470;
                                loop_v446.m_snd.m_snd = v471;
                                if (v468)
                                {
                                    break;
                                }
                            }

                            const std::int64_t v472 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[loop_v446.m_snd.m_snd])));
                            const double v473 = std::floor(input.m_choice);
                            const std::int64_t v474 = CodegenInteger::SaturatingFromFloat(v473);
                            const bool v475 = (static_cast<std::int64_t>(2147483647LL) <= v474);
                            std::int64_t v478;
                            if (v475)
                            {
                                v478 = static_cast<std::int64_t>(2147483647LL);
                            }
                            else
                            {
                                const double v476 = std::floor(input.m_choice);
                                const std::int64_t v477 = CodegenInteger::SaturatingFromFloat(v476);
                                v478 = v477;
                            }

                            const bool v479 = (static_cast<std::int64_t>(-2147483648LL) <= v478);
                            std::int64_t v486;
                            if (v479)
                            {
                                const double v480 = std::floor(input.m_choice);
                                const std::int64_t v481 = CodegenInteger::SaturatingFromFloat(v480);
                                const bool v482 = (static_cast<std::int64_t>(2147483647LL) <= v481);
                                std::int64_t v485;
                                if (v482)
                                {
                                    v485 = static_cast<std::int64_t>(2147483647LL);
                                }
                                else
                                {
                                    const double v483 = std::floor(input.m_choice);
                                    const std::int64_t v484 = CodegenInteger::SaturatingFromFloat(v483);
                                    v485 = v484;
                                }

                                v486 = v485;
                            }
                            else
                            {
                                v486 = static_cast<std::int64_t>(-2147483648LL);
                            }

                            const std::int64_t v487 = (static_cast<std::int64_t>(v486) + static_cast<std::int64_t>(v472));
                            v496 = v487;
                            v497 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[loop_v446.m_snd.m_snd]));
                        }

                        v506 = v496;
                        v507 = v497;
                    }

                    v516 = v506;
                    v517 = v507;
                }

                v526 = v516;
                v527 = v517;
            }

            v536 = v526;
            v537 = v527;
        }

        const unsigned char v538 = (input.m_sheaf.m_chooser[input.m_voice].m_lens & input.m_slice);
        const size_t v539 = static_cast<size_t>(v538);
        const size_t v540 = static_cast<size_t>(v538);
        const size_t v541 = static_cast<size_t>(v538);
        const std::int64_t v542 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v541])));
        const size_t v543 = static_cast<size_t>(v538);
        std::uint8_t v1204;
        std::uint8_t v1205;
        std::uint8_t v1206;
        std::uint8_t v1207;
        std::uint8_t v1208;
        std::uint8_t v1209;
        size_t v1210;
        size_t v1211;
        std::int64_t v1212;
        double v1213;
        if (input.m_sheaf.m_chooser[input.m_voice].m_strategy == 0u)
        {
            const std::uint8_t v544 = static_cast<std::uint8_t>(0);
            const std::uint8_t v545 = static_cast<std::uint8_t>(0);
            const std::uint8_t v546 = static_cast<std::uint8_t>(0);
            const std::uint8_t v547 = static_cast<std::uint8_t>(0);
            const std::uint8_t v548 = static_cast<std::uint8_t>(0);
            const std::uint8_t v549 = static_cast<std::uint8_t>(0);
            v1204 = v544;
            v1205 = v545;
            v1206 = v546;
            v1207 = v547;
            v1208 = v548;
            v1209 = v549;
            v1210 = 1;
            v1211 = 1;
            v1212 = static_cast<std::int64_t>(0LL);
            v1213 = 0.0;
        }
        else
        {
            std::uint8_t v1194;
            std::uint8_t v1195;
            std::uint8_t v1196;
            std::uint8_t v1197;
            std::uint8_t v1198;
            std::uint8_t v1199;
            size_t v1200;
            size_t v1201;
            std::int64_t v1202;
            double v1203;
            if (input.m_sheaf.m_chooser[input.m_voice].m_strategy == 1u)
            {
                struct loop_v550_Type
                {
                    unsigned char m_fst;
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

                    } m_snd;

                };

                [[maybe_unused]] loop_v550_Type loop_v550;
                loop_v550.m_fst = static_cast<unsigned char>(0ULL);
                loop_v550.m_snd.m_selectedSection.m_high[0] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v539]))[0];
                loop_v550.m_snd.m_selectedSection.m_high[1] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v539]))[1];
                loop_v550.m_snd.m_selectedSection.m_high[2] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v539]))[2];
                loop_v550.m_snd.m_selectedSection.m_total[0] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v539]))[0];
                loop_v550.m_snd.m_selectedSection.m_total[1] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v539]))[1];
                loop_v550.m_snd.m_selectedSection.m_total[2] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v539]))[2];
                loop_v550.m_snd.m_value.m_fraction.m_numerator = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v540])));
                loop_v550.m_snd.m_value.m_fraction.m_denominator = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v540])));
                loop_v550.m_snd.m_value.m_octave = v542;
                loop_v550.m_snd.m_value.m_fractionOctaves = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v543]));
                for (std::size_t v551 = 0; v551 < 64; ++v551)
                {
                    const size_t v552 = static_cast<size_t>(loop_v550.m_fst);
                    const size_t v553 = static_cast<size_t>(input.m_sheaf.m_chooser[input.m_voice].m_lens);
                    const size_t v554 = (static_cast<size_t>(v553) + static_cast<size_t>(1));
                    const size_t v555 = (static_cast<size_t>(v552) + static_cast<size_t>(v554));
                    const unsigned char v556 = static_cast<unsigned char>((static_cast<unsigned long long>(v555)) & 63ULL);
                    const unsigned char v557 = static_cast<unsigned char>((~static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens)) & 63ULL);
                    const unsigned char v558 = (v556 & v557);
                    const size_t v559 = static_cast<size_t>(v558);
                    const bool v560 = (v559 == 0);
                    bool v561;
                    if (v560)
                    {
                        v561 = true;
                    }
                    else
                    {
                        v561 = false;
                    }

                    const bool v562 = (v561 == true);
                    bool v591;
                    unsigned char v592;
                    std::uint8_t v593;
                    std::uint8_t v594;
                    std::uint8_t v595;
                    std::uint8_t v596;
                    std::uint8_t v597;
                    std::uint8_t v598;
                    size_t v599;
                    size_t v600;
                    std::int64_t v601;
                    double v602;
                    if (v562)
                    {
                        v591 = true;
                        v592 = loop_v550.m_fst;
                        v593 = loop_v550.m_snd.m_selectedSection.m_high[0];
                        v594 = loop_v550.m_snd.m_selectedSection.m_high[1];
                        v595 = loop_v550.m_snd.m_selectedSection.m_high[2];
                        v596 = loop_v550.m_snd.m_selectedSection.m_total[0];
                        v597 = loop_v550.m_snd.m_selectedSection.m_total[1];
                        v598 = loop_v550.m_snd.m_selectedSection.m_total[2];
                        v599 = loop_v550.m_snd.m_value.m_fraction.m_numerator;
                        v600 = loop_v550.m_snd.m_value.m_fraction.m_denominator;
                        v601 = loop_v550.m_snd.m_value.m_octave;
                        v602 = loop_v550.m_snd.m_value.m_fractionOctaves;
                    }
                    else
                    {
                        const unsigned char v563 = (v538 | v558);
                        const size_t v564 = static_cast<size_t>(v563);
                        const unsigned char v565 = (v538 | v558);
                        const size_t v566 = static_cast<size_t>(v565);
                        const unsigned char v567 = (v538 | v558);
                        const size_t v568 = static_cast<size_t>(v567);
                        const std::int64_t v569 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v568])));
                        const unsigned char v570 = (v538 | v558);
                        const size_t v571 = static_cast<size_t>(v570);
                        const bool v572 = (v569 == loop_v550.m_snd.m_value.m_octave);
                        bool v573;
                        if (v572)
                        {
                            v573 = true;
                        }
                        else
                        {
                            v573 = false;
                        }

                        bool v580;
                        if (v573)
                        {
                            const size_t v574 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v566])))) * static_cast<size_t>(loop_v550.m_snd.m_value.m_fraction.m_denominator));
                            const size_t v575 = (static_cast<size_t>(loop_v550.m_snd.m_value.m_fraction.m_numerator) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v566])))));
                            const bool v576 = (v574 < v575);
                            bool v577;
                            if (v576)
                            {
                                v577 = true;
                            }
                            else
                            {
                                v577 = false;
                            }

                            v580 = v577;
                        }
                        else
                        {
                            const bool v578 = (v569 < loop_v550.m_snd.m_value.m_octave);
                            bool v579;
                            if (v578)
                            {
                                v579 = true;
                            }
                            else
                            {
                                v579 = false;
                            }

                            v580 = v579;
                        }

                        std::uint8_t v581;
                        std::uint8_t v582;
                        std::uint8_t v583;
                        std::uint8_t v584;
                        std::uint8_t v585;
                        std::uint8_t v586;
                        size_t v587;
                        size_t v588;
                        std::int64_t v589;
                        double v590;
                        if (v580)
                        {
                            v581 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v564]))[0];
                            v582 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v564]))[1];
                            v583 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v564]))[2];
                            v584 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v564]))[0];
                            v585 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v564]))[1];
                            v586 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v564]))[2];
                            v587 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v566])));
                            v588 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v566])));
                            v589 = v569;
                            v590 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v571]));
                        }
                        else
                        {
                            v581 = loop_v550.m_snd.m_selectedSection.m_high[0];
                            v582 = loop_v550.m_snd.m_selectedSection.m_high[1];
                            v583 = loop_v550.m_snd.m_selectedSection.m_high[2];
                            v584 = loop_v550.m_snd.m_selectedSection.m_total[0];
                            v585 = loop_v550.m_snd.m_selectedSection.m_total[1];
                            v586 = loop_v550.m_snd.m_selectedSection.m_total[2];
                            v587 = loop_v550.m_snd.m_value.m_fraction.m_numerator;
                            v588 = loop_v550.m_snd.m_value.m_fraction.m_denominator;
                            v589 = loop_v550.m_snd.m_value.m_octave;
                            v590 = loop_v550.m_snd.m_value.m_fractionOctaves;
                        }

                        v591 = false;
                        v592 = v558;
                        v593 = v581;
                        v594 = v582;
                        v595 = v583;
                        v596 = v584;
                        v597 = v585;
                        v598 = v586;
                        v599 = v587;
                        v600 = v588;
                        v601 = v589;
                        v602 = v590;
                    }

                    loop_v550.m_fst = v592;
                    loop_v550.m_snd.m_selectedSection.m_high[0] = v593;
                    loop_v550.m_snd.m_selectedSection.m_high[1] = v594;
                    loop_v550.m_snd.m_selectedSection.m_high[2] = v595;
                    loop_v550.m_snd.m_selectedSection.m_total[0] = v596;
                    loop_v550.m_snd.m_selectedSection.m_total[1] = v597;
                    loop_v550.m_snd.m_selectedSection.m_total[2] = v598;
                    loop_v550.m_snd.m_value.m_fraction.m_numerator = v599;
                    loop_v550.m_snd.m_value.m_fraction.m_denominator = v600;
                    loop_v550.m_snd.m_value.m_octave = v601;
                    loop_v550.m_snd.m_value.m_fractionOctaves = v602;
                    if (v591)
                    {
                        break;
                    }
                }

                v1194 = loop_v550.m_snd.m_selectedSection.m_high[0];
                v1195 = loop_v550.m_snd.m_selectedSection.m_high[1];
                v1196 = loop_v550.m_snd.m_selectedSection.m_high[2];
                v1197 = loop_v550.m_snd.m_selectedSection.m_total[0];
                v1198 = loop_v550.m_snd.m_selectedSection.m_total[1];
                v1199 = loop_v550.m_snd.m_selectedSection.m_total[2];
                v1200 = loop_v550.m_snd.m_value.m_fraction.m_numerator;
                v1201 = loop_v550.m_snd.m_value.m_fraction.m_denominator;
                v1202 = loop_v550.m_snd.m_value.m_octave;
                v1203 = loop_v550.m_snd.m_value.m_fractionOctaves;
            }
            else
            {
                std::uint8_t v1184;
                std::uint8_t v1185;
                std::uint8_t v1186;
                std::uint8_t v1187;
                std::uint8_t v1188;
                std::uint8_t v1189;
                size_t v1190;
                size_t v1191;
                std::int64_t v1192;
                double v1193;
                if (input.m_sheaf.m_chooser[input.m_voice].m_strategy == 2u)
                {
                    const std::uint8_t v603 = static_cast<std::uint8_t>(0);
                    const std::uint8_t v604 = static_cast<std::uint8_t>(0);
                    const std::uint8_t v605 = static_cast<std::uint8_t>(0);
                    const std::uint8_t v606 = static_cast<std::uint8_t>(0);
                    const std::uint8_t v607 = static_cast<std::uint8_t>(0);
                    const std::uint8_t v608 = static_cast<std::uint8_t>(0);
                    v1184 = v603;
                    v1185 = v604;
                    v1186 = v605;
                    v1187 = v606;
                    v1188 = v607;
                    v1189 = v608;
                    v1190 = 1;
                    v1191 = 1;
                    v1192 = static_cast<std::int64_t>(0LL);
                    v1193 = 0.0;
                }
                else
                {
                    std::uint8_t v1174;
                    std::uint8_t v1175;
                    std::uint8_t v1176;
                    std::uint8_t v1177;
                    std::uint8_t v1178;
                    std::uint8_t v1179;
                    size_t v1180;
                    size_t v1181;
                    std::int64_t v1182;
                    double v1183;
                    if (input.m_sheaf.m_chooser[input.m_voice].m_strategy == 3u)
                    {
                        struct loop_v609_Type
                        {
                            unsigned char m_fst;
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

                            } m_snd;

                        };

                        [[maybe_unused]] loop_v609_Type loop_v609;
                        loop_v609.m_fst = static_cast<unsigned char>(0ULL);
                        loop_v609.m_snd.m_selectedSection.m_high[0] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v539]))[0];
                        loop_v609.m_snd.m_selectedSection.m_high[1] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v539]))[1];
                        loop_v609.m_snd.m_selectedSection.m_high[2] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v539]))[2];
                        loop_v609.m_snd.m_selectedSection.m_total[0] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v539]))[0];
                        loop_v609.m_snd.m_selectedSection.m_total[1] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v539]))[1];
                        loop_v609.m_snd.m_selectedSection.m_total[2] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v539]))[2];
                        loop_v609.m_snd.m_value.m_fraction.m_numerator = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v540])));
                        loop_v609.m_snd.m_value.m_fraction.m_denominator = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v540])));
                        loop_v609.m_snd.m_value.m_octave = v542;
                        loop_v609.m_snd.m_value.m_fractionOctaves = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v543]));
                        for (std::size_t v610 = 0; v610 < 64; ++v610)
                        {
                            const size_t v611 = static_cast<size_t>(loop_v609.m_fst);
                            const size_t v612 = static_cast<size_t>(input.m_sheaf.m_chooser[input.m_voice].m_lens);
                            const size_t v613 = (static_cast<size_t>(v612) + static_cast<size_t>(1));
                            const size_t v614 = (static_cast<size_t>(v611) + static_cast<size_t>(v613));
                            const unsigned char v615 = static_cast<unsigned char>((static_cast<unsigned long long>(v614)) & 63ULL);
                            const unsigned char v616 = static_cast<unsigned char>((~static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens)) & 63ULL);
                            const unsigned char v617 = (v615 & v616);
                            const size_t v618 = static_cast<size_t>(v617);
                            const bool v619 = (v618 == 0);
                            bool v620;
                            if (v619)
                            {
                                v620 = true;
                            }
                            else
                            {
                                v620 = false;
                            }

                            const bool v621 = (v620 == true);
                            bool v772;
                            unsigned char v773;
                            std::uint8_t v774;
                            std::uint8_t v775;
                            std::uint8_t v776;
                            std::uint8_t v777;
                            std::uint8_t v778;
                            std::uint8_t v779;
                            size_t v780;
                            size_t v781;
                            std::int64_t v782;
                            double v783;
                            if (v621)
                            {
                                v772 = true;
                                v773 = loop_v609.m_fst;
                                v774 = loop_v609.m_snd.m_selectedSection.m_high[0];
                                v775 = loop_v609.m_snd.m_selectedSection.m_high[1];
                                v776 = loop_v609.m_snd.m_selectedSection.m_high[2];
                                v777 = loop_v609.m_snd.m_selectedSection.m_total[0];
                                v778 = loop_v609.m_snd.m_selectedSection.m_total[1];
                                v779 = loop_v609.m_snd.m_selectedSection.m_total[2];
                                v780 = loop_v609.m_snd.m_value.m_fraction.m_numerator;
                                v781 = loop_v609.m_snd.m_value.m_fraction.m_denominator;
                                v782 = loop_v609.m_snd.m_value.m_octave;
                                v783 = loop_v609.m_snd.m_value.m_fractionOctaves;
                            }
                            else
                            {
                                const unsigned char v622 = (v538 | v617);
                                const size_t v623 = static_cast<size_t>(v622);
                                const std::int64_t v624 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v623])));
                                const double v625 = static_cast<double>(v624);
                                const unsigned char v626 = (v538 | v617);
                                const size_t v627 = static_cast<size_t>(v626);
                                const double v628 = (v625 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v627])));
                                const double v629 = static_cast<double>(v536);
                                const double v630 = (v629 + v537);
                                const double v631 = (input.m_choice + v630);
                                const double v632 = (v628 - v631);
                                const bool v633 = (v632 < 0.0);
                                double v657;
                                if (v633)
                                {
                                    const unsigned char v634 = (v538 | v617);
                                    const size_t v635 = static_cast<size_t>(v634);
                                    const std::int64_t v636 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v635])));
                                    const double v637 = static_cast<double>(v636);
                                    const unsigned char v638 = (v538 | v617);
                                    const size_t v639 = static_cast<size_t>(v638);
                                    const double v640 = (v637 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v639])));
                                    const double v641 = static_cast<double>(v536);
                                    const double v642 = (v641 + v537);
                                    const double v643 = (input.m_choice + v642);
                                    const double v644 = (v640 - v643);
                                    const double v645 = (-v644);
                                    v657 = v645;
                                }
                                else
                                {
                                    const unsigned char v646 = (v538 | v617);
                                    const size_t v647 = static_cast<size_t>(v646);
                                    const std::int64_t v648 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v647])));
                                    const double v649 = static_cast<double>(v648);
                                    const unsigned char v650 = (v538 | v617);
                                    const size_t v651 = static_cast<size_t>(v650);
                                    const double v652 = (v649 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v651])));
                                    const double v653 = static_cast<double>(v536);
                                    const double v654 = (v653 + v537);
                                    const double v655 = (input.m_choice + v654);
                                    const double v656 = (v652 - v655);
                                    v657 = v656;
                                }

                                const double v658 = static_cast<double>(loop_v609.m_snd.m_value.m_octave);
                                const double v659 = (v658 + loop_v609.m_snd.m_value.m_fractionOctaves);
                                const double v660 = static_cast<double>(v536);
                                const double v661 = (v660 + v537);
                                const double v662 = (input.m_choice + v661);
                                const double v663 = (v659 - v662);
                                const bool v664 = (v663 < 0.0);
                                double v678;
                                if (v664)
                                {
                                    const double v665 = static_cast<double>(loop_v609.m_snd.m_value.m_octave);
                                    const double v666 = (v665 + loop_v609.m_snd.m_value.m_fractionOctaves);
                                    const double v667 = static_cast<double>(v536);
                                    const double v668 = (v667 + v537);
                                    const double v669 = (input.m_choice + v668);
                                    const double v670 = (v666 - v669);
                                    const double v671 = (-v670);
                                    v678 = v671;
                                }
                                else
                                {
                                    const double v672 = static_cast<double>(loop_v609.m_snd.m_value.m_octave);
                                    const double v673 = (v672 + loop_v609.m_snd.m_value.m_fractionOctaves);
                                    const double v674 = static_cast<double>(v536);
                                    const double v675 = (v674 + v537);
                                    const double v676 = (input.m_choice + v675);
                                    const double v677 = (v673 - v676);
                                    v678 = v677;
                                }

                                const unsigned char v679 = (v538 | v617);
                                const size_t v680 = static_cast<size_t>(v679);
                                const std::int64_t v681 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v680])));
                                const bool v682 = (loop_v609.m_snd.m_value.m_octave == v681);
                                bool v683;
                                if (v682)
                                {
                                    v683 = true;
                                }
                                else
                                {
                                    v683 = false;
                                }

                                bool v697;
                                if (v683)
                                {
                                    const unsigned char v684 = (v538 | v617);
                                    const size_t v685 = static_cast<size_t>(v684);
                                    const size_t v686 = (static_cast<size_t>(loop_v609.m_snd.m_value.m_fraction.m_numerator) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v685])))));
                                    const unsigned char v687 = (v538 | v617);
                                    const size_t v688 = static_cast<size_t>(v687);
                                    const size_t v689 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v688])))) * static_cast<size_t>(loop_v609.m_snd.m_value.m_fraction.m_denominator));
                                    const bool v690 = (v686 < v689);
                                    bool v691;
                                    if (v690)
                                    {
                                        v691 = true;
                                    }
                                    else
                                    {
                                        v691 = false;
                                    }

                                    v697 = v691;
                                }
                                else
                                {
                                    const unsigned char v692 = (v538 | v617);
                                    const size_t v693 = static_cast<size_t>(v692);
                                    const std::int64_t v694 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v693])));
                                    const bool v695 = (loop_v609.m_snd.m_value.m_octave < v694);
                                    bool v696;
                                    if (v695)
                                    {
                                        v696 = true;
                                    }
                                    else
                                    {
                                        v696 = false;
                                    }

                                    v697 = v696;
                                }

                                std::uint8_t v762;
                                std::uint8_t v763;
                                std::uint8_t v764;
                                std::uint8_t v765;
                                std::uint8_t v766;
                                std::uint8_t v767;
                                size_t v768;
                                size_t v769;
                                std::int64_t v770;
                                double v771;
                                if (v697)
                                {
                                    const bool v698 = (v657 <= v678);
                                    std::uint8_t v708;
                                    std::uint8_t v709;
                                    std::uint8_t v710;
                                    std::uint8_t v711;
                                    std::uint8_t v712;
                                    std::uint8_t v713;
                                    size_t v714;
                                    size_t v715;
                                    std::int64_t v716;
                                    double v717;
                                    if (v698)
                                    {
                                        const unsigned char v699 = (v538 | v617);
                                        const size_t v700 = static_cast<size_t>(v699);
                                        const unsigned char v701 = (v538 | v617);
                                        const size_t v702 = static_cast<size_t>(v701);
                                        const unsigned char v703 = (v538 | v617);
                                        const size_t v704 = static_cast<size_t>(v703);
                                        const std::int64_t v705 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v704])));
                                        const unsigned char v706 = (v538 | v617);
                                        const size_t v707 = static_cast<size_t>(v706);
                                        v708 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v700]))[0];
                                        v709 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v700]))[1];
                                        v710 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v700]))[2];
                                        v711 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v700]))[0];
                                        v712 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v700]))[1];
                                        v713 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v700]))[2];
                                        v714 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v702])));
                                        v715 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v702])));
                                        v716 = v705;
                                        v717 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v707]));
                                    }
                                    else
                                    {
                                        v708 = loop_v609.m_snd.m_selectedSection.m_high[0];
                                        v709 = loop_v609.m_snd.m_selectedSection.m_high[1];
                                        v710 = loop_v609.m_snd.m_selectedSection.m_high[2];
                                        v711 = loop_v609.m_snd.m_selectedSection.m_total[0];
                                        v712 = loop_v609.m_snd.m_selectedSection.m_total[1];
                                        v713 = loop_v609.m_snd.m_selectedSection.m_total[2];
                                        v714 = loop_v609.m_snd.m_value.m_fraction.m_numerator;
                                        v715 = loop_v609.m_snd.m_value.m_fraction.m_denominator;
                                        v716 = loop_v609.m_snd.m_value.m_octave;
                                        v717 = loop_v609.m_snd.m_value.m_fractionOctaves;
                                    }

                                    v762 = v708;
                                    v763 = v709;
                                    v764 = v710;
                                    v765 = v711;
                                    v766 = v712;
                                    v767 = v713;
                                    v768 = v714;
                                    v769 = v715;
                                    v770 = v716;
                                    v771 = v717;
                                }
                                else
                                {
                                    const bool v718 = (v657 < v678);
                                    std::uint8_t v752;
                                    std::uint8_t v753;
                                    std::uint8_t v754;
                                    std::uint8_t v755;
                                    std::uint8_t v756;
                                    std::uint8_t v757;
                                    size_t v758;
                                    size_t v759;
                                    std::int64_t v760;
                                    double v761;
                                    if (v718)
                                    {
                                        const unsigned char v719 = (v538 | v617);
                                        const size_t v720 = static_cast<size_t>(v719);
                                        const std::int64_t v721 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v720])));
                                        const bool v722 = (loop_v609.m_snd.m_value.m_octave == v721);
                                        bool v723;
                                        if (v722)
                                        {
                                            v723 = true;
                                        }
                                        else
                                        {
                                            v723 = false;
                                        }

                                        bool v732;
                                        if (v723)
                                        {
                                            const unsigned char v724 = (v538 | v617);
                                            const size_t v725 = static_cast<size_t>(v724);
                                            const size_t v726 = (static_cast<size_t>(loop_v609.m_snd.m_value.m_fraction.m_numerator) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v725])))));
                                            const unsigned char v727 = (v538 | v617);
                                            const size_t v728 = static_cast<size_t>(v727);
                                            const size_t v729 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v728])))) * static_cast<size_t>(loop_v609.m_snd.m_value.m_fraction.m_denominator));
                                            const bool v730 = (v726 == v729);
                                            bool v731;
                                            if (v730)
                                            {
                                                v731 = true;
                                            }
                                            else
                                            {
                                                v731 = false;
                                            }

                                            v732 = v731;
                                        }
                                        else
                                        {
                                            v732 = false;
                                        }

                                        std::uint8_t v742;
                                        std::uint8_t v743;
                                        std::uint8_t v744;
                                        std::uint8_t v745;
                                        std::uint8_t v746;
                                        std::uint8_t v747;
                                        size_t v748;
                                        size_t v749;
                                        std::int64_t v750;
                                        double v751;
                                        if (v732)
                                        {
                                            v742 = loop_v609.m_snd.m_selectedSection.m_high[0];
                                            v743 = loop_v609.m_snd.m_selectedSection.m_high[1];
                                            v744 = loop_v609.m_snd.m_selectedSection.m_high[2];
                                            v745 = loop_v609.m_snd.m_selectedSection.m_total[0];
                                            v746 = loop_v609.m_snd.m_selectedSection.m_total[1];
                                            v747 = loop_v609.m_snd.m_selectedSection.m_total[2];
                                            v748 = loop_v609.m_snd.m_value.m_fraction.m_numerator;
                                            v749 = loop_v609.m_snd.m_value.m_fraction.m_denominator;
                                            v750 = loop_v609.m_snd.m_value.m_octave;
                                            v751 = loop_v609.m_snd.m_value.m_fractionOctaves;
                                        }
                                        else
                                        {
                                            const unsigned char v733 = (v538 | v617);
                                            const size_t v734 = static_cast<size_t>(v733);
                                            const unsigned char v735 = (v538 | v617);
                                            const size_t v736 = static_cast<size_t>(v735);
                                            const unsigned char v737 = (v538 | v617);
                                            const size_t v738 = static_cast<size_t>(v737);
                                            const std::int64_t v739 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v738])));
                                            const unsigned char v740 = (v538 | v617);
                                            const size_t v741 = static_cast<size_t>(v740);
                                            v742 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v734]))[0];
                                            v743 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v734]))[1];
                                            v744 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v734]))[2];
                                            v745 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v734]))[0];
                                            v746 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v734]))[1];
                                            v747 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v734]))[2];
                                            v748 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v736])));
                                            v749 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v736])));
                                            v750 = v739;
                                            v751 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v741]));
                                        }

                                        v752 = v742;
                                        v753 = v743;
                                        v754 = v744;
                                        v755 = v745;
                                        v756 = v746;
                                        v757 = v747;
                                        v758 = v748;
                                        v759 = v749;
                                        v760 = v750;
                                        v761 = v751;
                                    }
                                    else
                                    {
                                        v752 = loop_v609.m_snd.m_selectedSection.m_high[0];
                                        v753 = loop_v609.m_snd.m_selectedSection.m_high[1];
                                        v754 = loop_v609.m_snd.m_selectedSection.m_high[2];
                                        v755 = loop_v609.m_snd.m_selectedSection.m_total[0];
                                        v756 = loop_v609.m_snd.m_selectedSection.m_total[1];
                                        v757 = loop_v609.m_snd.m_selectedSection.m_total[2];
                                        v758 = loop_v609.m_snd.m_value.m_fraction.m_numerator;
                                        v759 = loop_v609.m_snd.m_value.m_fraction.m_denominator;
                                        v760 = loop_v609.m_snd.m_value.m_octave;
                                        v761 = loop_v609.m_snd.m_value.m_fractionOctaves;
                                    }

                                    v762 = v752;
                                    v763 = v753;
                                    v764 = v754;
                                    v765 = v755;
                                    v766 = v756;
                                    v767 = v757;
                                    v768 = v758;
                                    v769 = v759;
                                    v770 = v760;
                                    v771 = v761;
                                }

                                v772 = false;
                                v773 = v617;
                                v774 = v762;
                                v775 = v763;
                                v776 = v764;
                                v777 = v765;
                                v778 = v766;
                                v779 = v767;
                                v780 = v768;
                                v781 = v769;
                                v782 = v770;
                                v783 = v771;
                            }

                            loop_v609.m_fst = v773;
                            loop_v609.m_snd.m_selectedSection.m_high[0] = v774;
                            loop_v609.m_snd.m_selectedSection.m_high[1] = v775;
                            loop_v609.m_snd.m_selectedSection.m_high[2] = v776;
                            loop_v609.m_snd.m_selectedSection.m_total[0] = v777;
                            loop_v609.m_snd.m_selectedSection.m_total[1] = v778;
                            loop_v609.m_snd.m_selectedSection.m_total[2] = v779;
                            loop_v609.m_snd.m_value.m_fraction.m_numerator = v780;
                            loop_v609.m_snd.m_value.m_fraction.m_denominator = v781;
                            loop_v609.m_snd.m_value.m_octave = v782;
                            loop_v609.m_snd.m_value.m_fractionOctaves = v783;
                            if (v772)
                            {
                                break;
                            }
                        }

                        v1174 = loop_v609.m_snd.m_selectedSection.m_high[0];
                        v1175 = loop_v609.m_snd.m_selectedSection.m_high[1];
                        v1176 = loop_v609.m_snd.m_selectedSection.m_high[2];
                        v1177 = loop_v609.m_snd.m_selectedSection.m_total[0];
                        v1178 = loop_v609.m_snd.m_selectedSection.m_total[1];
                        v1179 = loop_v609.m_snd.m_selectedSection.m_total[2];
                        v1180 = loop_v609.m_snd.m_value.m_fraction.m_numerator;
                        v1181 = loop_v609.m_snd.m_value.m_fraction.m_denominator;
                        v1182 = loop_v609.m_snd.m_value.m_octave;
                        v1183 = loop_v609.m_snd.m_value.m_fractionOctaves;
                    }
                    else
                    {
                        std::uint8_t v1164;
                        std::uint8_t v1165;
                        std::uint8_t v1166;
                        std::uint8_t v1167;
                        std::uint8_t v1168;
                        std::uint8_t v1169;
                        size_t v1170;
                        size_t v1171;
                        std::int64_t v1172;
                        double v1173;
                        if (input.m_sheaf.m_chooser[input.m_voice].m_strategy == 4u)
                        {
                            const double v784 = static_cast<double>(v536);
                            const double v785 = (v784 + v537);
                            const double v786 = (input.m_choice + v785);
                            const double v787 = std::floor(v786);
                            const std::int64_t v788 = CodegenInteger::SaturatingFromFloat(v787);
                            const bool v789 = (static_cast<std::int64_t>(2147483647LL) <= v788);
                            std::int64_t v795;
                            if (v789)
                            {
                                v795 = static_cast<std::int64_t>(2147483647LL);
                            }
                            else
                            {
                                const double v790 = static_cast<double>(v536);
                                const double v791 = (v790 + v537);
                                const double v792 = (input.m_choice + v791);
                                const double v793 = std::floor(v792);
                                const std::int64_t v794 = CodegenInteger::SaturatingFromFloat(v793);
                                v795 = v794;
                            }

                            const bool v796 = (static_cast<std::int64_t>(-2147483648LL) <= v795);
                            std::int64_t v809;
                            if (v796)
                            {
                                const double v797 = static_cast<double>(v536);
                                const double v798 = (v797 + v537);
                                const double v799 = (input.m_choice + v798);
                                const double v800 = std::floor(v799);
                                const std::int64_t v801 = CodegenInteger::SaturatingFromFloat(v800);
                                const bool v802 = (static_cast<std::int64_t>(2147483647LL) <= v801);
                                std::int64_t v808;
                                if (v802)
                                {
                                    v808 = static_cast<std::int64_t>(2147483647LL);
                                }
                                else
                                {
                                    const double v803 = static_cast<double>(v536);
                                    const double v804 = (v803 + v537);
                                    const double v805 = (input.m_choice + v804);
                                    const double v806 = std::floor(v805);
                                    const std::int64_t v807 = CodegenInteger::SaturatingFromFloat(v806);
                                    v808 = v807;
                                }

                                v809 = v808;
                            }
                            else
                            {
                                v809 = static_cast<std::int64_t>(-2147483648LL);
                            }

                            const double v810 = static_cast<double>(v809);
                            const size_t v811 = static_cast<size_t>(v538);
                            const double v812 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v811])));
                            const double v813 = static_cast<double>(v536);
                            const double v814 = (v813 + v537);
                            const double v815 = (input.m_choice + v814);
                            const double v816 = (v812 - v815);
                            const bool v817 = (v816 < 0.0);
                            double v829;
                            if (v817)
                            {
                                const double v818 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v811])));
                                const double v819 = static_cast<double>(v536);
                                const double v820 = (v819 + v537);
                                const double v821 = (input.m_choice + v820);
                                const double v822 = (v818 - v821);
                                const double v823 = (-v822);
                                v829 = v823;
                            }
                            else
                            {
                                const double v824 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v811])));
                                const double v825 = static_cast<double>(v536);
                                const double v826 = (v825 + v537);
                                const double v827 = (input.m_choice + v826);
                                const double v828 = (v824 - v827);
                                v829 = v828;
                            }

                            const double v830 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v811])));
                            const double v831 = static_cast<double>(v536);
                            const double v832 = (v831 + v537);
                            const double v833 = (input.m_choice + v832);
                            const double v834 = (v830 - v833);
                            const double v835 = (v834 + 1.0);
                            const bool v836 = (v835 < 0.0);
                            double v850;
                            if (v836)
                            {
                                const double v837 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v811])));
                                const double v838 = static_cast<double>(v536);
                                const double v839 = (v838 + v537);
                                const double v840 = (input.m_choice + v839);
                                const double v841 = (v837 - v840);
                                const double v842 = (v841 + 1.0);
                                const double v843 = (-v842);
                                v850 = v843;
                            }
                            else
                            {
                                const double v844 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v811])));
                                const double v845 = static_cast<double>(v536);
                                const double v846 = (v845 + v537);
                                const double v847 = (input.m_choice + v846);
                                const double v848 = (v844 - v847);
                                const double v849 = (v848 + 1.0);
                                v850 = v849;
                            }

                            const bool v851 = (v850 <= v829);
                            std::int64_t v875;
                            if (v851)
                            {
                                v875 = static_cast<std::int64_t>(1LL);
                            }
                            else
                            {
                                const double v852 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v811])));
                                const double v853 = static_cast<double>(v536);
                                const double v854 = (v853 + v537);
                                const double v855 = (input.m_choice + v854);
                                const double v856 = (v852 - v855);
                                const double v857 = (v856 - 1.0);
                                const bool v858 = (v857 < 0.0);
                                double v872;
                                if (v858)
                                {
                                    const double v859 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v811])));
                                    const double v860 = static_cast<double>(v536);
                                    const double v861 = (v860 + v537);
                                    const double v862 = (input.m_choice + v861);
                                    const double v863 = (v859 - v862);
                                    const double v864 = (v863 - 1.0);
                                    const double v865 = (-v864);
                                    v872 = v865;
                                }
                                else
                                {
                                    const double v866 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v811])));
                                    const double v867 = static_cast<double>(v536);
                                    const double v868 = (v867 + v537);
                                    const double v869 = (input.m_choice + v868);
                                    const double v870 = (v866 - v869);
                                    const double v871 = (v870 - 1.0);
                                    v872 = v871;
                                }

                                const bool v873 = (v872 < v829);
                                std::int64_t v874;
                                if (v873)
                                {
                                    v874 = static_cast<std::int64_t>(-1LL);
                                }
                                else
                                {
                                    v874 = static_cast<std::int64_t>(0LL);
                                }

                                v875 = v874;
                            }

                            const double v876 = static_cast<double>(v875);
                            const double v877 = (v810 + v876);
                            const double v878 = (v877 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v811])));
                            const double v879 = static_cast<double>(v536);
                            const double v880 = (v879 + v537);
                            const double v881 = (input.m_choice + v880);
                            const double v882 = (v878 - v881);
                            const bool v883 = (v882 < 0.0);
                            double v899;
                            if (v883)
                            {
                                const double v884 = static_cast<double>(v875);
                                const double v885 = (v810 + v884);
                                const double v886 = (v885 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v811])));
                                const double v887 = static_cast<double>(v536);
                                const double v888 = (v887 + v537);
                                const double v889 = (input.m_choice + v888);
                                const double v890 = (v886 - v889);
                                const double v891 = (-v890);
                                v899 = v891;
                            }
                            else
                            {
                                const double v892 = static_cast<double>(v875);
                                const double v893 = (v810 + v892);
                                const double v894 = (v893 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v811])));
                                const double v895 = static_cast<double>(v536);
                                const double v896 = (v895 + v537);
                                const double v897 = (input.m_choice + v896);
                                const double v898 = (v894 - v897);
                                v899 = v898;
                            }

                            const size_t v900 = static_cast<size_t>(v538);
                            struct loop_v901_Type
                            {
                                unsigned char m_fst;
                                struct
                                {
                                    size_t m_index;
                                    std::int64_t m_offset;
                                    double m_distance;
                                } m_snd;

                            };

                            [[maybe_unused]] loop_v901_Type loop_v901;
                            loop_v901.m_fst = static_cast<unsigned char>(0ULL);
                            loop_v901.m_snd.m_index = v900;
                            loop_v901.m_snd.m_offset = v875;
                            loop_v901.m_snd.m_distance = v899;
                            for (std::size_t v902 = 0; v902 < 64; ++v902)
                            {
                                const size_t v903 = static_cast<size_t>(loop_v901.m_fst);
                                const size_t v904 = static_cast<size_t>(input.m_sheaf.m_chooser[input.m_voice].m_lens);
                                const size_t v905 = (static_cast<size_t>(v904) + static_cast<size_t>(1));
                                const size_t v906 = (static_cast<size_t>(v903) + static_cast<size_t>(v905));
                                const unsigned char v907 = static_cast<unsigned char>((static_cast<unsigned long long>(v906)) & 63ULL);
                                const unsigned char v908 = static_cast<unsigned char>((~static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens)) & 63ULL);
                                const unsigned char v909 = (v907 & v908);
                                const size_t v910 = static_cast<size_t>(v909);
                                const bool v911 = (v910 == 0);
                                bool v912;
                                if (v911)
                                {
                                    v912 = true;
                                }
                                else
                                {
                                    v912 = false;
                                }

                                const bool v913 = (v912 == true);
                                bool v1036;
                                unsigned char v1037;
                                size_t v1038;
                                std::int64_t v1039;
                                double v1040;
                                if (v913)
                                {
                                    v1036 = true;
                                    v1037 = loop_v901.m_fst;
                                    v1038 = loop_v901.m_snd.m_index;
                                    v1039 = loop_v901.m_snd.m_offset;
                                    v1040 = loop_v901.m_snd.m_distance;
                                }
                                else
                                {
                                    const unsigned char v914 = (v538 | v909);
                                    const size_t v915 = static_cast<size_t>(v914);
                                    const double v916 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v915])));
                                    const double v917 = static_cast<double>(v536);
                                    const double v918 = (v917 + v537);
                                    const double v919 = (input.m_choice + v918);
                                    const double v920 = (v916 - v919);
                                    const bool v921 = (v920 < 0.0);
                                    double v933;
                                    if (v921)
                                    {
                                        const double v922 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v915])));
                                        const double v923 = static_cast<double>(v536);
                                        const double v924 = (v923 + v537);
                                        const double v925 = (input.m_choice + v924);
                                        const double v926 = (v922 - v925);
                                        const double v927 = (-v926);
                                        v933 = v927;
                                    }
                                    else
                                    {
                                        const double v928 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v915])));
                                        const double v929 = static_cast<double>(v536);
                                        const double v930 = (v929 + v537);
                                        const double v931 = (input.m_choice + v930);
                                        const double v932 = (v928 - v931);
                                        v933 = v932;
                                    }

                                    const double v934 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v915])));
                                    const double v935 = static_cast<double>(v536);
                                    const double v936 = (v935 + v537);
                                    const double v937 = (input.m_choice + v936);
                                    const double v938 = (v934 - v937);
                                    const double v939 = (v938 + 1.0);
                                    const bool v940 = (v939 < 0.0);
                                    double v954;
                                    if (v940)
                                    {
                                        const double v941 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v915])));
                                        const double v942 = static_cast<double>(v536);
                                        const double v943 = (v942 + v537);
                                        const double v944 = (input.m_choice + v943);
                                        const double v945 = (v941 - v944);
                                        const double v946 = (v945 + 1.0);
                                        const double v947 = (-v946);
                                        v954 = v947;
                                    }
                                    else
                                    {
                                        const double v948 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v915])));
                                        const double v949 = static_cast<double>(v536);
                                        const double v950 = (v949 + v537);
                                        const double v951 = (input.m_choice + v950);
                                        const double v952 = (v948 - v951);
                                        const double v953 = (v952 + 1.0);
                                        v954 = v953;
                                    }

                                    const bool v955 = (v954 <= v933);
                                    std::int64_t v979;
                                    if (v955)
                                    {
                                        v979 = static_cast<std::int64_t>(1LL);
                                    }
                                    else
                                    {
                                        const double v956 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v915])));
                                        const double v957 = static_cast<double>(v536);
                                        const double v958 = (v957 + v537);
                                        const double v959 = (input.m_choice + v958);
                                        const double v960 = (v956 - v959);
                                        const double v961 = (v960 - 1.0);
                                        const bool v962 = (v961 < 0.0);
                                        double v976;
                                        if (v962)
                                        {
                                            const double v963 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v915])));
                                            const double v964 = static_cast<double>(v536);
                                            const double v965 = (v964 + v537);
                                            const double v966 = (input.m_choice + v965);
                                            const double v967 = (v963 - v966);
                                            const double v968 = (v967 - 1.0);
                                            const double v969 = (-v968);
                                            v976 = v969;
                                        }
                                        else
                                        {
                                            const double v970 = (v810 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v915])));
                                            const double v971 = static_cast<double>(v536);
                                            const double v972 = (v971 + v537);
                                            const double v973 = (input.m_choice + v972);
                                            const double v974 = (v970 - v973);
                                            const double v975 = (v974 - 1.0);
                                            v976 = v975;
                                        }

                                        const bool v977 = (v976 < v933);
                                        std::int64_t v978;
                                        if (v977)
                                        {
                                            v978 = static_cast<std::int64_t>(-1LL);
                                        }
                                        else
                                        {
                                            v978 = static_cast<std::int64_t>(0LL);
                                        }

                                        v979 = v978;
                                    }

                                    const double v980 = static_cast<double>(v979);
                                    const double v981 = (v810 + v980);
                                    const double v982 = (v981 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v915])));
                                    const double v983 = static_cast<double>(v536);
                                    const double v984 = (v983 + v537);
                                    const double v985 = (input.m_choice + v984);
                                    const double v986 = (v982 - v985);
                                    const bool v987 = (v986 < 0.0);
                                    double v1003;
                                    if (v987)
                                    {
                                        const double v988 = static_cast<double>(v979);
                                        const double v989 = (v810 + v988);
                                        const double v990 = (v989 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v915])));
                                        const double v991 = static_cast<double>(v536);
                                        const double v992 = (v991 + v537);
                                        const double v993 = (input.m_choice + v992);
                                        const double v994 = (v990 - v993);
                                        const double v995 = (-v994);
                                        v1003 = v995;
                                    }
                                    else
                                    {
                                        const double v996 = static_cast<double>(v979);
                                        const double v997 = (v810 + v996);
                                        const double v998 = (v997 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v915])));
                                        const double v999 = static_cast<double>(v536);
                                        const double v1000 = (v999 + v537);
                                        const double v1001 = (input.m_choice + v1000);
                                        const double v1002 = (v998 - v1001);
                                        v1003 = v1002;
                                    }

                                    const unsigned char v1004 = (v538 | v909);
                                    const size_t v1005 = static_cast<size_t>(v1004);
                                    const bool v1006 = (v1003 < loop_v901.m_snd.m_distance);
                                    size_t v1033;
                                    std::int64_t v1034;
                                    double v1035;
                                    if (v1006)
                                    {
                                        const bool v1007 = (loop_v901.m_snd.m_offset == v979);
                                        bool v1008;
                                        if (v1007)
                                        {
                                            v1008 = true;
                                        }
                                        else
                                        {
                                            v1008 = false;
                                        }

                                        bool v1013;
                                        if (v1008)
                                        {
                                            const size_t v1009 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v901.m_snd.m_index])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v1005])))));
                                            const size_t v1010 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v1005])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v901.m_snd.m_index])))));
                                            const bool v1011 = (v1009 == v1010);
                                            bool v1012;
                                            if (v1011)
                                            {
                                                v1012 = true;
                                            }
                                            else
                                            {
                                                v1012 = false;
                                            }

                                            v1013 = v1012;
                                        }
                                        else
                                        {
                                            v1013 = false;
                                        }

                                        size_t v1014;
                                        std::int64_t v1015;
                                        double v1016;
                                        if (v1013)
                                        {
                                            v1014 = loop_v901.m_snd.m_index;
                                            v1015 = loop_v901.m_snd.m_offset;
                                            v1016 = loop_v901.m_snd.m_distance;
                                        }
                                        else
                                        {
                                            v1014 = v1005;
                                            v1015 = v979;
                                            v1016 = v1003;
                                        }

                                        v1033 = v1014;
                                        v1034 = v1015;
                                        v1035 = v1016;
                                    }
                                    else
                                    {
                                        const bool v1017 = (v1003 <= loop_v901.m_snd.m_distance);
                                        size_t v1030;
                                        std::int64_t v1031;
                                        double v1032;
                                        if (v1017)
                                        {
                                            const bool v1018 = (loop_v901.m_snd.m_offset == v979);
                                            bool v1019;
                                            if (v1018)
                                            {
                                                v1019 = true;
                                            }
                                            else
                                            {
                                                v1019 = false;
                                            }

                                            bool v1026;
                                            if (v1019)
                                            {
                                                const size_t v1020 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v901.m_snd.m_index])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v1005])))));
                                                const size_t v1021 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v1005])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v901.m_snd.m_index])))));
                                                const bool v1022 = (v1020 < v1021);
                                                bool v1023;
                                                if (v1022)
                                                {
                                                    v1023 = true;
                                                }
                                                else
                                                {
                                                    v1023 = false;
                                                }

                                                v1026 = v1023;
                                            }
                                            else
                                            {
                                                const bool v1024 = (loop_v901.m_snd.m_offset < v979);
                                                bool v1025;
                                                if (v1024)
                                                {
                                                    v1025 = true;
                                                }
                                                else
                                                {
                                                    v1025 = false;
                                                }

                                                v1026 = v1025;
                                            }

                                            size_t v1027;
                                            std::int64_t v1028;
                                            double v1029;
                                            if (v1026)
                                            {
                                                v1027 = v1005;
                                                v1028 = v979;
                                                v1029 = v1003;
                                            }
                                            else
                                            {
                                                v1027 = loop_v901.m_snd.m_index;
                                                v1028 = loop_v901.m_snd.m_offset;
                                                v1029 = loop_v901.m_snd.m_distance;
                                            }

                                            v1030 = v1027;
                                            v1031 = v1028;
                                            v1032 = v1029;
                                        }
                                        else
                                        {
                                            v1030 = loop_v901.m_snd.m_index;
                                            v1031 = loop_v901.m_snd.m_offset;
                                            v1032 = loop_v901.m_snd.m_distance;
                                        }

                                        v1033 = v1030;
                                        v1034 = v1031;
                                        v1035 = v1032;
                                    }

                                    v1036 = false;
                                    v1037 = v909;
                                    v1038 = v1033;
                                    v1039 = v1034;
                                    v1040 = v1035;
                                }

                                loop_v901.m_fst = v1037;
                                loop_v901.m_snd.m_index = v1038;
                                loop_v901.m_snd.m_offset = v1039;
                                loop_v901.m_snd.m_distance = v1040;
                                if (v1036)
                                {
                                    break;
                                }
                            }

                            const std::int64_t v1042 = (static_cast<std::int64_t>(v809) + static_cast<std::int64_t>(loop_v901.m_snd.m_offset));
                            v1164 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[loop_v901.m_snd.m_index]))[0];
                            v1165 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[loop_v901.m_snd.m_index]))[1];
                            v1166 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[loop_v901.m_snd.m_index]))[2];
                            v1167 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[loop_v901.m_snd.m_index]))[0];
                            v1168 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[loop_v901.m_snd.m_index]))[1];
                            v1169 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[loop_v901.m_snd.m_index]))[2];
                            v1170 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v901.m_snd.m_index])));
                            v1171 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v901.m_snd.m_index])));
                            v1172 = v1042;
                            v1173 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[loop_v901.m_snd.m_index]));
                        }
                        else
                        {
                            const unsigned char v1043 = (input.m_sheaf.m_chooser[input.m_voice].m_lens & input.m_slice);
                            [[maybe_unused]] unsigned char loop_v1044;
                            loop_v1044 = static_cast<unsigned char>(1ULL);
                            for (std::size_t v1045 = 0; v1045 < 6; ++v1045)
                            {
                                const bool v1046 = (((static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens) >> v1045) & 1u) != 0);
                                const bool v1047 = (v1046 == true);
                                unsigned char v1049;
                                if (v1047)
                                {
                                    v1049 = loop_v1044;
                                }
                                else
                                {
                                    const unsigned char v1048 = static_cast<unsigned char>((1 < 7 ? static_cast<unsigned long long>(loop_v1044) << 1 : 0ULL) & 127ULL);
                                    v1049 = v1048;
                                }

                                loop_v1044 = v1049;
                            }

                            const size_t v1050 = static_cast<size_t>(loop_v1044);
                            const double v1051 = static_cast<double>(v536);
                            const double v1052 = (v1051 + v537);
                            const double v1053 = (input.m_choice + v1052);
                            const double v1054 = static_cast<double>(v536);
                            const double v1055 = (v1054 + v537);
                            const double v1056 = (input.m_choice + v1055);
                            const double v1057 = std::floor(v1056);
                            const double v1058 = (v1053 - v1057);
                            const double v1059 = static_cast<double>(v1050);
                            const double v1060 = (v1058 * v1059);
                            const double v1061 = std::floor(v1060);
                            const std::int64_t v1062 = CodegenInteger::SaturatingFromFloat(v1061);
                            const bool v1063 = (static_cast<std::int64_t>(0LL) <= v1062);
                            size_t v1077;
                            if (v1063)
                            {
                                const double v1064 = static_cast<double>(v536);
                                const double v1065 = (v1064 + v537);
                                const double v1066 = (input.m_choice + v1065);
                                const double v1067 = static_cast<double>(v536);
                                const double v1068 = (v1067 + v537);
                                const double v1069 = (input.m_choice + v1068);
                                const double v1070 = std::floor(v1069);
                                const double v1071 = (v1066 - v1070);
                                const double v1072 = static_cast<double>(v1050);
                                const double v1073 = (v1071 * v1072);
                                const double v1074 = std::floor(v1073);
                                const std::int64_t v1075 = CodegenInteger::SaturatingFromFloat(v1074);
                                const size_t v1076 = static_cast<size_t>(v1075);
                                v1077 = v1076;
                            }
                            else
                            {
                                v1077 = 0;
                            }

                            const size_t v1078 = (static_cast<size_t>(v1050) - static_cast<size_t>(1));
                            const bool v1079 = (v1077 <= v1078);
                            size_t v1108;
                            if (v1079)
                            {
                                const double v1080 = static_cast<double>(v536);
                                const double v1081 = (v1080 + v537);
                                const double v1082 = (input.m_choice + v1081);
                                const double v1083 = static_cast<double>(v536);
                                const double v1084 = (v1083 + v537);
                                const double v1085 = (input.m_choice + v1084);
                                const double v1086 = std::floor(v1085);
                                const double v1087 = (v1082 - v1086);
                                const double v1088 = static_cast<double>(v1050);
                                const double v1089 = (v1087 * v1088);
                                const double v1090 = std::floor(v1089);
                                const std::int64_t v1091 = CodegenInteger::SaturatingFromFloat(v1090);
                                const bool v1092 = (static_cast<std::int64_t>(0LL) <= v1091);
                                size_t v1106;
                                if (v1092)
                                {
                                    const double v1093 = static_cast<double>(v536);
                                    const double v1094 = (v1093 + v537);
                                    const double v1095 = (input.m_choice + v1094);
                                    const double v1096 = static_cast<double>(v536);
                                    const double v1097 = (v1096 + v537);
                                    const double v1098 = (input.m_choice + v1097);
                                    const double v1099 = std::floor(v1098);
                                    const double v1100 = (v1095 - v1099);
                                    const double v1101 = static_cast<double>(v1050);
                                    const double v1102 = (v1100 * v1101);
                                    const double v1103 = std::floor(v1102);
                                    const std::int64_t v1104 = CodegenInteger::SaturatingFromFloat(v1103);
                                    const size_t v1105 = static_cast<size_t>(v1104);
                                    v1106 = v1105;
                                }
                                else
                                {
                                    v1106 = 0;
                                }

                                v1108 = v1106;
                            }
                            else
                            {
                                const size_t v1107 = (static_cast<size_t>(v1050) - static_cast<size_t>(1));
                                v1108 = v1107;
                            }

                            const size_t v1109 = static_cast<size_t>(v1043);
                            struct loop_v1110_Type
                            {
                                unsigned char m_fst;
                                struct
                                {
                                    size_t m_fst;
                                    size_t m_snd;
                                } m_snd;

                            };

                            [[maybe_unused]] loop_v1110_Type loop_v1110;
                            loop_v1110.m_fst = static_cast<unsigned char>(0ULL);
                            loop_v1110.m_snd.m_fst = v1108;
                            loop_v1110.m_snd.m_snd = v1109;
                            for (std::size_t v1111 = 0; v1111 < 64; ++v1111)
                            {
                                const size_t v1112 = static_cast<size_t>(loop_v1110.m_fst);
                                const unsigned char v1113 = static_cast<unsigned char>(input.m_sheaf.m_pitchOrder[v1112]);
                                const unsigned char v1114 = (input.m_sheaf.m_chooser[input.m_voice].m_lens & v1113);
                                const size_t v1115 = static_cast<size_t>(v1114);
                                const size_t v1116 = static_cast<size_t>(v1043);
                                const bool v1117 = (v1115 == v1116);
                                bool v1118;
                                if (v1117)
                                {
                                    v1118 = true;
                                }
                                else
                                {
                                    v1118 = false;
                                }

                                const bool v1119 = (v1118 == true);
                                bool v1132;
                                unsigned char v1133;
                                size_t v1134;
                                size_t v1135;
                                if (v1119)
                                {
                                    const bool v1120 = (loop_v1110.m_snd.m_fst == 0);
                                    bool v1125;
                                    unsigned char v1126;
                                    size_t v1127;
                                    size_t v1128;
                                    if (v1120)
                                    {
                                        v1125 = true;
                                        v1126 = loop_v1110.m_fst;
                                        v1127 = 0;
                                        v1128 = input.m_sheaf.m_pitchOrder[v1112];
                                    }
                                    else
                                    {
                                        const size_t v1121 = static_cast<size_t>(loop_v1110.m_fst);
                                        const size_t v1122 = (static_cast<size_t>(v1121) + static_cast<size_t>(1));
                                        const unsigned char v1123 = static_cast<unsigned char>((static_cast<unsigned long long>(v1122)) & 63ULL);
                                        const size_t v1124 = (static_cast<size_t>(loop_v1110.m_snd.m_fst) - static_cast<size_t>(1));
                                        v1125 = false;
                                        v1126 = v1123;
                                        v1127 = v1124;
                                        v1128 = loop_v1110.m_snd.m_snd;
                                    }

                                    v1132 = v1125;
                                    v1133 = v1126;
                                    v1134 = v1127;
                                    v1135 = v1128;
                                }
                                else
                                {
                                    const size_t v1129 = static_cast<size_t>(loop_v1110.m_fst);
                                    const size_t v1130 = (static_cast<size_t>(v1129) + static_cast<size_t>(1));
                                    const unsigned char v1131 = static_cast<unsigned char>((static_cast<unsigned long long>(v1130)) & 63ULL);
                                    v1132 = false;
                                    v1133 = v1131;
                                    v1134 = loop_v1110.m_snd.m_fst;
                                    v1135 = loop_v1110.m_snd.m_snd;
                                }

                                loop_v1110.m_fst = v1133;
                                loop_v1110.m_snd.m_fst = v1134;
                                loop_v1110.m_snd.m_snd = v1135;
                                if (v1132)
                                {
                                    break;
                                }
                            }

                            const std::int64_t v1136 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[loop_v1110.m_snd.m_snd])));
                            const double v1137 = static_cast<double>(v536);
                            const double v1138 = (v1137 + v537);
                            const double v1139 = (input.m_choice + v1138);
                            const double v1140 = std::floor(v1139);
                            const std::int64_t v1141 = CodegenInteger::SaturatingFromFloat(v1140);
                            const bool v1142 = (static_cast<std::int64_t>(2147483647LL) <= v1141);
                            std::int64_t v1148;
                            if (v1142)
                            {
                                v1148 = static_cast<std::int64_t>(2147483647LL);
                            }
                            else
                            {
                                const double v1143 = static_cast<double>(v536);
                                const double v1144 = (v1143 + v537);
                                const double v1145 = (input.m_choice + v1144);
                                const double v1146 = std::floor(v1145);
                                const std::int64_t v1147 = CodegenInteger::SaturatingFromFloat(v1146);
                                v1148 = v1147;
                            }

                            const bool v1149 = (static_cast<std::int64_t>(-2147483648LL) <= v1148);
                            std::int64_t v1162;
                            if (v1149)
                            {
                                const double v1150 = static_cast<double>(v536);
                                const double v1151 = (v1150 + v537);
                                const double v1152 = (input.m_choice + v1151);
                                const double v1153 = std::floor(v1152);
                                const std::int64_t v1154 = CodegenInteger::SaturatingFromFloat(v1153);
                                const bool v1155 = (static_cast<std::int64_t>(2147483647LL) <= v1154);
                                std::int64_t v1161;
                                if (v1155)
                                {
                                    v1161 = static_cast<std::int64_t>(2147483647LL);
                                }
                                else
                                {
                                    const double v1156 = static_cast<double>(v536);
                                    const double v1157 = (v1156 + v537);
                                    const double v1158 = (input.m_choice + v1157);
                                    const double v1159 = std::floor(v1158);
                                    const std::int64_t v1160 = CodegenInteger::SaturatingFromFloat(v1159);
                                    v1161 = v1160;
                                }

                                v1162 = v1161;
                            }
                            else
                            {
                                v1162 = static_cast<std::int64_t>(-2147483648LL);
                            }

                            const std::int64_t v1163 = (static_cast<std::int64_t>(v1162) + static_cast<std::int64_t>(v1136));
                            v1164 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[loop_v1110.m_snd.m_snd]))[0];
                            v1165 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[loop_v1110.m_snd.m_snd]))[1];
                            v1166 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[loop_v1110.m_snd.m_snd]))[2];
                            v1167 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[loop_v1110.m_snd.m_snd]))[0];
                            v1168 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[loop_v1110.m_snd.m_snd]))[1];
                            v1169 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[loop_v1110.m_snd.m_snd]))[2];
                            v1170 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v1110.m_snd.m_snd])));
                            v1171 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v1110.m_snd.m_snd])));
                            v1172 = v1163;
                            v1173 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[loop_v1110.m_snd.m_snd]));
                        }

                        v1174 = v1164;
                        v1175 = v1165;
                        v1176 = v1166;
                        v1177 = v1167;
                        v1178 = v1168;
                        v1179 = v1169;
                        v1180 = v1170;
                        v1181 = v1171;
                        v1182 = v1172;
                        v1183 = v1173;
                    }

                    v1184 = v1174;
                    v1185 = v1175;
                    v1186 = v1176;
                    v1187 = v1177;
                    v1188 = v1178;
                    v1189 = v1179;
                    v1190 = v1180;
                    v1191 = v1181;
                    v1192 = v1182;
                    v1193 = v1183;
                }

                v1194 = v1184;
                v1195 = v1185;
                v1196 = v1186;
                v1197 = v1187;
                v1198 = v1188;
                v1199 = v1189;
                v1200 = v1190;
                v1201 = v1191;
                v1202 = v1192;
                v1203 = v1193;
            }

            v1204 = v1194;
            v1205 = v1195;
            v1206 = v1196;
            v1207 = v1197;
            v1208 = v1198;
            v1209 = v1199;
            v1210 = v1200;
            v1211 = v1201;
            v1212 = v1202;
            v1213 = v1203;
        }

        Output output;
        output.m_selectedSection.m_high[0] = v1204;
        output.m_selectedSection.m_high[1] = v1205;
        output.m_selectedSection.m_high[2] = v1206;
        output.m_selectedSection.m_total[0] = v1207;
        output.m_selectedSection.m_total[1] = v1208;
        output.m_selectedSection.m_total[2] = v1209;
        output.m_value.m_fraction.m_numerator = v1210;
        output.m_value.m_fraction.m_denominator = v1211;
        output.m_value.m_octave = v1212;
        output.m_value.m_fractionOctaves = v1213;
        return output;
    }

    template<typename Field0>
    struct InputView
    {
        const Field0& m_sheaf;
        size_t m_voice;
        unsigned char m_slice;
        double m_choice;
    };

    template<typename Field0>
    static Output EvaluateFields(const Field0& field0, size_t field1, unsigned char field2, double field3)
    {
        return Evaluate(InputView<Field0>{field0, field1, field2, field3});
    }

};
