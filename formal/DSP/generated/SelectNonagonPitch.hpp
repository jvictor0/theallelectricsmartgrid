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
        std::int64_t v548;
        double v549;
        if (input.m_sheaf.m_chooser[input.m_voice].m_baseStrategy == 0u)
        {
            const std::int64_t v12 = CodegenInteger::FromIndex(0);
            v548 = v12;
            v549 = 0.0;
        }
        else
        {
            std::int64_t v538;
            double v539;
            if (input.m_sheaf.m_chooser[input.m_voice].m_baseStrategy == 1u)
            {
                struct loop_v13_Type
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

                [[maybe_unused]] loop_v13_Type loop_v13;
                loop_v13.m_fst = static_cast<unsigned char>(0ULL);
                loop_v13.m_snd.m_selectedSection.m_high[0] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v1]))[0];
                loop_v13.m_snd.m_selectedSection.m_high[1] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v1]))[1];
                loop_v13.m_snd.m_selectedSection.m_high[2] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v1]))[2];
                loop_v13.m_snd.m_selectedSection.m_total[0] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v1]))[0];
                loop_v13.m_snd.m_selectedSection.m_total[1] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v1]))[1];
                loop_v13.m_snd.m_selectedSection.m_total[2] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v1]))[2];
                loop_v13.m_snd.m_value.m_fraction.m_numerator = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v2])));
                loop_v13.m_snd.m_value.m_fraction.m_denominator = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v2])));
                loop_v13.m_snd.m_value.m_octave = v4;
                loop_v13.m_snd.m_value.m_fractionOctaves = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v5]));
                for (std::size_t v14 = 0; v14 < 64; ++v14)
                {
                    const size_t v15 = static_cast<size_t>(loop_v13.m_fst);
                    const size_t v16 = static_cast<size_t>(input.m_sheaf.m_chooser[input.m_voice].m_lens);
                    const size_t v17 = (v16 + 1);
                    const size_t v18 = (v15 + v17);
                    const unsigned char v19 = static_cast<unsigned char>((static_cast<unsigned long long>(v18)) & 63ULL);
                    const unsigned char v20 = static_cast<unsigned char>((~static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens)) & 63ULL);
                    const unsigned char v21 = (v19 & v20);
                    const size_t v22 = static_cast<size_t>(v21);
                    const bool v23 = (v22 == 0);
                    bool v24;
                    if (v23)
                    {
                        v24 = true;
                    }
                    else
                    {
                        v24 = false;
                    }

                    const bool v25 = (v24 == true);
                    bool v54;
                    unsigned char v55;
                    std::uint8_t v56;
                    std::uint8_t v57;
                    std::uint8_t v58;
                    std::uint8_t v59;
                    std::uint8_t v60;
                    std::uint8_t v61;
                    size_t v62;
                    size_t v63;
                    std::int64_t v64;
                    double v65;
                    if (v25)
                    {
                        v54 = true;
                        v55 = loop_v13.m_fst;
                        v56 = loop_v13.m_snd.m_selectedSection.m_high[0];
                        v57 = loop_v13.m_snd.m_selectedSection.m_high[1];
                        v58 = loop_v13.m_snd.m_selectedSection.m_high[2];
                        v59 = loop_v13.m_snd.m_selectedSection.m_total[0];
                        v60 = loop_v13.m_snd.m_selectedSection.m_total[1];
                        v61 = loop_v13.m_snd.m_selectedSection.m_total[2];
                        v62 = loop_v13.m_snd.m_value.m_fraction.m_numerator;
                        v63 = loop_v13.m_snd.m_value.m_fraction.m_denominator;
                        v64 = loop_v13.m_snd.m_value.m_octave;
                        v65 = loop_v13.m_snd.m_value.m_fractionOctaves;
                    }
                    else
                    {
                        const unsigned char v26 = (v0 | v21);
                        const size_t v27 = static_cast<size_t>(v26);
                        const unsigned char v28 = (v0 | v21);
                        const size_t v29 = static_cast<size_t>(v28);
                        const unsigned char v30 = (v0 | v21);
                        const size_t v31 = static_cast<size_t>(v30);
                        const std::int64_t v32 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v31])));
                        const unsigned char v33 = (v0 | v21);
                        const size_t v34 = static_cast<size_t>(v33);
                        const bool v35 = (v32 == loop_v13.m_snd.m_value.m_octave);
                        bool v36;
                        if (v35)
                        {
                            v36 = true;
                        }
                        else
                        {
                            v36 = false;
                        }

                        bool v43;
                        if (v36)
                        {
                            const size_t v37 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v29])))) * static_cast<size_t>(loop_v13.m_snd.m_value.m_fraction.m_denominator));
                            const size_t v38 = (static_cast<size_t>(loop_v13.m_snd.m_value.m_fraction.m_numerator) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v29])))));
                            const bool v39 = (v37 < v38);
                            bool v40;
                            if (v39)
                            {
                                v40 = true;
                            }
                            else
                            {
                                v40 = false;
                            }

                            v43 = v40;
                        }
                        else
                        {
                            const bool v41 = (v32 < loop_v13.m_snd.m_value.m_octave);
                            bool v42;
                            if (v41)
                            {
                                v42 = true;
                            }
                            else
                            {
                                v42 = false;
                            }

                            v43 = v42;
                        }

                        std::uint8_t v44;
                        std::uint8_t v45;
                        std::uint8_t v46;
                        std::uint8_t v47;
                        std::uint8_t v48;
                        std::uint8_t v49;
                        size_t v50;
                        size_t v51;
                        std::int64_t v52;
                        double v53;
                        if (v43)
                        {
                            v44 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v27]))[0];
                            v45 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v27]))[1];
                            v46 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v27]))[2];
                            v47 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v27]))[0];
                            v48 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v27]))[1];
                            v49 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v27]))[2];
                            v50 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v29])));
                            v51 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v29])));
                            v52 = v32;
                            v53 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v34]));
                        }
                        else
                        {
                            v44 = loop_v13.m_snd.m_selectedSection.m_high[0];
                            v45 = loop_v13.m_snd.m_selectedSection.m_high[1];
                            v46 = loop_v13.m_snd.m_selectedSection.m_high[2];
                            v47 = loop_v13.m_snd.m_selectedSection.m_total[0];
                            v48 = loop_v13.m_snd.m_selectedSection.m_total[1];
                            v49 = loop_v13.m_snd.m_selectedSection.m_total[2];
                            v50 = loop_v13.m_snd.m_value.m_fraction.m_numerator;
                            v51 = loop_v13.m_snd.m_value.m_fraction.m_denominator;
                            v52 = loop_v13.m_snd.m_value.m_octave;
                            v53 = loop_v13.m_snd.m_value.m_fractionOctaves;
                        }

                        v54 = false;
                        v55 = v21;
                        v56 = v44;
                        v57 = v45;
                        v58 = v46;
                        v59 = v47;
                        v60 = v48;
                        v61 = v49;
                        v62 = v50;
                        v63 = v51;
                        v64 = v52;
                        v65 = v53;
                    }

                    loop_v13.m_fst = v55;
                    loop_v13.m_snd.m_selectedSection.m_high[0] = v56;
                    loop_v13.m_snd.m_selectedSection.m_high[1] = v57;
                    loop_v13.m_snd.m_selectedSection.m_high[2] = v58;
                    loop_v13.m_snd.m_selectedSection.m_total[0] = v59;
                    loop_v13.m_snd.m_selectedSection.m_total[1] = v60;
                    loop_v13.m_snd.m_selectedSection.m_total[2] = v61;
                    loop_v13.m_snd.m_value.m_fraction.m_numerator = v62;
                    loop_v13.m_snd.m_value.m_fraction.m_denominator = v63;
                    loop_v13.m_snd.m_value.m_octave = v64;
                    loop_v13.m_snd.m_value.m_fractionOctaves = v65;
                    if (v54)
                    {
                        break;
                    }
                }

                v538 = loop_v13.m_snd.m_value.m_octave;
                v539 = loop_v13.m_snd.m_value.m_fractionOctaves;
            }
            else
            {
                std::int64_t v528;
                double v529;
                if (input.m_sheaf.m_chooser[input.m_voice].m_baseStrategy == 2u)
                {
                    const std::int64_t v72 = CodegenInteger::FromIndex(0);
                    v528 = v72;
                    v529 = 0.0;
                }
                else
                {
                    std::int64_t v518;
                    double v519;
                    if (input.m_sheaf.m_chooser[input.m_voice].m_baseStrategy == 3u)
                    {
                        struct loop_v73_Type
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

                        [[maybe_unused]] loop_v73_Type loop_v73;
                        loop_v73.m_fst = static_cast<unsigned char>(0ULL);
                        loop_v73.m_snd.m_selectedSection.m_high[0] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v1]))[0];
                        loop_v73.m_snd.m_selectedSection.m_high[1] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v1]))[1];
                        loop_v73.m_snd.m_selectedSection.m_high[2] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v1]))[2];
                        loop_v73.m_snd.m_selectedSection.m_total[0] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v1]))[0];
                        loop_v73.m_snd.m_selectedSection.m_total[1] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v1]))[1];
                        loop_v73.m_snd.m_selectedSection.m_total[2] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v1]))[2];
                        loop_v73.m_snd.m_value.m_fraction.m_numerator = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v2])));
                        loop_v73.m_snd.m_value.m_fraction.m_denominator = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v2])));
                        loop_v73.m_snd.m_value.m_octave = v4;
                        loop_v73.m_snd.m_value.m_fractionOctaves = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v5]));
                        for (std::size_t v74 = 0; v74 < 64; ++v74)
                        {
                            const size_t v75 = static_cast<size_t>(loop_v73.m_fst);
                            const size_t v76 = static_cast<size_t>(input.m_sheaf.m_chooser[input.m_voice].m_lens);
                            const size_t v77 = (v76 + 1);
                            const size_t v78 = (v75 + v77);
                            const unsigned char v79 = static_cast<unsigned char>((static_cast<unsigned long long>(v78)) & 63ULL);
                            const unsigned char v80 = static_cast<unsigned char>((~static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens)) & 63ULL);
                            const unsigned char v81 = (v79 & v80);
                            const size_t v82 = static_cast<size_t>(v81);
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
                            bool v218;
                            unsigned char v219;
                            std::uint8_t v220;
                            std::uint8_t v221;
                            std::uint8_t v222;
                            std::uint8_t v223;
                            std::uint8_t v224;
                            std::uint8_t v225;
                            size_t v226;
                            size_t v227;
                            std::int64_t v228;
                            double v229;
                            if (v85)
                            {
                                v218 = true;
                                v219 = loop_v73.m_fst;
                                v220 = loop_v73.m_snd.m_selectedSection.m_high[0];
                                v221 = loop_v73.m_snd.m_selectedSection.m_high[1];
                                v222 = loop_v73.m_snd.m_selectedSection.m_high[2];
                                v223 = loop_v73.m_snd.m_selectedSection.m_total[0];
                                v224 = loop_v73.m_snd.m_selectedSection.m_total[1];
                                v225 = loop_v73.m_snd.m_selectedSection.m_total[2];
                                v226 = loop_v73.m_snd.m_value.m_fraction.m_numerator;
                                v227 = loop_v73.m_snd.m_value.m_fraction.m_denominator;
                                v228 = loop_v73.m_snd.m_value.m_octave;
                                v229 = loop_v73.m_snd.m_value.m_fractionOctaves;
                            }
                            else
                            {
                                const unsigned char v86 = (v0 | v81);
                                const size_t v87 = static_cast<size_t>(v86);
                                const std::int64_t v88 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v87])));
                                const double v89 = static_cast<double>(v88);
                                const unsigned char v90 = (v0 | v81);
                                const size_t v91 = static_cast<size_t>(v90);
                                const double v92 = (v89 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v91])));
                                const double v93 = (v92 - input.m_choice);
                                const bool v94 = (v93 < 0.0);
                                double v112;
                                if (v94)
                                {
                                    const unsigned char v95 = (v0 | v81);
                                    const size_t v96 = static_cast<size_t>(v95);
                                    const std::int64_t v97 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v96])));
                                    const double v98 = static_cast<double>(v97);
                                    const unsigned char v99 = (v0 | v81);
                                    const size_t v100 = static_cast<size_t>(v99);
                                    const double v101 = (v98 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v100])));
                                    const double v102 = (v101 - input.m_choice);
                                    const double v103 = (-v102);
                                    v112 = v103;
                                }
                                else
                                {
                                    const unsigned char v104 = (v0 | v81);
                                    const size_t v105 = static_cast<size_t>(v104);
                                    const std::int64_t v106 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v105])));
                                    const double v107 = static_cast<double>(v106);
                                    const unsigned char v108 = (v0 | v81);
                                    const size_t v109 = static_cast<size_t>(v108);
                                    const double v110 = (v107 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v109])));
                                    const double v111 = (v110 - input.m_choice);
                                    v112 = v111;
                                }

                                const double v113 = static_cast<double>(loop_v73.m_snd.m_value.m_octave);
                                const double v114 = (v113 + loop_v73.m_snd.m_value.m_fractionOctaves);
                                const double v115 = (v114 - input.m_choice);
                                const bool v116 = (v115 < 0.0);
                                double v124;
                                if (v116)
                                {
                                    const double v117 = static_cast<double>(loop_v73.m_snd.m_value.m_octave);
                                    const double v118 = (v117 + loop_v73.m_snd.m_value.m_fractionOctaves);
                                    const double v119 = (v118 - input.m_choice);
                                    const double v120 = (-v119);
                                    v124 = v120;
                                }
                                else
                                {
                                    const double v121 = static_cast<double>(loop_v73.m_snd.m_value.m_octave);
                                    const double v122 = (v121 + loop_v73.m_snd.m_value.m_fractionOctaves);
                                    const double v123 = (v122 - input.m_choice);
                                    v124 = v123;
                                }

                                const unsigned char v125 = (v0 | v81);
                                const size_t v126 = static_cast<size_t>(v125);
                                const std::int64_t v127 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v126])));
                                const bool v128 = (loop_v73.m_snd.m_value.m_octave == v127);
                                bool v129;
                                if (v128)
                                {
                                    v129 = true;
                                }
                                else
                                {
                                    v129 = false;
                                }

                                bool v143;
                                if (v129)
                                {
                                    const unsigned char v130 = (v0 | v81);
                                    const size_t v131 = static_cast<size_t>(v130);
                                    const size_t v132 = (static_cast<size_t>(loop_v73.m_snd.m_value.m_fraction.m_numerator) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v131])))));
                                    const unsigned char v133 = (v0 | v81);
                                    const size_t v134 = static_cast<size_t>(v133);
                                    const size_t v135 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v134])))) * static_cast<size_t>(loop_v73.m_snd.m_value.m_fraction.m_denominator));
                                    const bool v136 = (v132 < v135);
                                    bool v137;
                                    if (v136)
                                    {
                                        v137 = true;
                                    }
                                    else
                                    {
                                        v137 = false;
                                    }

                                    v143 = v137;
                                }
                                else
                                {
                                    const unsigned char v138 = (v0 | v81);
                                    const size_t v139 = static_cast<size_t>(v138);
                                    const std::int64_t v140 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v139])));
                                    const bool v141 = (loop_v73.m_snd.m_value.m_octave < v140);
                                    bool v142;
                                    if (v141)
                                    {
                                        v142 = true;
                                    }
                                    else
                                    {
                                        v142 = false;
                                    }

                                    v143 = v142;
                                }

                                std::uint8_t v208;
                                std::uint8_t v209;
                                std::uint8_t v210;
                                std::uint8_t v211;
                                std::uint8_t v212;
                                std::uint8_t v213;
                                size_t v214;
                                size_t v215;
                                std::int64_t v216;
                                double v217;
                                if (v143)
                                {
                                    const bool v144 = (v112 <= v124);
                                    std::uint8_t v154;
                                    std::uint8_t v155;
                                    std::uint8_t v156;
                                    std::uint8_t v157;
                                    std::uint8_t v158;
                                    std::uint8_t v159;
                                    size_t v160;
                                    size_t v161;
                                    std::int64_t v162;
                                    double v163;
                                    if (v144)
                                    {
                                        const unsigned char v145 = (v0 | v81);
                                        const size_t v146 = static_cast<size_t>(v145);
                                        const unsigned char v147 = (v0 | v81);
                                        const size_t v148 = static_cast<size_t>(v147);
                                        const unsigned char v149 = (v0 | v81);
                                        const size_t v150 = static_cast<size_t>(v149);
                                        const std::int64_t v151 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v150])));
                                        const unsigned char v152 = (v0 | v81);
                                        const size_t v153 = static_cast<size_t>(v152);
                                        v154 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v146]))[0];
                                        v155 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v146]))[1];
                                        v156 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v146]))[2];
                                        v157 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v146]))[0];
                                        v158 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v146]))[1];
                                        v159 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v146]))[2];
                                        v160 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v148])));
                                        v161 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v148])));
                                        v162 = v151;
                                        v163 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v153]));
                                    }
                                    else
                                    {
                                        v154 = loop_v73.m_snd.m_selectedSection.m_high[0];
                                        v155 = loop_v73.m_snd.m_selectedSection.m_high[1];
                                        v156 = loop_v73.m_snd.m_selectedSection.m_high[2];
                                        v157 = loop_v73.m_snd.m_selectedSection.m_total[0];
                                        v158 = loop_v73.m_snd.m_selectedSection.m_total[1];
                                        v159 = loop_v73.m_snd.m_selectedSection.m_total[2];
                                        v160 = loop_v73.m_snd.m_value.m_fraction.m_numerator;
                                        v161 = loop_v73.m_snd.m_value.m_fraction.m_denominator;
                                        v162 = loop_v73.m_snd.m_value.m_octave;
                                        v163 = loop_v73.m_snd.m_value.m_fractionOctaves;
                                    }

                                    v208 = v154;
                                    v209 = v155;
                                    v210 = v156;
                                    v211 = v157;
                                    v212 = v158;
                                    v213 = v159;
                                    v214 = v160;
                                    v215 = v161;
                                    v216 = v162;
                                    v217 = v163;
                                }
                                else
                                {
                                    const bool v164 = (v112 < v124);
                                    std::uint8_t v198;
                                    std::uint8_t v199;
                                    std::uint8_t v200;
                                    std::uint8_t v201;
                                    std::uint8_t v202;
                                    std::uint8_t v203;
                                    size_t v204;
                                    size_t v205;
                                    std::int64_t v206;
                                    double v207;
                                    if (v164)
                                    {
                                        const unsigned char v165 = (v0 | v81);
                                        const size_t v166 = static_cast<size_t>(v165);
                                        const std::int64_t v167 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v166])));
                                        const bool v168 = (loop_v73.m_snd.m_value.m_octave == v167);
                                        bool v169;
                                        if (v168)
                                        {
                                            v169 = true;
                                        }
                                        else
                                        {
                                            v169 = false;
                                        }

                                        bool v178;
                                        if (v169)
                                        {
                                            const unsigned char v170 = (v0 | v81);
                                            const size_t v171 = static_cast<size_t>(v170);
                                            const size_t v172 = (static_cast<size_t>(loop_v73.m_snd.m_value.m_fraction.m_numerator) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v171])))));
                                            const unsigned char v173 = (v0 | v81);
                                            const size_t v174 = static_cast<size_t>(v173);
                                            const size_t v175 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v174])))) * static_cast<size_t>(loop_v73.m_snd.m_value.m_fraction.m_denominator));
                                            const bool v176 = (v172 == v175);
                                            bool v177;
                                            if (v176)
                                            {
                                                v177 = true;
                                            }
                                            else
                                            {
                                                v177 = false;
                                            }

                                            v178 = v177;
                                        }
                                        else
                                        {
                                            v178 = false;
                                        }

                                        std::uint8_t v188;
                                        std::uint8_t v189;
                                        std::uint8_t v190;
                                        std::uint8_t v191;
                                        std::uint8_t v192;
                                        std::uint8_t v193;
                                        size_t v194;
                                        size_t v195;
                                        std::int64_t v196;
                                        double v197;
                                        if (v178)
                                        {
                                            v188 = loop_v73.m_snd.m_selectedSection.m_high[0];
                                            v189 = loop_v73.m_snd.m_selectedSection.m_high[1];
                                            v190 = loop_v73.m_snd.m_selectedSection.m_high[2];
                                            v191 = loop_v73.m_snd.m_selectedSection.m_total[0];
                                            v192 = loop_v73.m_snd.m_selectedSection.m_total[1];
                                            v193 = loop_v73.m_snd.m_selectedSection.m_total[2];
                                            v194 = loop_v73.m_snd.m_value.m_fraction.m_numerator;
                                            v195 = loop_v73.m_snd.m_value.m_fraction.m_denominator;
                                            v196 = loop_v73.m_snd.m_value.m_octave;
                                            v197 = loop_v73.m_snd.m_value.m_fractionOctaves;
                                        }
                                        else
                                        {
                                            const unsigned char v179 = (v0 | v81);
                                            const size_t v180 = static_cast<size_t>(v179);
                                            const unsigned char v181 = (v0 | v81);
                                            const size_t v182 = static_cast<size_t>(v181);
                                            const unsigned char v183 = (v0 | v81);
                                            const size_t v184 = static_cast<size_t>(v183);
                                            const std::int64_t v185 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v184])));
                                            const unsigned char v186 = (v0 | v81);
                                            const size_t v187 = static_cast<size_t>(v186);
                                            v188 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v180]))[0];
                                            v189 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v180]))[1];
                                            v190 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v180]))[2];
                                            v191 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v180]))[0];
                                            v192 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v180]))[1];
                                            v193 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v180]))[2];
                                            v194 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v182])));
                                            v195 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v182])));
                                            v196 = v185;
                                            v197 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v187]));
                                        }

                                        v198 = v188;
                                        v199 = v189;
                                        v200 = v190;
                                        v201 = v191;
                                        v202 = v192;
                                        v203 = v193;
                                        v204 = v194;
                                        v205 = v195;
                                        v206 = v196;
                                        v207 = v197;
                                    }
                                    else
                                    {
                                        v198 = loop_v73.m_snd.m_selectedSection.m_high[0];
                                        v199 = loop_v73.m_snd.m_selectedSection.m_high[1];
                                        v200 = loop_v73.m_snd.m_selectedSection.m_high[2];
                                        v201 = loop_v73.m_snd.m_selectedSection.m_total[0];
                                        v202 = loop_v73.m_snd.m_selectedSection.m_total[1];
                                        v203 = loop_v73.m_snd.m_selectedSection.m_total[2];
                                        v204 = loop_v73.m_snd.m_value.m_fraction.m_numerator;
                                        v205 = loop_v73.m_snd.m_value.m_fraction.m_denominator;
                                        v206 = loop_v73.m_snd.m_value.m_octave;
                                        v207 = loop_v73.m_snd.m_value.m_fractionOctaves;
                                    }

                                    v208 = v198;
                                    v209 = v199;
                                    v210 = v200;
                                    v211 = v201;
                                    v212 = v202;
                                    v213 = v203;
                                    v214 = v204;
                                    v215 = v205;
                                    v216 = v206;
                                    v217 = v207;
                                }

                                v218 = false;
                                v219 = v81;
                                v220 = v208;
                                v221 = v209;
                                v222 = v210;
                                v223 = v211;
                                v224 = v212;
                                v225 = v213;
                                v226 = v214;
                                v227 = v215;
                                v228 = v216;
                                v229 = v217;
                            }

                            loop_v73.m_fst = v219;
                            loop_v73.m_snd.m_selectedSection.m_high[0] = v220;
                            loop_v73.m_snd.m_selectedSection.m_high[1] = v221;
                            loop_v73.m_snd.m_selectedSection.m_high[2] = v222;
                            loop_v73.m_snd.m_selectedSection.m_total[0] = v223;
                            loop_v73.m_snd.m_selectedSection.m_total[1] = v224;
                            loop_v73.m_snd.m_selectedSection.m_total[2] = v225;
                            loop_v73.m_snd.m_value.m_fraction.m_numerator = v226;
                            loop_v73.m_snd.m_value.m_fraction.m_denominator = v227;
                            loop_v73.m_snd.m_value.m_octave = v228;
                            loop_v73.m_snd.m_value.m_fractionOctaves = v229;
                            if (v218)
                            {
                                break;
                            }
                        }

                        v518 = loop_v73.m_snd.m_value.m_octave;
                        v519 = loop_v73.m_snd.m_value.m_fractionOctaves;
                    }
                    else
                    {
                        std::int64_t v508;
                        double v509;
                        if (input.m_sheaf.m_chooser[input.m_voice].m_baseStrategy == 4u)
                        {
                            const std::int64_t v230 = CodegenInteger::FromIndex(2147483648);
                            const std::int64_t v231 = CodegenInteger::Negate(v230);
                            const std::int64_t v232 = CodegenInteger::FromIndex(2147483647);
                            const double v233 = std::floor(input.m_choice);
                            const std::int64_t v234 = CodegenInteger::FromFloat(v233);
                            const bool v235 = (v232 <= v234);
                            std::int64_t v239;
                            if (v235)
                            {
                                const std::int64_t v236 = CodegenInteger::FromIndex(2147483647);
                                v239 = v236;
                            }
                            else
                            {
                                const double v237 = std::floor(input.m_choice);
                                const std::int64_t v238 = CodegenInteger::FromFloat(v237);
                                v239 = v238;
                            }

                            const bool v240 = (v231 <= v239);
                            std::int64_t v251;
                            if (v240)
                            {
                                const std::int64_t v241 = CodegenInteger::FromIndex(2147483647);
                                const double v242 = std::floor(input.m_choice);
                                const std::int64_t v243 = CodegenInteger::FromFloat(v242);
                                const bool v244 = (v241 <= v243);
                                std::int64_t v248;
                                if (v244)
                                {
                                    const std::int64_t v245 = CodegenInteger::FromIndex(2147483647);
                                    v248 = v245;
                                }
                                else
                                {
                                    const double v246 = std::floor(input.m_choice);
                                    const std::int64_t v247 = CodegenInteger::FromFloat(v246);
                                    v248 = v247;
                                }

                                v251 = v248;
                            }
                            else
                            {
                                const std::int64_t v249 = CodegenInteger::FromIndex(2147483648);
                                const std::int64_t v250 = CodegenInteger::Negate(v249);
                                v251 = v250;
                            }

                            const double v252 = static_cast<double>(v251);
                            const size_t v253 = static_cast<size_t>(v0);
                            const double v254 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v253])));
                            const double v255 = (v254 - input.m_choice);
                            const bool v256 = (v255 < 0.0);
                            double v262;
                            if (v256)
                            {
                                const double v257 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v253])));
                                const double v258 = (v257 - input.m_choice);
                                const double v259 = (-v258);
                                v262 = v259;
                            }
                            else
                            {
                                const double v260 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v253])));
                                const double v261 = (v260 - input.m_choice);
                                v262 = v261;
                            }

                            const double v263 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v253])));
                            const double v264 = (v263 - input.m_choice);
                            const double v265 = (v264 + 1.0);
                            const bool v266 = (v265 < 0.0);
                            double v274;
                            if (v266)
                            {
                                const double v267 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v253])));
                                const double v268 = (v267 - input.m_choice);
                                const double v269 = (v268 + 1.0);
                                const double v270 = (-v269);
                                v274 = v270;
                            }
                            else
                            {
                                const double v271 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v253])));
                                const double v272 = (v271 - input.m_choice);
                                const double v273 = (v272 + 1.0);
                                v274 = v273;
                            }

                            const bool v275 = (v274 <= v262);
                            std::int64_t v294;
                            if (v275)
                            {
                                const std::int64_t v276 = CodegenInteger::FromIndex(1);
                                v294 = v276;
                            }
                            else
                            {
                                const double v277 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v253])));
                                const double v278 = (v277 - input.m_choice);
                                const double v279 = (v278 - 1.0);
                                const bool v280 = (v279 < 0.0);
                                double v288;
                                if (v280)
                                {
                                    const double v281 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v253])));
                                    const double v282 = (v281 - input.m_choice);
                                    const double v283 = (v282 - 1.0);
                                    const double v284 = (-v283);
                                    v288 = v284;
                                }
                                else
                                {
                                    const double v285 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v253])));
                                    const double v286 = (v285 - input.m_choice);
                                    const double v287 = (v286 - 1.0);
                                    v288 = v287;
                                }

                                const bool v289 = (v288 < v262);
                                std::int64_t v293;
                                if (v289)
                                {
                                    const std::int64_t v290 = CodegenInteger::FromIndex(1);
                                    const std::int64_t v291 = CodegenInteger::Negate(v290);
                                    v293 = v291;
                                }
                                else
                                {
                                    const std::int64_t v292 = CodegenInteger::FromIndex(0);
                                    v293 = v292;
                                }

                                v294 = v293;
                            }

                            const double v295 = static_cast<double>(v294);
                            const double v296 = (v252 + v295);
                            const double v297 = (v296 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v253])));
                            const double v298 = (v297 - input.m_choice);
                            const bool v299 = (v298 < 0.0);
                            double v309;
                            if (v299)
                            {
                                const double v300 = static_cast<double>(v294);
                                const double v301 = (v252 + v300);
                                const double v302 = (v301 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v253])));
                                const double v303 = (v302 - input.m_choice);
                                const double v304 = (-v303);
                                v309 = v304;
                            }
                            else
                            {
                                const double v305 = static_cast<double>(v294);
                                const double v306 = (v252 + v305);
                                const double v307 = (v306 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v253])));
                                const double v308 = (v307 - input.m_choice);
                                v309 = v308;
                            }

                            const size_t v310 = static_cast<size_t>(v0);
                            struct loop_v311_Type
                            {
                                unsigned char m_fst;
                                struct
                                {
                                    size_t m_index;
                                    std::int64_t m_offset;
                                    double m_distance;
                                } m_snd;

                            };

                            [[maybe_unused]] loop_v311_Type loop_v311;
                            loop_v311.m_fst = static_cast<unsigned char>(0ULL);
                            loop_v311.m_snd.m_index = v310;
                            loop_v311.m_snd.m_offset = v294;
                            loop_v311.m_snd.m_distance = v309;
                            for (std::size_t v312 = 0; v312 < 64; ++v312)
                            {
                                const size_t v313 = static_cast<size_t>(loop_v311.m_fst);
                                const size_t v314 = static_cast<size_t>(input.m_sheaf.m_chooser[input.m_voice].m_lens);
                                const size_t v315 = (v314 + 1);
                                const size_t v316 = (v313 + v315);
                                const unsigned char v317 = static_cast<unsigned char>((static_cast<unsigned long long>(v316)) & 63ULL);
                                const unsigned char v318 = static_cast<unsigned char>((~static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens)) & 63ULL);
                                const unsigned char v319 = (v317 & v318);
                                const size_t v320 = static_cast<size_t>(v319);
                                const bool v321 = (v320 == 0);
                                bool v322;
                                if (v321)
                                {
                                    v322 = true;
                                }
                                else
                                {
                                    v322 = false;
                                }

                                const bool v323 = (v322 == true);
                                bool v414;
                                unsigned char v415;
                                size_t v416;
                                std::int64_t v417;
                                double v418;
                                if (v323)
                                {
                                    v414 = true;
                                    v415 = loop_v311.m_fst;
                                    v416 = loop_v311.m_snd.m_index;
                                    v417 = loop_v311.m_snd.m_offset;
                                    v418 = loop_v311.m_snd.m_distance;
                                }
                                else
                                {
                                    const unsigned char v324 = (v0 | v319);
                                    const size_t v325 = static_cast<size_t>(v324);
                                    const double v326 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v325])));
                                    const double v327 = (v326 - input.m_choice);
                                    const bool v328 = (v327 < 0.0);
                                    double v334;
                                    if (v328)
                                    {
                                        const double v329 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v325])));
                                        const double v330 = (v329 - input.m_choice);
                                        const double v331 = (-v330);
                                        v334 = v331;
                                    }
                                    else
                                    {
                                        const double v332 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v325])));
                                        const double v333 = (v332 - input.m_choice);
                                        v334 = v333;
                                    }

                                    const double v335 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v325])));
                                    const double v336 = (v335 - input.m_choice);
                                    const double v337 = (v336 + 1.0);
                                    const bool v338 = (v337 < 0.0);
                                    double v346;
                                    if (v338)
                                    {
                                        const double v339 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v325])));
                                        const double v340 = (v339 - input.m_choice);
                                        const double v341 = (v340 + 1.0);
                                        const double v342 = (-v341);
                                        v346 = v342;
                                    }
                                    else
                                    {
                                        const double v343 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v325])));
                                        const double v344 = (v343 - input.m_choice);
                                        const double v345 = (v344 + 1.0);
                                        v346 = v345;
                                    }

                                    const bool v347 = (v346 <= v334);
                                    std::int64_t v366;
                                    if (v347)
                                    {
                                        const std::int64_t v348 = CodegenInteger::FromIndex(1);
                                        v366 = v348;
                                    }
                                    else
                                    {
                                        const double v349 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v325])));
                                        const double v350 = (v349 - input.m_choice);
                                        const double v351 = (v350 - 1.0);
                                        const bool v352 = (v351 < 0.0);
                                        double v360;
                                        if (v352)
                                        {
                                            const double v353 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v325])));
                                            const double v354 = (v353 - input.m_choice);
                                            const double v355 = (v354 - 1.0);
                                            const double v356 = (-v355);
                                            v360 = v356;
                                        }
                                        else
                                        {
                                            const double v357 = (v252 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v325])));
                                            const double v358 = (v357 - input.m_choice);
                                            const double v359 = (v358 - 1.0);
                                            v360 = v359;
                                        }

                                        const bool v361 = (v360 < v334);
                                        std::int64_t v365;
                                        if (v361)
                                        {
                                            const std::int64_t v362 = CodegenInteger::FromIndex(1);
                                            const std::int64_t v363 = CodegenInteger::Negate(v362);
                                            v365 = v363;
                                        }
                                        else
                                        {
                                            const std::int64_t v364 = CodegenInteger::FromIndex(0);
                                            v365 = v364;
                                        }

                                        v366 = v365;
                                    }

                                    const double v367 = static_cast<double>(v366);
                                    const double v368 = (v252 + v367);
                                    const double v369 = (v368 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v325])));
                                    const double v370 = (v369 - input.m_choice);
                                    const bool v371 = (v370 < 0.0);
                                    double v381;
                                    if (v371)
                                    {
                                        const double v372 = static_cast<double>(v366);
                                        const double v373 = (v252 + v372);
                                        const double v374 = (v373 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v325])));
                                        const double v375 = (v374 - input.m_choice);
                                        const double v376 = (-v375);
                                        v381 = v376;
                                    }
                                    else
                                    {
                                        const double v377 = static_cast<double>(v366);
                                        const double v378 = (v252 + v377);
                                        const double v379 = (v378 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v325])));
                                        const double v380 = (v379 - input.m_choice);
                                        v381 = v380;
                                    }

                                    const unsigned char v382 = (v0 | v319);
                                    const size_t v383 = static_cast<size_t>(v382);
                                    const bool v384 = (v381 < loop_v311.m_snd.m_distance);
                                    size_t v411;
                                    std::int64_t v412;
                                    double v413;
                                    if (v384)
                                    {
                                        const bool v385 = (loop_v311.m_snd.m_offset == v366);
                                        bool v386;
                                        if (v385)
                                        {
                                            v386 = true;
                                        }
                                        else
                                        {
                                            v386 = false;
                                        }

                                        bool v391;
                                        if (v386)
                                        {
                                            const size_t v387 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v311.m_snd.m_index])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v383])))));
                                            const size_t v388 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v383])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v311.m_snd.m_index])))));
                                            const bool v389 = (v387 == v388);
                                            bool v390;
                                            if (v389)
                                            {
                                                v390 = true;
                                            }
                                            else
                                            {
                                                v390 = false;
                                            }

                                            v391 = v390;
                                        }
                                        else
                                        {
                                            v391 = false;
                                        }

                                        size_t v392;
                                        std::int64_t v393;
                                        double v394;
                                        if (v391)
                                        {
                                            v392 = loop_v311.m_snd.m_index;
                                            v393 = loop_v311.m_snd.m_offset;
                                            v394 = loop_v311.m_snd.m_distance;
                                        }
                                        else
                                        {
                                            v392 = v383;
                                            v393 = v366;
                                            v394 = v381;
                                        }

                                        v411 = v392;
                                        v412 = v393;
                                        v413 = v394;
                                    }
                                    else
                                    {
                                        const bool v395 = (v381 <= loop_v311.m_snd.m_distance);
                                        size_t v408;
                                        std::int64_t v409;
                                        double v410;
                                        if (v395)
                                        {
                                            const bool v396 = (loop_v311.m_snd.m_offset == v366);
                                            bool v397;
                                            if (v396)
                                            {
                                                v397 = true;
                                            }
                                            else
                                            {
                                                v397 = false;
                                            }

                                            bool v404;
                                            if (v397)
                                            {
                                                const size_t v398 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v311.m_snd.m_index])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v383])))));
                                                const size_t v399 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v383])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v311.m_snd.m_index])))));
                                                const bool v400 = (v398 < v399);
                                                bool v401;
                                                if (v400)
                                                {
                                                    v401 = true;
                                                }
                                                else
                                                {
                                                    v401 = false;
                                                }

                                                v404 = v401;
                                            }
                                            else
                                            {
                                                const bool v402 = (loop_v311.m_snd.m_offset < v366);
                                                bool v403;
                                                if (v402)
                                                {
                                                    v403 = true;
                                                }
                                                else
                                                {
                                                    v403 = false;
                                                }

                                                v404 = v403;
                                            }

                                            size_t v405;
                                            std::int64_t v406;
                                            double v407;
                                            if (v404)
                                            {
                                                v405 = v383;
                                                v406 = v366;
                                                v407 = v381;
                                            }
                                            else
                                            {
                                                v405 = loop_v311.m_snd.m_index;
                                                v406 = loop_v311.m_snd.m_offset;
                                                v407 = loop_v311.m_snd.m_distance;
                                            }

                                            v408 = v405;
                                            v409 = v406;
                                            v410 = v407;
                                        }
                                        else
                                        {
                                            v408 = loop_v311.m_snd.m_index;
                                            v409 = loop_v311.m_snd.m_offset;
                                            v410 = loop_v311.m_snd.m_distance;
                                        }

                                        v411 = v408;
                                        v412 = v409;
                                        v413 = v410;
                                    }

                                    v414 = false;
                                    v415 = v319;
                                    v416 = v411;
                                    v417 = v412;
                                    v418 = v413;
                                }

                                loop_v311.m_fst = v415;
                                loop_v311.m_snd.m_index = v416;
                                loop_v311.m_snd.m_offset = v417;
                                loop_v311.m_snd.m_distance = v418;
                                if (v414)
                                {
                                    break;
                                }
                            }

                            const std::int64_t v420 = (v251 + loop_v311.m_snd.m_offset);
                            v508 = v420;
                            v509 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[loop_v311.m_snd.m_index]));
                        }
                        else
                        {
                            const unsigned char v421 = (input.m_sheaf.m_chooser[input.m_voice].m_lens & input.m_slice);
                            [[maybe_unused]] unsigned char loop_v422;
                            loop_v422 = static_cast<unsigned char>(1ULL);
                            for (std::size_t v423 = 0; v423 < 6; ++v423)
                            {
                                const bool v424 = (((static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens) >> v423) & 1u) != 0);
                                const bool v425 = (v424 == true);
                                unsigned char v427;
                                if (v425)
                                {
                                    v427 = loop_v422;
                                }
                                else
                                {
                                    const unsigned char v426 = static_cast<unsigned char>((1 < 7 ? static_cast<unsigned long long>(loop_v422) << 1 : 0ULL) & 127ULL);
                                    v427 = v426;
                                }

                                loop_v422 = v427;
                            }

                            const size_t v428 = static_cast<size_t>(loop_v422);
                            const double v429 = std::floor(input.m_choice);
                            const double v430 = (input.m_choice - v429);
                            const double v431 = static_cast<double>(v428);
                            const double v432 = (v430 * v431);
                            const double v433 = std::floor(v432);
                            const std::int64_t v434 = CodegenInteger::FromFloat(v433);
                            const size_t v435 = CodegenInteger::ToIndex(v434);
                            const size_t v436 = (v428 < 1 ? 0 : v428 - 1);
                            const bool v437 = (v435 <= v436);
                            size_t v446;
                            if (v437)
                            {
                                const double v438 = std::floor(input.m_choice);
                                const double v439 = (input.m_choice - v438);
                                const double v440 = static_cast<double>(v428);
                                const double v441 = (v439 * v440);
                                const double v442 = std::floor(v441);
                                const std::int64_t v443 = CodegenInteger::FromFloat(v442);
                                const size_t v444 = CodegenInteger::ToIndex(v443);
                                v446 = v444;
                            }
                            else
                            {
                                const size_t v445 = (v428 < 1 ? 0 : v428 - 1);
                                v446 = v445;
                            }

                            const size_t v447 = static_cast<size_t>(v421);
                            struct loop_v448_Type
                            {
                                unsigned char m_fst;
                                struct
                                {
                                    size_t m_fst;
                                    size_t m_snd;
                                } m_snd;

                            };

                            [[maybe_unused]] loop_v448_Type loop_v448;
                            loop_v448.m_fst = static_cast<unsigned char>(0ULL);
                            loop_v448.m_snd.m_fst = v446;
                            loop_v448.m_snd.m_snd = v447;
                            for (std::size_t v449 = 0; v449 < 64; ++v449)
                            {
                                const size_t v450 = static_cast<size_t>(loop_v448.m_fst);
                                const unsigned char v451 = static_cast<unsigned char>(input.m_sheaf.m_pitchOrder[v450]);
                                const unsigned char v452 = (input.m_sheaf.m_chooser[input.m_voice].m_lens & v451);
                                const size_t v453 = static_cast<size_t>(v452);
                                const size_t v454 = static_cast<size_t>(v421);
                                const bool v455 = (v453 == v454);
                                bool v456;
                                if (v455)
                                {
                                    v456 = true;
                                }
                                else
                                {
                                    v456 = false;
                                }

                                const bool v457 = (v456 == true);
                                bool v472;
                                unsigned char v473;
                                size_t v474;
                                size_t v475;
                                if (v457)
                                {
                                    const bool v458 = (loop_v448.m_snd.m_fst == 0);
                                    bool v459;
                                    if (v458)
                                    {
                                        v459 = true;
                                    }
                                    else
                                    {
                                        v459 = false;
                                    }

                                    const bool v460 = (v459 == true);
                                    bool v465;
                                    unsigned char v466;
                                    size_t v467;
                                    size_t v468;
                                    if (v460)
                                    {
                                        v465 = true;
                                        v466 = loop_v448.m_fst;
                                        v467 = 0;
                                        v468 = input.m_sheaf.m_pitchOrder[v450];
                                    }
                                    else
                                    {
                                        const size_t v461 = static_cast<size_t>(loop_v448.m_fst);
                                        const size_t v462 = (v461 + 1);
                                        const unsigned char v463 = static_cast<unsigned char>((static_cast<unsigned long long>(v462)) & 63ULL);
                                        const size_t v464 = (loop_v448.m_snd.m_fst < 1 ? 0 : loop_v448.m_snd.m_fst - 1);
                                        v465 = false;
                                        v466 = v463;
                                        v467 = v464;
                                        v468 = loop_v448.m_snd.m_snd;
                                    }

                                    v472 = v465;
                                    v473 = v466;
                                    v474 = v467;
                                    v475 = v468;
                                }
                                else
                                {
                                    const size_t v469 = static_cast<size_t>(loop_v448.m_fst);
                                    const size_t v470 = (v469 + 1);
                                    const unsigned char v471 = static_cast<unsigned char>((static_cast<unsigned long long>(v470)) & 63ULL);
                                    v472 = false;
                                    v473 = v471;
                                    v474 = loop_v448.m_snd.m_fst;
                                    v475 = loop_v448.m_snd.m_snd;
                                }

                                loop_v448.m_fst = v473;
                                loop_v448.m_snd.m_fst = v474;
                                loop_v448.m_snd.m_snd = v475;
                                if (v472)
                                {
                                    break;
                                }
                            }

                            const std::int64_t v476 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[loop_v448.m_snd.m_snd])));
                            const std::int64_t v477 = CodegenInteger::FromIndex(2147483648);
                            const std::int64_t v478 = CodegenInteger::Negate(v477);
                            const std::int64_t v479 = CodegenInteger::FromIndex(2147483647);
                            const double v480 = std::floor(input.m_choice);
                            const std::int64_t v481 = CodegenInteger::FromFloat(v480);
                            const bool v482 = (v479 <= v481);
                            std::int64_t v486;
                            if (v482)
                            {
                                const std::int64_t v483 = CodegenInteger::FromIndex(2147483647);
                                v486 = v483;
                            }
                            else
                            {
                                const double v484 = std::floor(input.m_choice);
                                const std::int64_t v485 = CodegenInteger::FromFloat(v484);
                                v486 = v485;
                            }

                            const bool v487 = (v478 <= v486);
                            std::int64_t v498;
                            if (v487)
                            {
                                const std::int64_t v488 = CodegenInteger::FromIndex(2147483647);
                                const double v489 = std::floor(input.m_choice);
                                const std::int64_t v490 = CodegenInteger::FromFloat(v489);
                                const bool v491 = (v488 <= v490);
                                std::int64_t v495;
                                if (v491)
                                {
                                    const std::int64_t v492 = CodegenInteger::FromIndex(2147483647);
                                    v495 = v492;
                                }
                                else
                                {
                                    const double v493 = std::floor(input.m_choice);
                                    const std::int64_t v494 = CodegenInteger::FromFloat(v493);
                                    v495 = v494;
                                }

                                v498 = v495;
                            }
                            else
                            {
                                const std::int64_t v496 = CodegenInteger::FromIndex(2147483648);
                                const std::int64_t v497 = CodegenInteger::Negate(v496);
                                v498 = v497;
                            }

                            const std::int64_t v499 = (v498 + v476);
                            v508 = v499;
                            v509 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[loop_v448.m_snd.m_snd]));
                        }

                        v518 = v508;
                        v519 = v509;
                    }

                    v528 = v518;
                    v529 = v519;
                }

                v538 = v528;
                v539 = v529;
            }

            v548 = v538;
            v549 = v539;
        }

        const unsigned char v550 = (input.m_sheaf.m_chooser[input.m_voice].m_lens & input.m_slice);
        const size_t v551 = static_cast<size_t>(v550);
        const size_t v552 = static_cast<size_t>(v550);
        const size_t v553 = static_cast<size_t>(v550);
        const std::int64_t v554 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v553])));
        const size_t v555 = static_cast<size_t>(v550);
        std::uint8_t v1216;
        std::uint8_t v1217;
        std::uint8_t v1218;
        std::uint8_t v1219;
        std::uint8_t v1220;
        std::uint8_t v1221;
        size_t v1222;
        size_t v1223;
        std::int64_t v1224;
        double v1225;
        if (input.m_sheaf.m_chooser[input.m_voice].m_strategy == 0u)
        {
            const std::uint8_t v556 = static_cast<std::uint8_t>(0);
            const std::uint8_t v557 = static_cast<std::uint8_t>(0);
            const std::uint8_t v558 = static_cast<std::uint8_t>(0);
            const std::uint8_t v559 = static_cast<std::uint8_t>(0);
            const std::uint8_t v560 = static_cast<std::uint8_t>(0);
            const std::uint8_t v561 = static_cast<std::uint8_t>(0);
            const std::int64_t v562 = CodegenInteger::FromIndex(0);
            v1216 = v556;
            v1217 = v557;
            v1218 = v558;
            v1219 = v559;
            v1220 = v560;
            v1221 = v561;
            v1222 = 1;
            v1223 = 1;
            v1224 = v562;
            v1225 = 0.0;
        }
        else
        {
            std::uint8_t v1206;
            std::uint8_t v1207;
            std::uint8_t v1208;
            std::uint8_t v1209;
            std::uint8_t v1210;
            std::uint8_t v1211;
            size_t v1212;
            size_t v1213;
            std::int64_t v1214;
            double v1215;
            if (input.m_sheaf.m_chooser[input.m_voice].m_strategy == 1u)
            {
                struct loop_v563_Type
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

                [[maybe_unused]] loop_v563_Type loop_v563;
                loop_v563.m_fst = static_cast<unsigned char>(0ULL);
                loop_v563.m_snd.m_selectedSection.m_high[0] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v551]))[0];
                loop_v563.m_snd.m_selectedSection.m_high[1] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v551]))[1];
                loop_v563.m_snd.m_selectedSection.m_high[2] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v551]))[2];
                loop_v563.m_snd.m_selectedSection.m_total[0] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v551]))[0];
                loop_v563.m_snd.m_selectedSection.m_total[1] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v551]))[1];
                loop_v563.m_snd.m_selectedSection.m_total[2] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v551]))[2];
                loop_v563.m_snd.m_value.m_fraction.m_numerator = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v552])));
                loop_v563.m_snd.m_value.m_fraction.m_denominator = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v552])));
                loop_v563.m_snd.m_value.m_octave = v554;
                loop_v563.m_snd.m_value.m_fractionOctaves = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v555]));
                for (std::size_t v564 = 0; v564 < 64; ++v564)
                {
                    const size_t v565 = static_cast<size_t>(loop_v563.m_fst);
                    const size_t v566 = static_cast<size_t>(input.m_sheaf.m_chooser[input.m_voice].m_lens);
                    const size_t v567 = (v566 + 1);
                    const size_t v568 = (v565 + v567);
                    const unsigned char v569 = static_cast<unsigned char>((static_cast<unsigned long long>(v568)) & 63ULL);
                    const unsigned char v570 = static_cast<unsigned char>((~static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens)) & 63ULL);
                    const unsigned char v571 = (v569 & v570);
                    const size_t v572 = static_cast<size_t>(v571);
                    const bool v573 = (v572 == 0);
                    bool v574;
                    if (v573)
                    {
                        v574 = true;
                    }
                    else
                    {
                        v574 = false;
                    }

                    const bool v575 = (v574 == true);
                    bool v604;
                    unsigned char v605;
                    std::uint8_t v606;
                    std::uint8_t v607;
                    std::uint8_t v608;
                    std::uint8_t v609;
                    std::uint8_t v610;
                    std::uint8_t v611;
                    size_t v612;
                    size_t v613;
                    std::int64_t v614;
                    double v615;
                    if (v575)
                    {
                        v604 = true;
                        v605 = loop_v563.m_fst;
                        v606 = loop_v563.m_snd.m_selectedSection.m_high[0];
                        v607 = loop_v563.m_snd.m_selectedSection.m_high[1];
                        v608 = loop_v563.m_snd.m_selectedSection.m_high[2];
                        v609 = loop_v563.m_snd.m_selectedSection.m_total[0];
                        v610 = loop_v563.m_snd.m_selectedSection.m_total[1];
                        v611 = loop_v563.m_snd.m_selectedSection.m_total[2];
                        v612 = loop_v563.m_snd.m_value.m_fraction.m_numerator;
                        v613 = loop_v563.m_snd.m_value.m_fraction.m_denominator;
                        v614 = loop_v563.m_snd.m_value.m_octave;
                        v615 = loop_v563.m_snd.m_value.m_fractionOctaves;
                    }
                    else
                    {
                        const unsigned char v576 = (v550 | v571);
                        const size_t v577 = static_cast<size_t>(v576);
                        const unsigned char v578 = (v550 | v571);
                        const size_t v579 = static_cast<size_t>(v578);
                        const unsigned char v580 = (v550 | v571);
                        const size_t v581 = static_cast<size_t>(v580);
                        const std::int64_t v582 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v581])));
                        const unsigned char v583 = (v550 | v571);
                        const size_t v584 = static_cast<size_t>(v583);
                        const bool v585 = (v582 == loop_v563.m_snd.m_value.m_octave);
                        bool v586;
                        if (v585)
                        {
                            v586 = true;
                        }
                        else
                        {
                            v586 = false;
                        }

                        bool v593;
                        if (v586)
                        {
                            const size_t v587 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v579])))) * static_cast<size_t>(loop_v563.m_snd.m_value.m_fraction.m_denominator));
                            const size_t v588 = (static_cast<size_t>(loop_v563.m_snd.m_value.m_fraction.m_numerator) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v579])))));
                            const bool v589 = (v587 < v588);
                            bool v590;
                            if (v589)
                            {
                                v590 = true;
                            }
                            else
                            {
                                v590 = false;
                            }

                            v593 = v590;
                        }
                        else
                        {
                            const bool v591 = (v582 < loop_v563.m_snd.m_value.m_octave);
                            bool v592;
                            if (v591)
                            {
                                v592 = true;
                            }
                            else
                            {
                                v592 = false;
                            }

                            v593 = v592;
                        }

                        std::uint8_t v594;
                        std::uint8_t v595;
                        std::uint8_t v596;
                        std::uint8_t v597;
                        std::uint8_t v598;
                        std::uint8_t v599;
                        size_t v600;
                        size_t v601;
                        std::int64_t v602;
                        double v603;
                        if (v593)
                        {
                            v594 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v577]))[0];
                            v595 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v577]))[1];
                            v596 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v577]))[2];
                            v597 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v577]))[0];
                            v598 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v577]))[1];
                            v599 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v577]))[2];
                            v600 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v579])));
                            v601 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v579])));
                            v602 = v582;
                            v603 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v584]));
                        }
                        else
                        {
                            v594 = loop_v563.m_snd.m_selectedSection.m_high[0];
                            v595 = loop_v563.m_snd.m_selectedSection.m_high[1];
                            v596 = loop_v563.m_snd.m_selectedSection.m_high[2];
                            v597 = loop_v563.m_snd.m_selectedSection.m_total[0];
                            v598 = loop_v563.m_snd.m_selectedSection.m_total[1];
                            v599 = loop_v563.m_snd.m_selectedSection.m_total[2];
                            v600 = loop_v563.m_snd.m_value.m_fraction.m_numerator;
                            v601 = loop_v563.m_snd.m_value.m_fraction.m_denominator;
                            v602 = loop_v563.m_snd.m_value.m_octave;
                            v603 = loop_v563.m_snd.m_value.m_fractionOctaves;
                        }

                        v604 = false;
                        v605 = v571;
                        v606 = v594;
                        v607 = v595;
                        v608 = v596;
                        v609 = v597;
                        v610 = v598;
                        v611 = v599;
                        v612 = v600;
                        v613 = v601;
                        v614 = v602;
                        v615 = v603;
                    }

                    loop_v563.m_fst = v605;
                    loop_v563.m_snd.m_selectedSection.m_high[0] = v606;
                    loop_v563.m_snd.m_selectedSection.m_high[1] = v607;
                    loop_v563.m_snd.m_selectedSection.m_high[2] = v608;
                    loop_v563.m_snd.m_selectedSection.m_total[0] = v609;
                    loop_v563.m_snd.m_selectedSection.m_total[1] = v610;
                    loop_v563.m_snd.m_selectedSection.m_total[2] = v611;
                    loop_v563.m_snd.m_value.m_fraction.m_numerator = v612;
                    loop_v563.m_snd.m_value.m_fraction.m_denominator = v613;
                    loop_v563.m_snd.m_value.m_octave = v614;
                    loop_v563.m_snd.m_value.m_fractionOctaves = v615;
                    if (v604)
                    {
                        break;
                    }
                }

                v1206 = loop_v563.m_snd.m_selectedSection.m_high[0];
                v1207 = loop_v563.m_snd.m_selectedSection.m_high[1];
                v1208 = loop_v563.m_snd.m_selectedSection.m_high[2];
                v1209 = loop_v563.m_snd.m_selectedSection.m_total[0];
                v1210 = loop_v563.m_snd.m_selectedSection.m_total[1];
                v1211 = loop_v563.m_snd.m_selectedSection.m_total[2];
                v1212 = loop_v563.m_snd.m_value.m_fraction.m_numerator;
                v1213 = loop_v563.m_snd.m_value.m_fraction.m_denominator;
                v1214 = loop_v563.m_snd.m_value.m_octave;
                v1215 = loop_v563.m_snd.m_value.m_fractionOctaves;
            }
            else
            {
                std::uint8_t v1196;
                std::uint8_t v1197;
                std::uint8_t v1198;
                std::uint8_t v1199;
                std::uint8_t v1200;
                std::uint8_t v1201;
                size_t v1202;
                size_t v1203;
                std::int64_t v1204;
                double v1205;
                if (input.m_sheaf.m_chooser[input.m_voice].m_strategy == 2u)
                {
                    const std::uint8_t v616 = static_cast<std::uint8_t>(0);
                    const std::uint8_t v617 = static_cast<std::uint8_t>(0);
                    const std::uint8_t v618 = static_cast<std::uint8_t>(0);
                    const std::uint8_t v619 = static_cast<std::uint8_t>(0);
                    const std::uint8_t v620 = static_cast<std::uint8_t>(0);
                    const std::uint8_t v621 = static_cast<std::uint8_t>(0);
                    const std::int64_t v622 = CodegenInteger::FromIndex(0);
                    v1196 = v616;
                    v1197 = v617;
                    v1198 = v618;
                    v1199 = v619;
                    v1200 = v620;
                    v1201 = v621;
                    v1202 = 1;
                    v1203 = 1;
                    v1204 = v622;
                    v1205 = 0.0;
                }
                else
                {
                    std::uint8_t v1186;
                    std::uint8_t v1187;
                    std::uint8_t v1188;
                    std::uint8_t v1189;
                    std::uint8_t v1190;
                    std::uint8_t v1191;
                    size_t v1192;
                    size_t v1193;
                    std::int64_t v1194;
                    double v1195;
                    if (input.m_sheaf.m_chooser[input.m_voice].m_strategy == 3u)
                    {
                        struct loop_v623_Type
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

                        [[maybe_unused]] loop_v623_Type loop_v623;
                        loop_v623.m_fst = static_cast<unsigned char>(0ULL);
                        loop_v623.m_snd.m_selectedSection.m_high[0] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v551]))[0];
                        loop_v623.m_snd.m_selectedSection.m_high[1] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v551]))[1];
                        loop_v623.m_snd.m_selectedSection.m_high[2] = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v551]))[2];
                        loop_v623.m_snd.m_selectedSection.m_total[0] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v551]))[0];
                        loop_v623.m_snd.m_selectedSection.m_total[1] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v551]))[1];
                        loop_v623.m_snd.m_selectedSection.m_total[2] = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v551]))[2];
                        loop_v623.m_snd.m_value.m_fraction.m_numerator = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v552])));
                        loop_v623.m_snd.m_value.m_fraction.m_denominator = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v552])));
                        loop_v623.m_snd.m_value.m_octave = v554;
                        loop_v623.m_snd.m_value.m_fractionOctaves = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v555]));
                        for (std::size_t v624 = 0; v624 < 64; ++v624)
                        {
                            const size_t v625 = static_cast<size_t>(loop_v623.m_fst);
                            const size_t v626 = static_cast<size_t>(input.m_sheaf.m_chooser[input.m_voice].m_lens);
                            const size_t v627 = (v626 + 1);
                            const size_t v628 = (v625 + v627);
                            const unsigned char v629 = static_cast<unsigned char>((static_cast<unsigned long long>(v628)) & 63ULL);
                            const unsigned char v630 = static_cast<unsigned char>((~static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens)) & 63ULL);
                            const unsigned char v631 = (v629 & v630);
                            const size_t v632 = static_cast<size_t>(v631);
                            const bool v633 = (v632 == 0);
                            bool v634;
                            if (v633)
                            {
                                v634 = true;
                            }
                            else
                            {
                                v634 = false;
                            }

                            const bool v635 = (v634 == true);
                            bool v786;
                            unsigned char v787;
                            std::uint8_t v788;
                            std::uint8_t v789;
                            std::uint8_t v790;
                            std::uint8_t v791;
                            std::uint8_t v792;
                            std::uint8_t v793;
                            size_t v794;
                            size_t v795;
                            std::int64_t v796;
                            double v797;
                            if (v635)
                            {
                                v786 = true;
                                v787 = loop_v623.m_fst;
                                v788 = loop_v623.m_snd.m_selectedSection.m_high[0];
                                v789 = loop_v623.m_snd.m_selectedSection.m_high[1];
                                v790 = loop_v623.m_snd.m_selectedSection.m_high[2];
                                v791 = loop_v623.m_snd.m_selectedSection.m_total[0];
                                v792 = loop_v623.m_snd.m_selectedSection.m_total[1];
                                v793 = loop_v623.m_snd.m_selectedSection.m_total[2];
                                v794 = loop_v623.m_snd.m_value.m_fraction.m_numerator;
                                v795 = loop_v623.m_snd.m_value.m_fraction.m_denominator;
                                v796 = loop_v623.m_snd.m_value.m_octave;
                                v797 = loop_v623.m_snd.m_value.m_fractionOctaves;
                            }
                            else
                            {
                                const unsigned char v636 = (v550 | v631);
                                const size_t v637 = static_cast<size_t>(v636);
                                const std::int64_t v638 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v637])));
                                const double v639 = static_cast<double>(v638);
                                const unsigned char v640 = (v550 | v631);
                                const size_t v641 = static_cast<size_t>(v640);
                                const double v642 = (v639 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v641])));
                                const double v643 = static_cast<double>(v548);
                                const double v644 = (v643 + v549);
                                const double v645 = (input.m_choice + v644);
                                const double v646 = (v642 - v645);
                                const bool v647 = (v646 < 0.0);
                                double v671;
                                if (v647)
                                {
                                    const unsigned char v648 = (v550 | v631);
                                    const size_t v649 = static_cast<size_t>(v648);
                                    const std::int64_t v650 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v649])));
                                    const double v651 = static_cast<double>(v650);
                                    const unsigned char v652 = (v550 | v631);
                                    const size_t v653 = static_cast<size_t>(v652);
                                    const double v654 = (v651 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v653])));
                                    const double v655 = static_cast<double>(v548);
                                    const double v656 = (v655 + v549);
                                    const double v657 = (input.m_choice + v656);
                                    const double v658 = (v654 - v657);
                                    const double v659 = (-v658);
                                    v671 = v659;
                                }
                                else
                                {
                                    const unsigned char v660 = (v550 | v631);
                                    const size_t v661 = static_cast<size_t>(v660);
                                    const std::int64_t v662 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v661])));
                                    const double v663 = static_cast<double>(v662);
                                    const unsigned char v664 = (v550 | v631);
                                    const size_t v665 = static_cast<size_t>(v664);
                                    const double v666 = (v663 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v665])));
                                    const double v667 = static_cast<double>(v548);
                                    const double v668 = (v667 + v549);
                                    const double v669 = (input.m_choice + v668);
                                    const double v670 = (v666 - v669);
                                    v671 = v670;
                                }

                                const double v672 = static_cast<double>(loop_v623.m_snd.m_value.m_octave);
                                const double v673 = (v672 + loop_v623.m_snd.m_value.m_fractionOctaves);
                                const double v674 = static_cast<double>(v548);
                                const double v675 = (v674 + v549);
                                const double v676 = (input.m_choice + v675);
                                const double v677 = (v673 - v676);
                                const bool v678 = (v677 < 0.0);
                                double v692;
                                if (v678)
                                {
                                    const double v679 = static_cast<double>(loop_v623.m_snd.m_value.m_octave);
                                    const double v680 = (v679 + loop_v623.m_snd.m_value.m_fractionOctaves);
                                    const double v681 = static_cast<double>(v548);
                                    const double v682 = (v681 + v549);
                                    const double v683 = (input.m_choice + v682);
                                    const double v684 = (v680 - v683);
                                    const double v685 = (-v684);
                                    v692 = v685;
                                }
                                else
                                {
                                    const double v686 = static_cast<double>(loop_v623.m_snd.m_value.m_octave);
                                    const double v687 = (v686 + loop_v623.m_snd.m_value.m_fractionOctaves);
                                    const double v688 = static_cast<double>(v548);
                                    const double v689 = (v688 + v549);
                                    const double v690 = (input.m_choice + v689);
                                    const double v691 = (v687 - v690);
                                    v692 = v691;
                                }

                                const unsigned char v693 = (v550 | v631);
                                const size_t v694 = static_cast<size_t>(v693);
                                const std::int64_t v695 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v694])));
                                const bool v696 = (loop_v623.m_snd.m_value.m_octave == v695);
                                bool v697;
                                if (v696)
                                {
                                    v697 = true;
                                }
                                else
                                {
                                    v697 = false;
                                }

                                bool v711;
                                if (v697)
                                {
                                    const unsigned char v698 = (v550 | v631);
                                    const size_t v699 = static_cast<size_t>(v698);
                                    const size_t v700 = (static_cast<size_t>(loop_v623.m_snd.m_value.m_fraction.m_numerator) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v699])))));
                                    const unsigned char v701 = (v550 | v631);
                                    const size_t v702 = static_cast<size_t>(v701);
                                    const size_t v703 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v702])))) * static_cast<size_t>(loop_v623.m_snd.m_value.m_fraction.m_denominator));
                                    const bool v704 = (v700 < v703);
                                    bool v705;
                                    if (v704)
                                    {
                                        v705 = true;
                                    }
                                    else
                                    {
                                        v705 = false;
                                    }

                                    v711 = v705;
                                }
                                else
                                {
                                    const unsigned char v706 = (v550 | v631);
                                    const size_t v707 = static_cast<size_t>(v706);
                                    const std::int64_t v708 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v707])));
                                    const bool v709 = (loop_v623.m_snd.m_value.m_octave < v708);
                                    bool v710;
                                    if (v709)
                                    {
                                        v710 = true;
                                    }
                                    else
                                    {
                                        v710 = false;
                                    }

                                    v711 = v710;
                                }

                                std::uint8_t v776;
                                std::uint8_t v777;
                                std::uint8_t v778;
                                std::uint8_t v779;
                                std::uint8_t v780;
                                std::uint8_t v781;
                                size_t v782;
                                size_t v783;
                                std::int64_t v784;
                                double v785;
                                if (v711)
                                {
                                    const bool v712 = (v671 <= v692);
                                    std::uint8_t v722;
                                    std::uint8_t v723;
                                    std::uint8_t v724;
                                    std::uint8_t v725;
                                    std::uint8_t v726;
                                    std::uint8_t v727;
                                    size_t v728;
                                    size_t v729;
                                    std::int64_t v730;
                                    double v731;
                                    if (v712)
                                    {
                                        const unsigned char v713 = (v550 | v631);
                                        const size_t v714 = static_cast<size_t>(v713);
                                        const unsigned char v715 = (v550 | v631);
                                        const size_t v716 = static_cast<size_t>(v715);
                                        const unsigned char v717 = (v550 | v631);
                                        const size_t v718 = static_cast<size_t>(v717);
                                        const std::int64_t v719 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v718])));
                                        const unsigned char v720 = (v550 | v631);
                                        const size_t v721 = static_cast<size_t>(v720);
                                        v722 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v714]))[0];
                                        v723 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v714]))[1];
                                        v724 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v714]))[2];
                                        v725 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v714]))[0];
                                        v726 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v714]))[1];
                                        v727 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v714]))[2];
                                        v728 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v716])));
                                        v729 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v716])));
                                        v730 = v719;
                                        v731 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v721]));
                                    }
                                    else
                                    {
                                        v722 = loop_v623.m_snd.m_selectedSection.m_high[0];
                                        v723 = loop_v623.m_snd.m_selectedSection.m_high[1];
                                        v724 = loop_v623.m_snd.m_selectedSection.m_high[2];
                                        v725 = loop_v623.m_snd.m_selectedSection.m_total[0];
                                        v726 = loop_v623.m_snd.m_selectedSection.m_total[1];
                                        v727 = loop_v623.m_snd.m_selectedSection.m_total[2];
                                        v728 = loop_v623.m_snd.m_value.m_fraction.m_numerator;
                                        v729 = loop_v623.m_snd.m_value.m_fraction.m_denominator;
                                        v730 = loop_v623.m_snd.m_value.m_octave;
                                        v731 = loop_v623.m_snd.m_value.m_fractionOctaves;
                                    }

                                    v776 = v722;
                                    v777 = v723;
                                    v778 = v724;
                                    v779 = v725;
                                    v780 = v726;
                                    v781 = v727;
                                    v782 = v728;
                                    v783 = v729;
                                    v784 = v730;
                                    v785 = v731;
                                }
                                else
                                {
                                    const bool v732 = (v671 < v692);
                                    std::uint8_t v766;
                                    std::uint8_t v767;
                                    std::uint8_t v768;
                                    std::uint8_t v769;
                                    std::uint8_t v770;
                                    std::uint8_t v771;
                                    size_t v772;
                                    size_t v773;
                                    std::int64_t v774;
                                    double v775;
                                    if (v732)
                                    {
                                        const unsigned char v733 = (v550 | v631);
                                        const size_t v734 = static_cast<size_t>(v733);
                                        const std::int64_t v735 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v734])));
                                        const bool v736 = (loop_v623.m_snd.m_value.m_octave == v735);
                                        bool v737;
                                        if (v736)
                                        {
                                            v737 = true;
                                        }
                                        else
                                        {
                                            v737 = false;
                                        }

                                        bool v746;
                                        if (v737)
                                        {
                                            const unsigned char v738 = (v550 | v631);
                                            const size_t v739 = static_cast<size_t>(v738);
                                            const size_t v740 = (static_cast<size_t>(loop_v623.m_snd.m_value.m_fraction.m_numerator) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v739])))));
                                            const unsigned char v741 = (v550 | v631);
                                            const size_t v742 = static_cast<size_t>(v741);
                                            const size_t v743 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v742])))) * static_cast<size_t>(loop_v623.m_snd.m_value.m_fraction.m_denominator));
                                            const bool v744 = (v740 == v743);
                                            bool v745;
                                            if (v744)
                                            {
                                                v745 = true;
                                            }
                                            else
                                            {
                                                v745 = false;
                                            }

                                            v746 = v745;
                                        }
                                        else
                                        {
                                            v746 = false;
                                        }

                                        std::uint8_t v756;
                                        std::uint8_t v757;
                                        std::uint8_t v758;
                                        std::uint8_t v759;
                                        std::uint8_t v760;
                                        std::uint8_t v761;
                                        size_t v762;
                                        size_t v763;
                                        std::int64_t v764;
                                        double v765;
                                        if (v746)
                                        {
                                            v756 = loop_v623.m_snd.m_selectedSection.m_high[0];
                                            v757 = loop_v623.m_snd.m_selectedSection.m_high[1];
                                            v758 = loop_v623.m_snd.m_selectedSection.m_high[2];
                                            v759 = loop_v623.m_snd.m_selectedSection.m_total[0];
                                            v760 = loop_v623.m_snd.m_selectedSection.m_total[1];
                                            v761 = loop_v623.m_snd.m_selectedSection.m_total[2];
                                            v762 = loop_v623.m_snd.m_value.m_fraction.m_numerator;
                                            v763 = loop_v623.m_snd.m_value.m_fraction.m_denominator;
                                            v764 = loop_v623.m_snd.m_value.m_octave;
                                            v765 = loop_v623.m_snd.m_value.m_fractionOctaves;
                                        }
                                        else
                                        {
                                            const unsigned char v747 = (v550 | v631);
                                            const size_t v748 = static_cast<size_t>(v747);
                                            const unsigned char v749 = (v550 | v631);
                                            const size_t v750 = static_cast<size_t>(v749);
                                            const unsigned char v751 = (v550 | v631);
                                            const size_t v752 = static_cast<size_t>(v751);
                                            const std::int64_t v753 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[v752])));
                                            const unsigned char v754 = (v550 | v631);
                                            const size_t v755 = static_cast<size_t>(v754);
                                            v756 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v748]))[0];
                                            v757 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v748]))[1];
                                            v758 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[v748]))[2];
                                            v759 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v748]))[0];
                                            v760 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v748]))[1];
                                            v761 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[v748]))[2];
                                            v762 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v750])));
                                            v763 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v750])));
                                            v764 = v753;
                                            v765 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[v755]));
                                        }

                                        v766 = v756;
                                        v767 = v757;
                                        v768 = v758;
                                        v769 = v759;
                                        v770 = v760;
                                        v771 = v761;
                                        v772 = v762;
                                        v773 = v763;
                                        v774 = v764;
                                        v775 = v765;
                                    }
                                    else
                                    {
                                        v766 = loop_v623.m_snd.m_selectedSection.m_high[0];
                                        v767 = loop_v623.m_snd.m_selectedSection.m_high[1];
                                        v768 = loop_v623.m_snd.m_selectedSection.m_high[2];
                                        v769 = loop_v623.m_snd.m_selectedSection.m_total[0];
                                        v770 = loop_v623.m_snd.m_selectedSection.m_total[1];
                                        v771 = loop_v623.m_snd.m_selectedSection.m_total[2];
                                        v772 = loop_v623.m_snd.m_value.m_fraction.m_numerator;
                                        v773 = loop_v623.m_snd.m_value.m_fraction.m_denominator;
                                        v774 = loop_v623.m_snd.m_value.m_octave;
                                        v775 = loop_v623.m_snd.m_value.m_fractionOctaves;
                                    }

                                    v776 = v766;
                                    v777 = v767;
                                    v778 = v768;
                                    v779 = v769;
                                    v780 = v770;
                                    v781 = v771;
                                    v782 = v772;
                                    v783 = v773;
                                    v784 = v774;
                                    v785 = v775;
                                }

                                v786 = false;
                                v787 = v631;
                                v788 = v776;
                                v789 = v777;
                                v790 = v778;
                                v791 = v779;
                                v792 = v780;
                                v793 = v781;
                                v794 = v782;
                                v795 = v783;
                                v796 = v784;
                                v797 = v785;
                            }

                            loop_v623.m_fst = v787;
                            loop_v623.m_snd.m_selectedSection.m_high[0] = v788;
                            loop_v623.m_snd.m_selectedSection.m_high[1] = v789;
                            loop_v623.m_snd.m_selectedSection.m_high[2] = v790;
                            loop_v623.m_snd.m_selectedSection.m_total[0] = v791;
                            loop_v623.m_snd.m_selectedSection.m_total[1] = v792;
                            loop_v623.m_snd.m_selectedSection.m_total[2] = v793;
                            loop_v623.m_snd.m_value.m_fraction.m_numerator = v794;
                            loop_v623.m_snd.m_value.m_fraction.m_denominator = v795;
                            loop_v623.m_snd.m_value.m_octave = v796;
                            loop_v623.m_snd.m_value.m_fractionOctaves = v797;
                            if (v786)
                            {
                                break;
                            }
                        }

                        v1186 = loop_v623.m_snd.m_selectedSection.m_high[0];
                        v1187 = loop_v623.m_snd.m_selectedSection.m_high[1];
                        v1188 = loop_v623.m_snd.m_selectedSection.m_high[2];
                        v1189 = loop_v623.m_snd.m_selectedSection.m_total[0];
                        v1190 = loop_v623.m_snd.m_selectedSection.m_total[1];
                        v1191 = loop_v623.m_snd.m_selectedSection.m_total[2];
                        v1192 = loop_v623.m_snd.m_value.m_fraction.m_numerator;
                        v1193 = loop_v623.m_snd.m_value.m_fraction.m_denominator;
                        v1194 = loop_v623.m_snd.m_value.m_octave;
                        v1195 = loop_v623.m_snd.m_value.m_fractionOctaves;
                    }
                    else
                    {
                        std::uint8_t v1176;
                        std::uint8_t v1177;
                        std::uint8_t v1178;
                        std::uint8_t v1179;
                        std::uint8_t v1180;
                        std::uint8_t v1181;
                        size_t v1182;
                        size_t v1183;
                        std::int64_t v1184;
                        double v1185;
                        if (input.m_sheaf.m_chooser[input.m_voice].m_strategy == 4u)
                        {
                            const std::int64_t v798 = CodegenInteger::FromIndex(2147483648);
                            const std::int64_t v799 = CodegenInteger::Negate(v798);
                            const std::int64_t v800 = CodegenInteger::FromIndex(2147483647);
                            const double v801 = static_cast<double>(v548);
                            const double v802 = (v801 + v549);
                            const double v803 = (input.m_choice + v802);
                            const double v804 = std::floor(v803);
                            const std::int64_t v805 = CodegenInteger::FromFloat(v804);
                            const bool v806 = (v800 <= v805);
                            std::int64_t v813;
                            if (v806)
                            {
                                const std::int64_t v807 = CodegenInteger::FromIndex(2147483647);
                                v813 = v807;
                            }
                            else
                            {
                                const double v808 = static_cast<double>(v548);
                                const double v809 = (v808 + v549);
                                const double v810 = (input.m_choice + v809);
                                const double v811 = std::floor(v810);
                                const std::int64_t v812 = CodegenInteger::FromFloat(v811);
                                v813 = v812;
                            }

                            const bool v814 = (v799 <= v813);
                            std::int64_t v831;
                            if (v814)
                            {
                                const std::int64_t v815 = CodegenInteger::FromIndex(2147483647);
                                const double v816 = static_cast<double>(v548);
                                const double v817 = (v816 + v549);
                                const double v818 = (input.m_choice + v817);
                                const double v819 = std::floor(v818);
                                const std::int64_t v820 = CodegenInteger::FromFloat(v819);
                                const bool v821 = (v815 <= v820);
                                std::int64_t v828;
                                if (v821)
                                {
                                    const std::int64_t v822 = CodegenInteger::FromIndex(2147483647);
                                    v828 = v822;
                                }
                                else
                                {
                                    const double v823 = static_cast<double>(v548);
                                    const double v824 = (v823 + v549);
                                    const double v825 = (input.m_choice + v824);
                                    const double v826 = std::floor(v825);
                                    const std::int64_t v827 = CodegenInteger::FromFloat(v826);
                                    v828 = v827;
                                }

                                v831 = v828;
                            }
                            else
                            {
                                const std::int64_t v829 = CodegenInteger::FromIndex(2147483648);
                                const std::int64_t v830 = CodegenInteger::Negate(v829);
                                v831 = v830;
                            }

                            const double v832 = static_cast<double>(v831);
                            const size_t v833 = static_cast<size_t>(v550);
                            const double v834 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v833])));
                            const double v835 = static_cast<double>(v548);
                            const double v836 = (v835 + v549);
                            const double v837 = (input.m_choice + v836);
                            const double v838 = (v834 - v837);
                            const bool v839 = (v838 < 0.0);
                            double v851;
                            if (v839)
                            {
                                const double v840 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v833])));
                                const double v841 = static_cast<double>(v548);
                                const double v842 = (v841 + v549);
                                const double v843 = (input.m_choice + v842);
                                const double v844 = (v840 - v843);
                                const double v845 = (-v844);
                                v851 = v845;
                            }
                            else
                            {
                                const double v846 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v833])));
                                const double v847 = static_cast<double>(v548);
                                const double v848 = (v847 + v549);
                                const double v849 = (input.m_choice + v848);
                                const double v850 = (v846 - v849);
                                v851 = v850;
                            }

                            const double v852 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v833])));
                            const double v853 = static_cast<double>(v548);
                            const double v854 = (v853 + v549);
                            const double v855 = (input.m_choice + v854);
                            const double v856 = (v852 - v855);
                            const double v857 = (v856 + 1.0);
                            const bool v858 = (v857 < 0.0);
                            double v872;
                            if (v858)
                            {
                                const double v859 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v833])));
                                const double v860 = static_cast<double>(v548);
                                const double v861 = (v860 + v549);
                                const double v862 = (input.m_choice + v861);
                                const double v863 = (v859 - v862);
                                const double v864 = (v863 + 1.0);
                                const double v865 = (-v864);
                                v872 = v865;
                            }
                            else
                            {
                                const double v866 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v833])));
                                const double v867 = static_cast<double>(v548);
                                const double v868 = (v867 + v549);
                                const double v869 = (input.m_choice + v868);
                                const double v870 = (v866 - v869);
                                const double v871 = (v870 + 1.0);
                                v872 = v871;
                            }

                            const bool v873 = (v872 <= v851);
                            std::int64_t v901;
                            if (v873)
                            {
                                const std::int64_t v874 = CodegenInteger::FromIndex(1);
                                v901 = v874;
                            }
                            else
                            {
                                const double v875 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v833])));
                                const double v876 = static_cast<double>(v548);
                                const double v877 = (v876 + v549);
                                const double v878 = (input.m_choice + v877);
                                const double v879 = (v875 - v878);
                                const double v880 = (v879 - 1.0);
                                const bool v881 = (v880 < 0.0);
                                double v895;
                                if (v881)
                                {
                                    const double v882 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v833])));
                                    const double v883 = static_cast<double>(v548);
                                    const double v884 = (v883 + v549);
                                    const double v885 = (input.m_choice + v884);
                                    const double v886 = (v882 - v885);
                                    const double v887 = (v886 - 1.0);
                                    const double v888 = (-v887);
                                    v895 = v888;
                                }
                                else
                                {
                                    const double v889 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v833])));
                                    const double v890 = static_cast<double>(v548);
                                    const double v891 = (v890 + v549);
                                    const double v892 = (input.m_choice + v891);
                                    const double v893 = (v889 - v892);
                                    const double v894 = (v893 - 1.0);
                                    v895 = v894;
                                }

                                const bool v896 = (v895 < v851);
                                std::int64_t v900;
                                if (v896)
                                {
                                    const std::int64_t v897 = CodegenInteger::FromIndex(1);
                                    const std::int64_t v898 = CodegenInteger::Negate(v897);
                                    v900 = v898;
                                }
                                else
                                {
                                    const std::int64_t v899 = CodegenInteger::FromIndex(0);
                                    v900 = v899;
                                }

                                v901 = v900;
                            }

                            const double v902 = static_cast<double>(v901);
                            const double v903 = (v832 + v902);
                            const double v904 = (v903 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v833])));
                            const double v905 = static_cast<double>(v548);
                            const double v906 = (v905 + v549);
                            const double v907 = (input.m_choice + v906);
                            const double v908 = (v904 - v907);
                            const bool v909 = (v908 < 0.0);
                            double v925;
                            if (v909)
                            {
                                const double v910 = static_cast<double>(v901);
                                const double v911 = (v832 + v910);
                                const double v912 = (v911 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v833])));
                                const double v913 = static_cast<double>(v548);
                                const double v914 = (v913 + v549);
                                const double v915 = (input.m_choice + v914);
                                const double v916 = (v912 - v915);
                                const double v917 = (-v916);
                                v925 = v917;
                            }
                            else
                            {
                                const double v918 = static_cast<double>(v901);
                                const double v919 = (v832 + v918);
                                const double v920 = (v919 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v833])));
                                const double v921 = static_cast<double>(v548);
                                const double v922 = (v921 + v549);
                                const double v923 = (input.m_choice + v922);
                                const double v924 = (v920 - v923);
                                v925 = v924;
                            }

                            const size_t v926 = static_cast<size_t>(v550);
                            struct loop_v927_Type
                            {
                                unsigned char m_fst;
                                struct
                                {
                                    size_t m_index;
                                    std::int64_t m_offset;
                                    double m_distance;
                                } m_snd;

                            };

                            [[maybe_unused]] loop_v927_Type loop_v927;
                            loop_v927.m_fst = static_cast<unsigned char>(0ULL);
                            loop_v927.m_snd.m_index = v926;
                            loop_v927.m_snd.m_offset = v901;
                            loop_v927.m_snd.m_distance = v925;
                            for (std::size_t v928 = 0; v928 < 64; ++v928)
                            {
                                const size_t v929 = static_cast<size_t>(loop_v927.m_fst);
                                const size_t v930 = static_cast<size_t>(input.m_sheaf.m_chooser[input.m_voice].m_lens);
                                const size_t v931 = (v930 + 1);
                                const size_t v932 = (v929 + v931);
                                const unsigned char v933 = static_cast<unsigned char>((static_cast<unsigned long long>(v932)) & 63ULL);
                                const unsigned char v934 = static_cast<unsigned char>((~static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens)) & 63ULL);
                                const unsigned char v935 = (v933 & v934);
                                const size_t v936 = static_cast<size_t>(v935);
                                const bool v937 = (v936 == 0);
                                bool v938;
                                if (v937)
                                {
                                    v938 = true;
                                }
                                else
                                {
                                    v938 = false;
                                }

                                const bool v939 = (v938 == true);
                                bool v1066;
                                unsigned char v1067;
                                size_t v1068;
                                std::int64_t v1069;
                                double v1070;
                                if (v939)
                                {
                                    v1066 = true;
                                    v1067 = loop_v927.m_fst;
                                    v1068 = loop_v927.m_snd.m_index;
                                    v1069 = loop_v927.m_snd.m_offset;
                                    v1070 = loop_v927.m_snd.m_distance;
                                }
                                else
                                {
                                    const unsigned char v940 = (v550 | v935);
                                    const size_t v941 = static_cast<size_t>(v940);
                                    const double v942 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v941])));
                                    const double v943 = static_cast<double>(v548);
                                    const double v944 = (v943 + v549);
                                    const double v945 = (input.m_choice + v944);
                                    const double v946 = (v942 - v945);
                                    const bool v947 = (v946 < 0.0);
                                    double v959;
                                    if (v947)
                                    {
                                        const double v948 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v941])));
                                        const double v949 = static_cast<double>(v548);
                                        const double v950 = (v949 + v549);
                                        const double v951 = (input.m_choice + v950);
                                        const double v952 = (v948 - v951);
                                        const double v953 = (-v952);
                                        v959 = v953;
                                    }
                                    else
                                    {
                                        const double v954 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v941])));
                                        const double v955 = static_cast<double>(v548);
                                        const double v956 = (v955 + v549);
                                        const double v957 = (input.m_choice + v956);
                                        const double v958 = (v954 - v957);
                                        v959 = v958;
                                    }

                                    const double v960 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v941])));
                                    const double v961 = static_cast<double>(v548);
                                    const double v962 = (v961 + v549);
                                    const double v963 = (input.m_choice + v962);
                                    const double v964 = (v960 - v963);
                                    const double v965 = (v964 + 1.0);
                                    const bool v966 = (v965 < 0.0);
                                    double v980;
                                    if (v966)
                                    {
                                        const double v967 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v941])));
                                        const double v968 = static_cast<double>(v548);
                                        const double v969 = (v968 + v549);
                                        const double v970 = (input.m_choice + v969);
                                        const double v971 = (v967 - v970);
                                        const double v972 = (v971 + 1.0);
                                        const double v973 = (-v972);
                                        v980 = v973;
                                    }
                                    else
                                    {
                                        const double v974 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v941])));
                                        const double v975 = static_cast<double>(v548);
                                        const double v976 = (v975 + v549);
                                        const double v977 = (input.m_choice + v976);
                                        const double v978 = (v974 - v977);
                                        const double v979 = (v978 + 1.0);
                                        v980 = v979;
                                    }

                                    const bool v981 = (v980 <= v959);
                                    std::int64_t v1009;
                                    if (v981)
                                    {
                                        const std::int64_t v982 = CodegenInteger::FromIndex(1);
                                        v1009 = v982;
                                    }
                                    else
                                    {
                                        const double v983 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v941])));
                                        const double v984 = static_cast<double>(v548);
                                        const double v985 = (v984 + v549);
                                        const double v986 = (input.m_choice + v985);
                                        const double v987 = (v983 - v986);
                                        const double v988 = (v987 - 1.0);
                                        const bool v989 = (v988 < 0.0);
                                        double v1003;
                                        if (v989)
                                        {
                                            const double v990 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v941])));
                                            const double v991 = static_cast<double>(v548);
                                            const double v992 = (v991 + v549);
                                            const double v993 = (input.m_choice + v992);
                                            const double v994 = (v990 - v993);
                                            const double v995 = (v994 - 1.0);
                                            const double v996 = (-v995);
                                            v1003 = v996;
                                        }
                                        else
                                        {
                                            const double v997 = (v832 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v941])));
                                            const double v998 = static_cast<double>(v548);
                                            const double v999 = (v998 + v549);
                                            const double v1000 = (input.m_choice + v999);
                                            const double v1001 = (v997 - v1000);
                                            const double v1002 = (v1001 - 1.0);
                                            v1003 = v1002;
                                        }

                                        const bool v1004 = (v1003 < v959);
                                        std::int64_t v1008;
                                        if (v1004)
                                        {
                                            const std::int64_t v1005 = CodegenInteger::FromIndex(1);
                                            const std::int64_t v1006 = CodegenInteger::Negate(v1005);
                                            v1008 = v1006;
                                        }
                                        else
                                        {
                                            const std::int64_t v1007 = CodegenInteger::FromIndex(0);
                                            v1008 = v1007;
                                        }

                                        v1009 = v1008;
                                    }

                                    const double v1010 = static_cast<double>(v1009);
                                    const double v1011 = (v832 + v1010);
                                    const double v1012 = (v1011 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v941])));
                                    const double v1013 = static_cast<double>(v548);
                                    const double v1014 = (v1013 + v549);
                                    const double v1015 = (input.m_choice + v1014);
                                    const double v1016 = (v1012 - v1015);
                                    const bool v1017 = (v1016 < 0.0);
                                    double v1033;
                                    if (v1017)
                                    {
                                        const double v1018 = static_cast<double>(v1009);
                                        const double v1019 = (v832 + v1018);
                                        const double v1020 = (v1019 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v941])));
                                        const double v1021 = static_cast<double>(v548);
                                        const double v1022 = (v1021 + v549);
                                        const double v1023 = (input.m_choice + v1022);
                                        const double v1024 = (v1020 - v1023);
                                        const double v1025 = (-v1024);
                                        v1033 = v1025;
                                    }
                                    else
                                    {
                                        const double v1026 = static_cast<double>(v1009);
                                        const double v1027 = (v832 + v1026);
                                        const double v1028 = (v1027 + std::get<2>(std::get<1>(input.m_sheaf.m_entries[v941])));
                                        const double v1029 = static_cast<double>(v548);
                                        const double v1030 = (v1029 + v549);
                                        const double v1031 = (input.m_choice + v1030);
                                        const double v1032 = (v1028 - v1031);
                                        v1033 = v1032;
                                    }

                                    const unsigned char v1034 = (v550 | v935);
                                    const size_t v1035 = static_cast<size_t>(v1034);
                                    const bool v1036 = (v1033 < loop_v927.m_snd.m_distance);
                                    size_t v1063;
                                    std::int64_t v1064;
                                    double v1065;
                                    if (v1036)
                                    {
                                        const bool v1037 = (loop_v927.m_snd.m_offset == v1009);
                                        bool v1038;
                                        if (v1037)
                                        {
                                            v1038 = true;
                                        }
                                        else
                                        {
                                            v1038 = false;
                                        }

                                        bool v1043;
                                        if (v1038)
                                        {
                                            const size_t v1039 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v927.m_snd.m_index])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v1035])))));
                                            const size_t v1040 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v1035])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v927.m_snd.m_index])))));
                                            const bool v1041 = (v1039 == v1040);
                                            bool v1042;
                                            if (v1041)
                                            {
                                                v1042 = true;
                                            }
                                            else
                                            {
                                                v1042 = false;
                                            }

                                            v1043 = v1042;
                                        }
                                        else
                                        {
                                            v1043 = false;
                                        }

                                        size_t v1044;
                                        std::int64_t v1045;
                                        double v1046;
                                        if (v1043)
                                        {
                                            v1044 = loop_v927.m_snd.m_index;
                                            v1045 = loop_v927.m_snd.m_offset;
                                            v1046 = loop_v927.m_snd.m_distance;
                                        }
                                        else
                                        {
                                            v1044 = v1035;
                                            v1045 = v1009;
                                            v1046 = v1033;
                                        }

                                        v1063 = v1044;
                                        v1064 = v1045;
                                        v1065 = v1046;
                                    }
                                    else
                                    {
                                        const bool v1047 = (v1033 <= loop_v927.m_snd.m_distance);
                                        size_t v1060;
                                        std::int64_t v1061;
                                        double v1062;
                                        if (v1047)
                                        {
                                            const bool v1048 = (loop_v927.m_snd.m_offset == v1009);
                                            bool v1049;
                                            if (v1048)
                                            {
                                                v1049 = true;
                                            }
                                            else
                                            {
                                                v1049 = false;
                                            }

                                            bool v1056;
                                            if (v1049)
                                            {
                                                const size_t v1050 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v927.m_snd.m_index])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v1035])))));
                                                const size_t v1051 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[v1035])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v927.m_snd.m_index])))));
                                                const bool v1052 = (v1050 < v1051);
                                                bool v1053;
                                                if (v1052)
                                                {
                                                    v1053 = true;
                                                }
                                                else
                                                {
                                                    v1053 = false;
                                                }

                                                v1056 = v1053;
                                            }
                                            else
                                            {
                                                const bool v1054 = (loop_v927.m_snd.m_offset < v1009);
                                                bool v1055;
                                                if (v1054)
                                                {
                                                    v1055 = true;
                                                }
                                                else
                                                {
                                                    v1055 = false;
                                                }

                                                v1056 = v1055;
                                            }

                                            size_t v1057;
                                            std::int64_t v1058;
                                            double v1059;
                                            if (v1056)
                                            {
                                                v1057 = v1035;
                                                v1058 = v1009;
                                                v1059 = v1033;
                                            }
                                            else
                                            {
                                                v1057 = loop_v927.m_snd.m_index;
                                                v1058 = loop_v927.m_snd.m_offset;
                                                v1059 = loop_v927.m_snd.m_distance;
                                            }

                                            v1060 = v1057;
                                            v1061 = v1058;
                                            v1062 = v1059;
                                        }
                                        else
                                        {
                                            v1060 = loop_v927.m_snd.m_index;
                                            v1061 = loop_v927.m_snd.m_offset;
                                            v1062 = loop_v927.m_snd.m_distance;
                                        }

                                        v1063 = v1060;
                                        v1064 = v1061;
                                        v1065 = v1062;
                                    }

                                    v1066 = false;
                                    v1067 = v935;
                                    v1068 = v1063;
                                    v1069 = v1064;
                                    v1070 = v1065;
                                }

                                loop_v927.m_fst = v1067;
                                loop_v927.m_snd.m_index = v1068;
                                loop_v927.m_snd.m_offset = v1069;
                                loop_v927.m_snd.m_distance = v1070;
                                if (v1066)
                                {
                                    break;
                                }
                            }

                            const std::int64_t v1072 = (v831 + loop_v927.m_snd.m_offset);
                            v1176 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[loop_v927.m_snd.m_index]))[0];
                            v1177 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[loop_v927.m_snd.m_index]))[1];
                            v1178 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[loop_v927.m_snd.m_index]))[2];
                            v1179 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[loop_v927.m_snd.m_index]))[0];
                            v1180 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[loop_v927.m_snd.m_index]))[1];
                            v1181 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[loop_v927.m_snd.m_index]))[2];
                            v1182 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v927.m_snd.m_index])));
                            v1183 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v927.m_snd.m_index])));
                            v1184 = v1072;
                            v1185 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[loop_v927.m_snd.m_index]));
                        }
                        else
                        {
                            const unsigned char v1073 = (input.m_sheaf.m_chooser[input.m_voice].m_lens & input.m_slice);
                            [[maybe_unused]] unsigned char loop_v1074;
                            loop_v1074 = static_cast<unsigned char>(1ULL);
                            for (std::size_t v1075 = 0; v1075 < 6; ++v1075)
                            {
                                const bool v1076 = (((static_cast<unsigned long long>(input.m_sheaf.m_chooser[input.m_voice].m_lens) >> v1075) & 1u) != 0);
                                const bool v1077 = (v1076 == true);
                                unsigned char v1079;
                                if (v1077)
                                {
                                    v1079 = loop_v1074;
                                }
                                else
                                {
                                    const unsigned char v1078 = static_cast<unsigned char>((1 < 7 ? static_cast<unsigned long long>(loop_v1074) << 1 : 0ULL) & 127ULL);
                                    v1079 = v1078;
                                }

                                loop_v1074 = v1079;
                            }

                            const size_t v1080 = static_cast<size_t>(loop_v1074);
                            const double v1081 = static_cast<double>(v548);
                            const double v1082 = (v1081 + v549);
                            const double v1083 = (input.m_choice + v1082);
                            const double v1084 = static_cast<double>(v548);
                            const double v1085 = (v1084 + v549);
                            const double v1086 = (input.m_choice + v1085);
                            const double v1087 = std::floor(v1086);
                            const double v1088 = (v1083 - v1087);
                            const double v1089 = static_cast<double>(v1080);
                            const double v1090 = (v1088 * v1089);
                            const double v1091 = std::floor(v1090);
                            const std::int64_t v1092 = CodegenInteger::FromFloat(v1091);
                            const size_t v1093 = CodegenInteger::ToIndex(v1092);
                            const size_t v1094 = (v1080 < 1 ? 0 : v1080 - 1);
                            const bool v1095 = (v1093 <= v1094);
                            size_t v1110;
                            if (v1095)
                            {
                                const double v1096 = static_cast<double>(v548);
                                const double v1097 = (v1096 + v549);
                                const double v1098 = (input.m_choice + v1097);
                                const double v1099 = static_cast<double>(v548);
                                const double v1100 = (v1099 + v549);
                                const double v1101 = (input.m_choice + v1100);
                                const double v1102 = std::floor(v1101);
                                const double v1103 = (v1098 - v1102);
                                const double v1104 = static_cast<double>(v1080);
                                const double v1105 = (v1103 * v1104);
                                const double v1106 = std::floor(v1105);
                                const std::int64_t v1107 = CodegenInteger::FromFloat(v1106);
                                const size_t v1108 = CodegenInteger::ToIndex(v1107);
                                v1110 = v1108;
                            }
                            else
                            {
                                const size_t v1109 = (v1080 < 1 ? 0 : v1080 - 1);
                                v1110 = v1109;
                            }

                            const size_t v1111 = static_cast<size_t>(v1073);
                            struct loop_v1112_Type
                            {
                                unsigned char m_fst;
                                struct
                                {
                                    size_t m_fst;
                                    size_t m_snd;
                                } m_snd;

                            };

                            [[maybe_unused]] loop_v1112_Type loop_v1112;
                            loop_v1112.m_fst = static_cast<unsigned char>(0ULL);
                            loop_v1112.m_snd.m_fst = v1110;
                            loop_v1112.m_snd.m_snd = v1111;
                            for (std::size_t v1113 = 0; v1113 < 64; ++v1113)
                            {
                                const size_t v1114 = static_cast<size_t>(loop_v1112.m_fst);
                                const unsigned char v1115 = static_cast<unsigned char>(input.m_sheaf.m_pitchOrder[v1114]);
                                const unsigned char v1116 = (input.m_sheaf.m_chooser[input.m_voice].m_lens & v1115);
                                const size_t v1117 = static_cast<size_t>(v1116);
                                const size_t v1118 = static_cast<size_t>(v1073);
                                const bool v1119 = (v1117 == v1118);
                                bool v1120;
                                if (v1119)
                                {
                                    v1120 = true;
                                }
                                else
                                {
                                    v1120 = false;
                                }

                                const bool v1121 = (v1120 == true);
                                bool v1136;
                                unsigned char v1137;
                                size_t v1138;
                                size_t v1139;
                                if (v1121)
                                {
                                    const bool v1122 = (loop_v1112.m_snd.m_fst == 0);
                                    bool v1123;
                                    if (v1122)
                                    {
                                        v1123 = true;
                                    }
                                    else
                                    {
                                        v1123 = false;
                                    }

                                    const bool v1124 = (v1123 == true);
                                    bool v1129;
                                    unsigned char v1130;
                                    size_t v1131;
                                    size_t v1132;
                                    if (v1124)
                                    {
                                        v1129 = true;
                                        v1130 = loop_v1112.m_fst;
                                        v1131 = 0;
                                        v1132 = input.m_sheaf.m_pitchOrder[v1114];
                                    }
                                    else
                                    {
                                        const size_t v1125 = static_cast<size_t>(loop_v1112.m_fst);
                                        const size_t v1126 = (v1125 + 1);
                                        const unsigned char v1127 = static_cast<unsigned char>((static_cast<unsigned long long>(v1126)) & 63ULL);
                                        const size_t v1128 = (loop_v1112.m_snd.m_fst < 1 ? 0 : loop_v1112.m_snd.m_fst - 1);
                                        v1129 = false;
                                        v1130 = v1127;
                                        v1131 = v1128;
                                        v1132 = loop_v1112.m_snd.m_snd;
                                    }

                                    v1136 = v1129;
                                    v1137 = v1130;
                                    v1138 = v1131;
                                    v1139 = v1132;
                                }
                                else
                                {
                                    const size_t v1133 = static_cast<size_t>(loop_v1112.m_fst);
                                    const size_t v1134 = (v1133 + 1);
                                    const unsigned char v1135 = static_cast<unsigned char>((static_cast<unsigned long long>(v1134)) & 63ULL);
                                    v1136 = false;
                                    v1137 = v1135;
                                    v1138 = loop_v1112.m_snd.m_fst;
                                    v1139 = loop_v1112.m_snd.m_snd;
                                }

                                loop_v1112.m_fst = v1137;
                                loop_v1112.m_snd.m_fst = v1138;
                                loop_v1112.m_snd.m_snd = v1139;
                                if (v1136)
                                {
                                    break;
                                }
                            }

                            const std::int64_t v1140 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_sheaf.m_entries[loop_v1112.m_snd.m_snd])));
                            const std::int64_t v1141 = CodegenInteger::FromIndex(2147483648);
                            const std::int64_t v1142 = CodegenInteger::Negate(v1141);
                            const std::int64_t v1143 = CodegenInteger::FromIndex(2147483647);
                            const double v1144 = static_cast<double>(v548);
                            const double v1145 = (v1144 + v549);
                            const double v1146 = (input.m_choice + v1145);
                            const double v1147 = std::floor(v1146);
                            const std::int64_t v1148 = CodegenInteger::FromFloat(v1147);
                            const bool v1149 = (v1143 <= v1148);
                            std::int64_t v1156;
                            if (v1149)
                            {
                                const std::int64_t v1150 = CodegenInteger::FromIndex(2147483647);
                                v1156 = v1150;
                            }
                            else
                            {
                                const double v1151 = static_cast<double>(v548);
                                const double v1152 = (v1151 + v549);
                                const double v1153 = (input.m_choice + v1152);
                                const double v1154 = std::floor(v1153);
                                const std::int64_t v1155 = CodegenInteger::FromFloat(v1154);
                                v1156 = v1155;
                            }

                            const bool v1157 = (v1142 <= v1156);
                            std::int64_t v1174;
                            if (v1157)
                            {
                                const std::int64_t v1158 = CodegenInteger::FromIndex(2147483647);
                                const double v1159 = static_cast<double>(v548);
                                const double v1160 = (v1159 + v549);
                                const double v1161 = (input.m_choice + v1160);
                                const double v1162 = std::floor(v1161);
                                const std::int64_t v1163 = CodegenInteger::FromFloat(v1162);
                                const bool v1164 = (v1158 <= v1163);
                                std::int64_t v1171;
                                if (v1164)
                                {
                                    const std::int64_t v1165 = CodegenInteger::FromIndex(2147483647);
                                    v1171 = v1165;
                                }
                                else
                                {
                                    const double v1166 = static_cast<double>(v548);
                                    const double v1167 = (v1166 + v549);
                                    const double v1168 = (input.m_choice + v1167);
                                    const double v1169 = std::floor(v1168);
                                    const std::int64_t v1170 = CodegenInteger::FromFloat(v1169);
                                    v1171 = v1170;
                                }

                                v1174 = v1171;
                            }
                            else
                            {
                                const std::int64_t v1172 = CodegenInteger::FromIndex(2147483648);
                                const std::int64_t v1173 = CodegenInteger::Negate(v1172);
                                v1174 = v1173;
                            }

                            const std::int64_t v1175 = (v1174 + v1140);
                            v1176 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[loop_v1112.m_snd.m_snd]))[0];
                            v1177 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[loop_v1112.m_snd.m_snd]))[1];
                            v1178 = std::get<0>(std::get<0>(input.m_sheaf.m_entries[loop_v1112.m_snd.m_snd]))[2];
                            v1179 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[loop_v1112.m_snd.m_snd]))[0];
                            v1180 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[loop_v1112.m_snd.m_snd]))[1];
                            v1181 = std::get<1>(std::get<0>(input.m_sheaf.m_entries[loop_v1112.m_snd.m_snd]))[2];
                            v1182 = std::get<0>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v1112.m_snd.m_snd])));
                            v1183 = std::get<1>(std::get<0>(std::get<1>(input.m_sheaf.m_entries[loop_v1112.m_snd.m_snd])));
                            v1184 = v1175;
                            v1185 = std::get<2>(std::get<1>(input.m_sheaf.m_entries[loop_v1112.m_snd.m_snd]));
                        }

                        v1186 = v1176;
                        v1187 = v1177;
                        v1188 = v1178;
                        v1189 = v1179;
                        v1190 = v1180;
                        v1191 = v1181;
                        v1192 = v1182;
                        v1193 = v1183;
                        v1194 = v1184;
                        v1195 = v1185;
                    }

                    v1196 = v1186;
                    v1197 = v1187;
                    v1198 = v1188;
                    v1199 = v1189;
                    v1200 = v1190;
                    v1201 = v1191;
                    v1202 = v1192;
                    v1203 = v1193;
                    v1204 = v1194;
                    v1205 = v1195;
                }

                v1206 = v1196;
                v1207 = v1197;
                v1208 = v1198;
                v1209 = v1199;
                v1210 = v1200;
                v1211 = v1201;
                v1212 = v1202;
                v1213 = v1203;
                v1214 = v1204;
                v1215 = v1205;
            }

            v1216 = v1206;
            v1217 = v1207;
            v1218 = v1208;
            v1219 = v1209;
            v1220 = v1210;
            v1221 = v1211;
            v1222 = v1212;
            v1223 = v1213;
            v1224 = v1214;
            v1225 = v1215;
        }

        Output output;
        output.m_selectedSection.m_high[0] = v1216;
        output.m_selectedSection.m_high[1] = v1217;
        output.m_selectedSection.m_high[2] = v1218;
        output.m_selectedSection.m_total[0] = v1219;
        output.m_selectedSection.m_total[1] = v1220;
        output.m_selectedSection.m_total[2] = v1221;
        output.m_value.m_fraction.m_numerator = v1222;
        output.m_value.m_fraction.m_denominator = v1223;
        output.m_value.m_octave = v1224;
        output.m_value.m_fractionOctaves = v1225;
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
