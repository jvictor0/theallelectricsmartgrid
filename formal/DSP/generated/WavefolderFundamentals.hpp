#pragma once

// Generated from DSP.Wavefolder.prepareFundamentals. Do not edit.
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

struct WavefolderFundamentals
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        std::array<std::tuple<float, float>, 1792> m_segments;
    };

    template<typename State>
    static void Process(State& state)
    {
        const double v0 = (0.0 / 0x10000000000000p-44);
        const double v1 = (v0 * 0x18000000000000p-50);
        const double v2 = MultiChannelNumber<double, 1>::Splat(v1).Exp2()[0];
        const double v3 = (v2 * 0x10000000000000p-55);
        struct loop_v4_Type
        {
            double m_tanh;
            double m_tanhFold;
            double m_tanhTanhSineFold;
            double m_tanhSineSineFold;
            double m_tanhMinusSineCube;
            double m_sineFold;
            double m_sine;
        };

        [[maybe_unused]] loop_v4_Type loop_v4;
        loop_v4.m_tanh = 0.0;
        loop_v4.m_tanhFold = 0.0;
        loop_v4.m_tanhTanhSineFold = 0.0;
        loop_v4.m_tanhSineSineFold = 0.0;
        loop_v4.m_tanhMinusSineCube = 0.0;
        loop_v4.m_sineFold = 0.0;
        loop_v4.m_sine = 0.0;
        for (std::size_t v5 = 0; v5 < 1024; ++v5)
        {
            const double v6 = static_cast<double>(v5);
            const double v7 = (v6 + 0x10000000000000p-53);
            const double v8 = (v7 / 0x10000000000000p-40);
            const double v9 = Math4096::Sin2pi(MultiChannelNumber<double, 1>::Splat(v8))[0];
            const double v10 = (v3 * v9);
            const double v11 = (v10 * v10);
            const double v12 = (v11 + 0x1b000000000000p-48);
            const double v13 = (v10 * v12);
            const double v14 = (v10 * 0x12000000000000p-49);
            const double v15 = std::fma(v14, v10, 0x1b000000000000p-48);
            const double v16 = (v13 / v15);
            const double v17 = (-1.0);
            const bool v18 = (v17 < v16);
            double v20;
            if (v18)
            {
                v20 = v16;
            }
            else
            {
                const double v19 = (-1.0);
                v20 = v19;
            }

            const bool v21 = (v20 < 1.0);
            double v26;
            if (v21)
            {
                const double v22 = (-1.0);
                const bool v23 = (v22 < v16);
                double v25;
                if (v23)
                {
                    v25 = v16;
                }
                else
                {
                    const double v24 = (-1.0);
                    v25 = v24;
                }

                v26 = v25;
            }
            else
            {
                v26 = 1.0;
            }

            const double v27 = (v10 * 0x145f306dc9c883p-55);
            const double v28 = Math4096::Sin2pi(MultiChannelNumber<double, 1>::Splat(v27))[0];
            const double v29 = (v26 * v26);
            const double v30 = (v28 * v28);
            const double v31 = (1.0 - v30);
            const double v32 = (1.0 - v29);
            const double v33 = (v26 * v32);
            const double v34 = (v29 * v28);
            const double v35 = (v26 - v34);
            const double v36 = (v26 * v31);
            const double v37 = (v30 * v28);
            const double v38 = (v26 - v37);
            const double v39 = (v28 * v31);
            const double v40 = (v9 * v26);
            const double v41 = (loop_v4.m_tanh + v40);
            const double v42 = (v9 * v33);
            const double v43 = (loop_v4.m_tanhFold + v42);
            const double v44 = (v9 * v35);
            const double v45 = (loop_v4.m_tanhTanhSineFold + v44);
            const double v46 = (v9 * v36);
            const double v47 = (loop_v4.m_tanhSineSineFold + v46);
            const double v48 = (v9 * v38);
            const double v49 = (loop_v4.m_tanhMinusSineCube + v48);
            const double v50 = (v9 * v39);
            const double v51 = (loop_v4.m_sineFold + v50);
            const double v52 = (v9 * v28);
            const double v53 = (loop_v4.m_sine + v52);
            loop_v4.m_tanh = v41;
            loop_v4.m_tanhFold = v43;
            loop_v4.m_tanhTanhSineFold = v45;
            loop_v4.m_tanhSineSineFold = v47;
            loop_v4.m_tanhMinusSineCube = v49;
            loop_v4.m_sineFold = v51;
            loop_v4.m_sine = v53;
        }

        const double v54 = (loop_v4.m_tanh / 0x10000000000000p-43);
        const double v55 = (loop_v4.m_tanhFold / 0x10000000000000p-43);
        const double v56 = (loop_v4.m_tanhTanhSineFold / 0x10000000000000p-43);
        const double v57 = (loop_v4.m_tanhSineSineFold / 0x10000000000000p-43);
        const double v58 = (loop_v4.m_tanhMinusSineCube / 0x10000000000000p-43);
        const double v59 = (loop_v4.m_sineFold / 0x10000000000000p-43);
        const double v60 = (loop_v4.m_sine / 0x10000000000000p-43);
        struct loop_v61_Type
        {
            double m_tanh;
            double m_tanhFold;
            double m_tanhTanhSineFold;
            double m_tanhSineSineFold;
            double m_tanhMinusSineCube;
            double m_sineFold;
            double m_sine;
        };

        [[maybe_unused]] loop_v61_Type loop_v61;
        loop_v61.m_tanh = v54;
        loop_v61.m_tanhFold = v55;
        loop_v61.m_tanhTanhSineFold = v56;
        loop_v61.m_tanhSineSineFold = v57;
        loop_v61.m_tanhMinusSineCube = v58;
        loop_v61.m_sineFold = v59;
        loop_v61.m_sine = v60;
        for (std::size_t v62 = 0; v62 < 256; ++v62)
        {
            const size_t v63 = (static_cast<size_t>(v62) + static_cast<size_t>(1));
            const double v64 = static_cast<double>(v63);
            const double v65 = (v64 / 0x10000000000000p-44);
            const double v66 = (v65 * 0x18000000000000p-50);
            const double v67 = MultiChannelNumber<double, 1>::Splat(v66).Exp2()[0];
            const double v68 = (v67 * 0x10000000000000p-55);
            struct loop_v69_Type
            {
                double m_tanh;
                double m_tanhFold;
                double m_tanhTanhSineFold;
                double m_tanhSineSineFold;
                double m_tanhMinusSineCube;
                double m_sineFold;
                double m_sine;
            };

            [[maybe_unused]] loop_v69_Type loop_v69;
            loop_v69.m_tanh = 0.0;
            loop_v69.m_tanhFold = 0.0;
            loop_v69.m_tanhTanhSineFold = 0.0;
            loop_v69.m_tanhSineSineFold = 0.0;
            loop_v69.m_tanhMinusSineCube = 0.0;
            loop_v69.m_sineFold = 0.0;
            loop_v69.m_sine = 0.0;
            for (std::size_t v70 = 0; v70 < 1024; ++v70)
            {
                const double v71 = static_cast<double>(v70);
                const double v72 = (v71 + 0x10000000000000p-53);
                const double v73 = (v72 / 0x10000000000000p-40);
                const double v74 = Math4096::Sin2pi(MultiChannelNumber<double, 1>::Splat(v73))[0];
                const double v75 = (v68 * v74);
                const double v76 = (v75 * v75);
                const double v77 = (v76 + 0x1b000000000000p-48);
                const double v78 = (v75 * v77);
                const double v79 = (v75 * 0x12000000000000p-49);
                const double v80 = std::fma(v79, v75, 0x1b000000000000p-48);
                const double v81 = (v78 / v80);
                const double v82 = (-1.0);
                const bool v83 = (v82 < v81);
                double v85;
                if (v83)
                {
                    v85 = v81;
                }
                else
                {
                    const double v84 = (-1.0);
                    v85 = v84;
                }

                const bool v86 = (v85 < 1.0);
                double v91;
                if (v86)
                {
                    const double v87 = (-1.0);
                    const bool v88 = (v87 < v81);
                    double v90;
                    if (v88)
                    {
                        v90 = v81;
                    }
                    else
                    {
                        const double v89 = (-1.0);
                        v90 = v89;
                    }

                    v91 = v90;
                }
                else
                {
                    v91 = 1.0;
                }

                const double v92 = (v75 * 0x145f306dc9c883p-55);
                const double v93 = Math4096::Sin2pi(MultiChannelNumber<double, 1>::Splat(v92))[0];
                const double v94 = (v91 * v91);
                const double v95 = (v93 * v93);
                const double v96 = (1.0 - v95);
                const double v97 = (1.0 - v94);
                const double v98 = (v91 * v97);
                const double v99 = (v94 * v93);
                const double v100 = (v91 - v99);
                const double v101 = (v91 * v96);
                const double v102 = (v95 * v93);
                const double v103 = (v91 - v102);
                const double v104 = (v93 * v96);
                const double v105 = (v74 * v91);
                const double v106 = (loop_v69.m_tanh + v105);
                const double v107 = (v74 * v98);
                const double v108 = (loop_v69.m_tanhFold + v107);
                const double v109 = (v74 * v100);
                const double v110 = (loop_v69.m_tanhTanhSineFold + v109);
                const double v111 = (v74 * v101);
                const double v112 = (loop_v69.m_tanhSineSineFold + v111);
                const double v113 = (v74 * v103);
                const double v114 = (loop_v69.m_tanhMinusSineCube + v113);
                const double v115 = (v74 * v104);
                const double v116 = (loop_v69.m_sineFold + v115);
                const double v117 = (v74 * v93);
                const double v118 = (loop_v69.m_sine + v117);
                loop_v69.m_tanh = v106;
                loop_v69.m_tanhFold = v108;
                loop_v69.m_tanhTanhSineFold = v110;
                loop_v69.m_tanhSineSineFold = v112;
                loop_v69.m_tanhMinusSineCube = v114;
                loop_v69.m_sineFold = v116;
                loop_v69.m_sine = v118;
            }

            const double v119 = (loop_v69.m_tanh / 0x10000000000000p-43);
            const double v120 = (loop_v69.m_tanhFold / 0x10000000000000p-43);
            const double v121 = (loop_v69.m_tanhTanhSineFold / 0x10000000000000p-43);
            const double v122 = (loop_v69.m_tanhSineSineFold / 0x10000000000000p-43);
            const double v123 = (loop_v69.m_tanhMinusSineCube / 0x10000000000000p-43);
            const double v124 = (loop_v69.m_sineFold / 0x10000000000000p-43);
            const double v125 = (loop_v69.m_sine / 0x10000000000000p-43);
            struct loop_v126_Type
            {
            };

            [[maybe_unused]] loop_v126_Type loop_v126;
            for (std::size_t v127 = 0; v127 < 7; ++v127)
            {
                const bool v128 = (v127 == 0);
                bool v129;
                if (v128)
                {
                    v129 = true;
                }
                else
                {
                    v129 = false;
                }

                const bool v130 = (v129 == true);
                double v151;
                if (v130)
                {
                    v151 = loop_v61.m_tanh;
                }
                else
                {
                    const bool v131 = (v127 == 1);
                    bool v132;
                    if (v131)
                    {
                        v132 = true;
                    }
                    else
                    {
                        v132 = false;
                    }

                    const bool v133 = (v132 == true);
                    double v150;
                    if (v133)
                    {
                        v150 = loop_v61.m_tanhFold;
                    }
                    else
                    {
                        const bool v134 = (v127 == 2);
                        bool v135;
                        if (v134)
                        {
                            v135 = true;
                        }
                        else
                        {
                            v135 = false;
                        }

                        const bool v136 = (v135 == true);
                        double v149;
                        if (v136)
                        {
                            v149 = loop_v61.m_tanhTanhSineFold;
                        }
                        else
                        {
                            const bool v137 = (v127 == 3);
                            bool v138;
                            if (v137)
                            {
                                v138 = true;
                            }
                            else
                            {
                                v138 = false;
                            }

                            const bool v139 = (v138 == true);
                            double v148;
                            if (v139)
                            {
                                v148 = loop_v61.m_tanhSineSineFold;
                            }
                            else
                            {
                                const bool v140 = (v127 == 4);
                                bool v141;
                                if (v140)
                                {
                                    v141 = true;
                                }
                                else
                                {
                                    v141 = false;
                                }

                                const bool v142 = (v141 == true);
                                double v147;
                                if (v142)
                                {
                                    v147 = loop_v61.m_tanhMinusSineCube;
                                }
                                else
                                {
                                    const bool v143 = (v127 == 5);
                                    bool v144;
                                    if (v143)
                                    {
                                        v144 = true;
                                    }
                                    else
                                    {
                                        v144 = false;
                                    }

                                    const bool v145 = (v144 == true);
                                    double v146;
                                    if (v145)
                                    {
                                        v146 = loop_v61.m_sineFold;
                                    }
                                    else
                                    {
                                        v146 = loop_v61.m_sine;
                                    }

                                    v147 = v146;
                                }

                                v148 = v147;
                            }

                            v149 = v148;
                        }

                        v150 = v149;
                    }

                    v151 = v150;
                }

                const float v152 = static_cast<float>(v151);
                const bool v153 = (v127 == 0);
                bool v154;
                if (v153)
                {
                    v154 = true;
                }
                else
                {
                    v154 = false;
                }

                const bool v155 = (v154 == true);
                double v176;
                if (v155)
                {
                    v176 = v119;
                }
                else
                {
                    const bool v156 = (v127 == 1);
                    bool v157;
                    if (v156)
                    {
                        v157 = true;
                    }
                    else
                    {
                        v157 = false;
                    }

                    const bool v158 = (v157 == true);
                    double v175;
                    if (v158)
                    {
                        v175 = v120;
                    }
                    else
                    {
                        const bool v159 = (v127 == 2);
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
                        double v174;
                        if (v161)
                        {
                            v174 = v121;
                        }
                        else
                        {
                            const bool v162 = (v127 == 3);
                            bool v163;
                            if (v162)
                            {
                                v163 = true;
                            }
                            else
                            {
                                v163 = false;
                            }

                            const bool v164 = (v163 == true);
                            double v173;
                            if (v164)
                            {
                                v173 = v122;
                            }
                            else
                            {
                                const bool v165 = (v127 == 4);
                                bool v166;
                                if (v165)
                                {
                                    v166 = true;
                                }
                                else
                                {
                                    v166 = false;
                                }

                                const bool v167 = (v166 == true);
                                double v172;
                                if (v167)
                                {
                                    v172 = v123;
                                }
                                else
                                {
                                    const bool v168 = (v127 == 5);
                                    bool v169;
                                    if (v168)
                                    {
                                        v169 = true;
                                    }
                                    else
                                    {
                                        v169 = false;
                                    }

                                    const bool v170 = (v169 == true);
                                    double v171;
                                    if (v170)
                                    {
                                        v171 = v124;
                                    }
                                    else
                                    {
                                        v171 = v125;
                                    }

                                    v172 = v171;
                                }

                                v173 = v172;
                            }

                            v174 = v173;
                        }

                        v175 = v174;
                    }

                    v176 = v175;
                }

                const float v177 = static_cast<float>(v176);
                const float v178 = (v177 - v152);
                const size_t v179 = (static_cast<size_t>(v62) * static_cast<size_t>(7));
                const size_t v180 = (static_cast<size_t>(v179) + static_cast<size_t>(v127));
                std::get<0>(state.m_segments[v180]) = v152;
                std::get<1>(state.m_segments[v180]) = v178;
            }

            loop_v61.m_tanh = v119;
            loop_v61.m_tanhFold = v120;
            loop_v61.m_tanhTanhSineFold = v121;
            loop_v61.m_tanhSineSineFold = v122;
            loop_v61.m_tanhMinusSineCube = v123;
            loop_v61.m_sineFold = v124;
            loop_v61.m_sine = v125;
        }

    }

};
