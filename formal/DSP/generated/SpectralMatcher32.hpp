#pragma once

// Generated from DSP.SpectralModel.assign32. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct SpectralMatcher32
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        std::array<std::tuple<float, float, float>, 256> m_atoms;
        std::array<std::tuple<float, float>, 256> m_peaks;
        std::array<std::tuple<double, double>, 257> m_forward;
        std::array<std::tuple<double, double>, 257> m_backward;
        std::array<size_t, 256> m_assignment;
        std::array<std::tuple<std::tuple<size_t, size_t>, std::tuple<size_t, size_t>>, 9> m_pending;
    };

    struct Input
    {
        size_t m_atoms;
        size_t m_peaks;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const size_t v0 = input.m_atoms;
        struct loop_v1_Type
        {
        };

        [[maybe_unused]] loop_v1_Type loop_v1;
        for (std::size_t v2 = 0; v2 < v0; ++v2)
        {
            const size_t v3 = 256;
            state.m_assignment[v2] = v3;
        }

        const size_t v4 = 0;
        const size_t v5 = 0;
        const size_t v6 = input.m_atoms;
        const size_t v7 = 0;
        const size_t v8 = input.m_peaks;
        std::get<0>(std::get<0>(state.m_pending[v4])) = v5;
        std::get<1>(std::get<0>(state.m_pending[v4])) = v6;
        std::get<0>(std::get<1>(state.m_pending[v4])) = v7;
        std::get<1>(std::get<1>(state.m_pending[v4])) = v8;
        [[maybe_unused]] size_t loop_v9;
        loop_v9 = 1;
        for (std::size_t v10 = 0; v10 < 511; ++v10)
        {
            const bool v11 = (0 < loop_v9);
            bool v321;
            size_t v322;
            if (v11)
            {
                const size_t v12 = (static_cast<size_t>(loop_v9) - static_cast<size_t>(1));
                const size_t v19 = std::get<0>(std::get<0>(state.m_pending[v12]));
                const size_t v20 = std::get<1>(std::get<0>(state.m_pending[v12]));
                const size_t v21 = std::get<0>(std::get<1>(state.m_pending[v12]));
                const size_t v22 = std::get<1>(std::get<1>(state.m_pending[v12]));
                const bool v23 = (v19 < v20);
                bool v319;
                size_t v320;
                if (v23)
                {
                    const bool v24 = (v21 < v22);
                    bool v317;
                    size_t v318;
                    if (v24)
                    {
                        const size_t v25 = (static_cast<size_t>(v19) + static_cast<size_t>(1));
                        const bool v26 = (v20 == v25);
                        bool v27;
                        if (v26)
                        {
                            v27 = true;
                        }
                        else
                        {
                            v27 = false;
                        }

                        const bool v28 = (v27 == true);
                        bool v315;
                        size_t v316;
                        if (v28)
                        {
                            const float v35 = std::get<0>(state.m_atoms[v19]);
                            const float v36 = std::get<1>(state.m_atoms[v19]);
                            const float v37 = std::get<2>(state.m_atoms[v19]);
                            const size_t v38 = (static_cast<size_t>(v22) - static_cast<size_t>(v21));
                            struct loop_v39_Type
                            {
                                struct
                                {
                                    double m_theta;
                                    double m_count;
                                } m_fst;

                                size_t m_snd;
                            };

                            [[maybe_unused]] loop_v39_Type loop_v39;
                            loop_v39.m_fst.m_theta = 0.0;
                            loop_v39.m_fst.m_count = 0.0;
                            loop_v39.m_snd = 256;
                            for (std::size_t v40 = 0; v40 < v38; ++v40)
                            {
                                const size_t v41 = (static_cast<size_t>(v21) + static_cast<size_t>(v40));
                                const float v48 = std::get<0>(state.m_peaks[v41]);
                                const float v50 = (v48 - v35);
                                const bool v51 = (v50 < 0.0f);
                                float v53;
                                if (v51)
                                {
                                    const float v52 = (-v50);
                                    v53 = v52;
                                }
                                else
                                {
                                    v53 = v50;
                                }

                                const bool v54 = (v37 < v53);
                                bool v55;
                                if (v54)
                                {
                                    v55 = true;
                                }
                                else
                                {
                                    v55 = false;
                                }

                                bool v61;
                                if (v55)
                                {
                                    v61 = true;
                                }
                                else
                                {
                                    const float v57 = std::get<1>(state.m_peaks[v41]);
                                    const float v58 = (v57 / v36);
                                    const bool v59 = (v58 < 0x83126fp-33f);
                                    bool v60;
                                    if (v59)
                                    {
                                        v60 = true;
                                    }
                                    else
                                    {
                                        v60 = false;
                                    }

                                    v61 = v60;
                                }

                                const bool v62 = (v61 == true);
                                float v73;
                                if (v62)
                                {
                                    const float v63 = (-1.0f);
                                    v73 = v63;
                                }
                                else
                                {
                                    const bool v64 = (v37 <= 0.0f);
                                    float v72;
                                    if (v64)
                                    {
                                        const float v66 = std::get<1>(state.m_peaks[v41]);
                                        v72 = v66;
                                    }
                                    else
                                    {
                                        const float v68 = std::get<1>(state.m_peaks[v41]);
                                        const float v69 = (v53 / v37);
                                        const float v70 = (1.0f - v69);
                                        const float v71 = (v68 * v70);
                                        v72 = v71;
                                    }

                                    v73 = v72;
                                }

                                const double v74 = static_cast<double>(v73);
                                const bool v75 = (v73 < 0.0f);
                                bool v76;
                                if (v75)
                                {
                                    v76 = true;
                                }
                                else
                                {
                                    v76 = false;
                                }

                                const bool v77 = !v76;
                                bool v85;
                                if (v77)
                                {
                                    const bool v78 = (loop_v39.m_fst.m_theta < v74);
                                    bool v79;
                                    if (v78)
                                    {
                                        v79 = true;
                                    }
                                    else
                                    {
                                        v79 = false;
                                    }

                                    bool v84;
                                    if (v79)
                                    {
                                        v84 = true;
                                    }
                                    else
                                    {
                                        const bool v80 = (v74 == loop_v39.m_fst.m_theta);
                                        bool v83;
                                        if (v80)
                                        {
                                            const bool v81 = (loop_v39.m_fst.m_count < 1.0);
                                            bool v82;
                                            if (v81)
                                            {
                                                v82 = true;
                                            }
                                            else
                                            {
                                                v82 = false;
                                            }

                                            v83 = v82;
                                        }
                                        else
                                        {
                                            v83 = false;
                                        }

                                        v84 = v83;
                                    }

                                    v85 = v84;
                                }
                                else
                                {
                                    v85 = false;
                                }

                                const bool v86 = (v85 == true);
                                double v87;
                                double v88;
                                size_t v89;
                                if (v86)
                                {
                                    v87 = v74;
                                    v88 = 1.0;
                                    v89 = v41;
                                }
                                else
                                {
                                    v87 = loop_v39.m_fst.m_theta;
                                    v88 = loop_v39.m_fst.m_count;
                                    v89 = loop_v39.m_snd;
                                }

                                loop_v39.m_fst.m_theta = v87;
                                loop_v39.m_fst.m_count = v88;
                                loop_v39.m_snd = v89;
                            }

                            const size_t v90 = loop_v39.m_snd;
                            state.m_assignment[v19] = v90;
                            v315 = false;
                            v316 = v12;
                        }
                        else
                        {
                            const size_t v91 = (static_cast<size_t>(v12) + static_cast<size_t>(1));
                            const bool v92 = (v91 < 9);
                            bool v313;
                            size_t v314;
                            if (v92)
                            {
                                const size_t v93 = (static_cast<size_t>(v20) - static_cast<size_t>(v19));
                                const size_t v94 = (static_cast<size_t>(v93) / static_cast<size_t>(2));
                                const size_t v95 = (static_cast<size_t>(v19) + static_cast<size_t>(v94));
                                const bool v96 = (v19 <= v95);
                                if (v96)
                                {
                                    const bool v97 = (v21 <= v22);
                                    if (v97)
                                    {
                                        const size_t v98 = (static_cast<size_t>(v95) - static_cast<size_t>(v19));
                                        const size_t v99 = (static_cast<size_t>(v22) - static_cast<size_t>(v21));
                                        const size_t v100 = 0;
                                        const double v101 = 0.0;
                                        const double v102 = 0.0;
                                        std::get<0>(state.m_forward[v100]) = v101;
                                        std::get<1>(state.m_forward[v100]) = v102;
                                        struct loop_v103_Type
                                        {
                                        };

                                        [[maybe_unused]] loop_v103_Type loop_v103;
                                        for (std::size_t v104 = 0; v104 < v99; ++v104)
                                        {
                                            const size_t v105 = (static_cast<size_t>(v104) + static_cast<size_t>(1));
                                            const double v106 = 0.0;
                                            const double v107 = 0.0;
                                            std::get<0>(state.m_forward[v105]) = v106;
                                            std::get<1>(state.m_forward[v105]) = v107;
                                        }

                                        struct loop_v108_Type
                                        {
                                        };

                                        [[maybe_unused]] loop_v108_Type loop_v108;
                                        for (std::size_t v109 = 0; v109 < v98; ++v109)
                                        {
                                            const size_t v116 = (static_cast<size_t>(v19) + static_cast<size_t>(v109));
                                            const float v117 = std::get<0>(state.m_atoms[v116]);
                                            const float v118 = std::get<1>(state.m_atoms[v116]);
                                            const float v119 = std::get<2>(state.m_atoms[v116]);
                                            struct loop_v120_Type
                                            {
                                                struct
                                                {
                                                    double m_theta;
                                                    double m_count;
                                                } m_fst;

                                                struct
                                                {
                                                    double m_theta;
                                                    double m_count;
                                                } m_snd;

                                            };

                                            [[maybe_unused]] loop_v120_Type loop_v120;
                                            loop_v120.m_fst.m_theta = 0.0;
                                            loop_v120.m_fst.m_count = 0.0;
                                            loop_v120.m_snd.m_theta = 0.0;
                                            loop_v120.m_snd.m_count = 0.0;
                                            for (std::size_t v121 = 0; v121 < v99; ++v121)
                                            {
                                                const size_t v122 = (static_cast<size_t>(v121) + static_cast<size_t>(1));
                                                const double v129 = std::get<0>(state.m_forward[v122]);
                                                const double v130 = std::get<1>(state.m_forward[v122]);
                                                const bool v131 = (v129 < loop_v120.m_snd.m_theta);
                                                bool v132;
                                                if (v131)
                                                {
                                                    v132 = true;
                                                }
                                                else
                                                {
                                                    v132 = false;
                                                }

                                                bool v137;
                                                if (v132)
                                                {
                                                    v137 = true;
                                                }
                                                else
                                                {
                                                    const bool v133 = (loop_v120.m_snd.m_theta == v129);
                                                    bool v136;
                                                    if (v133)
                                                    {
                                                        const bool v134 = (v130 < loop_v120.m_snd.m_count);
                                                        bool v135;
                                                        if (v134)
                                                        {
                                                            v135 = true;
                                                        }
                                                        else
                                                        {
                                                            v135 = false;
                                                        }

                                                        v136 = v135;
                                                    }
                                                    else
                                                    {
                                                        v136 = false;
                                                    }

                                                    v137 = v136;
                                                }

                                                const bool v138 = (v137 == true);
                                                double v139;
                                                double v140;
                                                if (v138)
                                                {
                                                    v139 = loop_v120.m_snd.m_theta;
                                                    v140 = loop_v120.m_snd.m_count;
                                                }
                                                else
                                                {
                                                    v139 = v129;
                                                    v140 = v130;
                                                }

                                                const size_t v147 = (static_cast<size_t>(v21) + static_cast<size_t>(v121));
                                                const float v148 = std::get<0>(state.m_peaks[v147]);
                                                const float v149 = std::get<1>(state.m_peaks[v147]);
                                                const float v150 = (v148 - v117);
                                                const bool v151 = (v150 < 0.0f);
                                                float v153;
                                                if (v151)
                                                {
                                                    const float v152 = (-v150);
                                                    v153 = v152;
                                                }
                                                else
                                                {
                                                    v153 = v150;
                                                }

                                                const bool v154 = (v119 < v153);
                                                bool v155;
                                                if (v154)
                                                {
                                                    v155 = true;
                                                }
                                                else
                                                {
                                                    v155 = false;
                                                }

                                                bool v159;
                                                if (v155)
                                                {
                                                    v159 = true;
                                                }
                                                else
                                                {
                                                    const float v156 = (v149 / v118);
                                                    const bool v157 = (v156 < 0x83126fp-33f);
                                                    bool v158;
                                                    if (v157)
                                                    {
                                                        v158 = true;
                                                    }
                                                    else
                                                    {
                                                        v158 = false;
                                                    }

                                                    v159 = v158;
                                                }

                                                const bool v160 = (v159 == true);
                                                float v167;
                                                if (v160)
                                                {
                                                    const float v161 = (-1.0f);
                                                    v167 = v161;
                                                }
                                                else
                                                {
                                                    const bool v162 = (v119 <= 0.0f);
                                                    float v166;
                                                    if (v162)
                                                    {
                                                        v166 = v149;
                                                    }
                                                    else
                                                    {
                                                        const float v163 = (v153 / v119);
                                                        const float v164 = (1.0f - v163);
                                                        const float v165 = (v149 * v164);
                                                        v166 = v165;
                                                    }

                                                    v167 = v166;
                                                }

                                                const bool v168 = (v167 < 0.0f);
                                                double v182;
                                                double v183;
                                                if (v168)
                                                {
                                                    v182 = v139;
                                                    v183 = v140;
                                                }
                                                else
                                                {
                                                    const double v169 = static_cast<double>(v167);
                                                    const double v170 = (loop_v120.m_fst.m_theta + v169);
                                                    const double v171 = (loop_v120.m_fst.m_count + 1.0);
                                                    const bool v172 = (v139 < v170);
                                                    bool v173;
                                                    if (v172)
                                                    {
                                                        v173 = true;
                                                    }
                                                    else
                                                    {
                                                        v173 = false;
                                                    }

                                                    bool v178;
                                                    if (v173)
                                                    {
                                                        v178 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v174 = (v170 == v139);
                                                        bool v177;
                                                        if (v174)
                                                        {
                                                            const bool v175 = (v140 < v171);
                                                            bool v176;
                                                            if (v175)
                                                            {
                                                                v176 = true;
                                                            }
                                                            else
                                                            {
                                                                v176 = false;
                                                            }

                                                            v177 = v176;
                                                        }
                                                        else
                                                        {
                                                            v177 = false;
                                                        }

                                                        v178 = v177;
                                                    }

                                                    const bool v179 = (v178 == true);
                                                    double v180;
                                                    double v181;
                                                    if (v179)
                                                    {
                                                        v180 = v170;
                                                        v181 = v171;
                                                    }
                                                    else
                                                    {
                                                        v180 = v139;
                                                        v181 = v140;
                                                    }

                                                    v182 = v180;
                                                    v183 = v181;
                                                }

                                                std::get<0>(state.m_forward[v122]) = v182;
                                                std::get<1>(state.m_forward[v122]) = v183;
                                                loop_v120.m_fst.m_theta = v129;
                                                loop_v120.m_fst.m_count = v130;
                                                loop_v120.m_snd.m_theta = v182;
                                                loop_v120.m_snd.m_count = v183;
                                            }

                                        }

                                    }
                                    else
                                    {
                                    }

                                }
                                else
                                {
                                }

                                const bool v184 = (v95 <= v20);
                                if (v184)
                                {
                                    const bool v185 = (v21 <= v22);
                                    if (v185)
                                    {
                                        const size_t v186 = (static_cast<size_t>(v20) - static_cast<size_t>(v95));
                                        const size_t v187 = (static_cast<size_t>(v22) - static_cast<size_t>(v21));
                                        const size_t v188 = 0;
                                        const double v189 = 0.0;
                                        const double v190 = 0.0;
                                        std::get<0>(state.m_backward[v188]) = v189;
                                        std::get<1>(state.m_backward[v188]) = v190;
                                        struct loop_v191_Type
                                        {
                                        };

                                        [[maybe_unused]] loop_v191_Type loop_v191;
                                        for (std::size_t v192 = 0; v192 < v187; ++v192)
                                        {
                                            const size_t v193 = (static_cast<size_t>(v192) + static_cast<size_t>(1));
                                            const double v194 = 0.0;
                                            const double v195 = 0.0;
                                            std::get<0>(state.m_backward[v193]) = v194;
                                            std::get<1>(state.m_backward[v193]) = v195;
                                        }

                                        struct loop_v196_Type
                                        {
                                        };

                                        [[maybe_unused]] loop_v196_Type loop_v196;
                                        for (std::size_t v197 = 0; v197 < v186; ++v197)
                                        {
                                            const size_t v204 = (static_cast<size_t>(v197) + static_cast<size_t>(1));
                                            const size_t v205 = (static_cast<size_t>(v20) - static_cast<size_t>(v204));
                                            const float v206 = std::get<0>(state.m_atoms[v205]);
                                            const float v207 = std::get<1>(state.m_atoms[v205]);
                                            const float v208 = std::get<2>(state.m_atoms[v205]);
                                            struct loop_v209_Type
                                            {
                                                struct
                                                {
                                                    double m_theta;
                                                    double m_count;
                                                } m_fst;

                                                struct
                                                {
                                                    double m_theta;
                                                    double m_count;
                                                } m_snd;

                                            };

                                            [[maybe_unused]] loop_v209_Type loop_v209;
                                            loop_v209.m_fst.m_theta = 0.0;
                                            loop_v209.m_fst.m_count = 0.0;
                                            loop_v209.m_snd.m_theta = 0.0;
                                            loop_v209.m_snd.m_count = 0.0;
                                            for (std::size_t v210 = 0; v210 < v187; ++v210)
                                            {
                                                const size_t v211 = (static_cast<size_t>(v210) + static_cast<size_t>(1));
                                                const double v218 = std::get<0>(state.m_backward[v211]);
                                                const double v219 = std::get<1>(state.m_backward[v211]);
                                                const bool v220 = (v218 < loop_v209.m_snd.m_theta);
                                                bool v221;
                                                if (v220)
                                                {
                                                    v221 = true;
                                                }
                                                else
                                                {
                                                    v221 = false;
                                                }

                                                bool v226;
                                                if (v221)
                                                {
                                                    v226 = true;
                                                }
                                                else
                                                {
                                                    const bool v222 = (loop_v209.m_snd.m_theta == v218);
                                                    bool v225;
                                                    if (v222)
                                                    {
                                                        const bool v223 = (v219 < loop_v209.m_snd.m_count);
                                                        bool v224;
                                                        if (v223)
                                                        {
                                                            v224 = true;
                                                        }
                                                        else
                                                        {
                                                            v224 = false;
                                                        }

                                                        v225 = v224;
                                                    }
                                                    else
                                                    {
                                                        v225 = false;
                                                    }

                                                    v226 = v225;
                                                }

                                                const bool v227 = (v226 == true);
                                                double v228;
                                                double v229;
                                                if (v227)
                                                {
                                                    v228 = loop_v209.m_snd.m_theta;
                                                    v229 = loop_v209.m_snd.m_count;
                                                }
                                                else
                                                {
                                                    v228 = v218;
                                                    v229 = v219;
                                                }

                                                const size_t v236 = (static_cast<size_t>(v210) + static_cast<size_t>(1));
                                                const size_t v237 = (static_cast<size_t>(v22) - static_cast<size_t>(v236));
                                                const float v238 = std::get<0>(state.m_peaks[v237]);
                                                const float v239 = std::get<1>(state.m_peaks[v237]);
                                                const float v240 = (v238 - v206);
                                                const bool v241 = (v240 < 0.0f);
                                                float v243;
                                                if (v241)
                                                {
                                                    const float v242 = (-v240);
                                                    v243 = v242;
                                                }
                                                else
                                                {
                                                    v243 = v240;
                                                }

                                                const bool v244 = (v208 < v243);
                                                bool v245;
                                                if (v244)
                                                {
                                                    v245 = true;
                                                }
                                                else
                                                {
                                                    v245 = false;
                                                }

                                                bool v249;
                                                if (v245)
                                                {
                                                    v249 = true;
                                                }
                                                else
                                                {
                                                    const float v246 = (v239 / v207);
                                                    const bool v247 = (v246 < 0x83126fp-33f);
                                                    bool v248;
                                                    if (v247)
                                                    {
                                                        v248 = true;
                                                    }
                                                    else
                                                    {
                                                        v248 = false;
                                                    }

                                                    v249 = v248;
                                                }

                                                const bool v250 = (v249 == true);
                                                float v257;
                                                if (v250)
                                                {
                                                    const float v251 = (-1.0f);
                                                    v257 = v251;
                                                }
                                                else
                                                {
                                                    const bool v252 = (v208 <= 0.0f);
                                                    float v256;
                                                    if (v252)
                                                    {
                                                        v256 = v239;
                                                    }
                                                    else
                                                    {
                                                        const float v253 = (v243 / v208);
                                                        const float v254 = (1.0f - v253);
                                                        const float v255 = (v239 * v254);
                                                        v256 = v255;
                                                    }

                                                    v257 = v256;
                                                }

                                                const bool v258 = (v257 < 0.0f);
                                                double v272;
                                                double v273;
                                                if (v258)
                                                {
                                                    v272 = v228;
                                                    v273 = v229;
                                                }
                                                else
                                                {
                                                    const double v259 = static_cast<double>(v257);
                                                    const double v260 = (loop_v209.m_fst.m_theta + v259);
                                                    const double v261 = (loop_v209.m_fst.m_count + 1.0);
                                                    const bool v262 = (v228 < v260);
                                                    bool v263;
                                                    if (v262)
                                                    {
                                                        v263 = true;
                                                    }
                                                    else
                                                    {
                                                        v263 = false;
                                                    }

                                                    bool v268;
                                                    if (v263)
                                                    {
                                                        v268 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v264 = (v260 == v228);
                                                        bool v267;
                                                        if (v264)
                                                        {
                                                            const bool v265 = (v229 < v261);
                                                            bool v266;
                                                            if (v265)
                                                            {
                                                                v266 = true;
                                                            }
                                                            else
                                                            {
                                                                v266 = false;
                                                            }

                                                            v267 = v266;
                                                        }
                                                        else
                                                        {
                                                            v267 = false;
                                                        }

                                                        v268 = v267;
                                                    }

                                                    const bool v269 = (v268 == true);
                                                    double v270;
                                                    double v271;
                                                    if (v269)
                                                    {
                                                        v270 = v260;
                                                        v271 = v261;
                                                    }
                                                    else
                                                    {
                                                        v270 = v228;
                                                        v271 = v229;
                                                    }

                                                    v272 = v270;
                                                    v273 = v271;
                                                }

                                                std::get<0>(state.m_backward[v211]) = v272;
                                                std::get<1>(state.m_backward[v211]) = v273;
                                                loop_v209.m_fst.m_theta = v218;
                                                loop_v209.m_fst.m_count = v219;
                                                loop_v209.m_snd.m_theta = v272;
                                                loop_v209.m_snd.m_count = v273;
                                            }

                                        }

                                    }
                                    else
                                    {
                                    }

                                }
                                else
                                {
                                }

                                const size_t v274 = (static_cast<size_t>(v22) - static_cast<size_t>(v21));
                                const size_t v275 = (static_cast<size_t>(v274) + static_cast<size_t>(1));
                                struct loop_v276_Type
                                {
                                    struct
                                    {
                                        double m_theta;
                                        double m_count;
                                    } m_fst;

                                    size_t m_snd;
                                };

                                [[maybe_unused]] loop_v276_Type loop_v276;
                                loop_v276.m_fst.m_theta = 0.0;
                                loop_v276.m_fst.m_count = 0.0;
                                loop_v276.m_snd = 0;
                                for (std::size_t v277 = 0; v277 < v275; ++v277)
                                {
                                    const double v284 = std::get<0>(state.m_forward[v277]);
                                    const double v285 = std::get<1>(state.m_forward[v277]);
                                    const size_t v292 = (static_cast<size_t>(v274) - static_cast<size_t>(v277));
                                    const double v293 = std::get<0>(state.m_backward[v292]);
                                    const double v294 = std::get<1>(state.m_backward[v292]);
                                    const double v295 = (v284 + v293);
                                    const double v296 = (v285 + v294);
                                    const bool v297 = (loop_v276.m_fst.m_theta < v295);
                                    bool v298;
                                    if (v297)
                                    {
                                        v298 = true;
                                    }
                                    else
                                    {
                                        v298 = false;
                                    }

                                    bool v303;
                                    if (v298)
                                    {
                                        v303 = true;
                                    }
                                    else
                                    {
                                        const bool v299 = (v295 == loop_v276.m_fst.m_theta);
                                        bool v302;
                                        if (v299)
                                        {
                                            const bool v300 = (loop_v276.m_fst.m_count < v296);
                                            bool v301;
                                            if (v300)
                                            {
                                                v301 = true;
                                            }
                                            else
                                            {
                                                v301 = false;
                                            }

                                            v302 = v301;
                                        }
                                        else
                                        {
                                            v302 = false;
                                        }

                                        v303 = v302;
                                    }

                                    const bool v304 = (v303 == true);
                                    double v305;
                                    double v306;
                                    size_t v307;
                                    if (v304)
                                    {
                                        v305 = v295;
                                        v306 = v296;
                                        v307 = v277;
                                    }
                                    else
                                    {
                                        v305 = loop_v276.m_fst.m_theta;
                                        v306 = loop_v276.m_fst.m_count;
                                        v307 = loop_v276.m_snd;
                                    }

                                    loop_v276.m_fst.m_theta = v305;
                                    loop_v276.m_fst.m_count = v306;
                                    loop_v276.m_snd = v307;
                                }

                                const size_t v308 = (static_cast<size_t>(v21) + static_cast<size_t>(loop_v276.m_snd));
                                const bool v309 = (v308 < 257);
                                size_t v310;
                                if (v309)
                                {
                                    v310 = v308;
                                }
                                else
                                {
                                    v310 = v22;
                                }

                                std::get<0>(std::get<0>(state.m_pending[v12])) = v95;
                                std::get<1>(std::get<0>(state.m_pending[v12])) = v20;
                                std::get<0>(std::get<1>(state.m_pending[v12])) = v310;
                                std::get<1>(std::get<1>(state.m_pending[v12])) = v22;
                                const size_t v311 = (static_cast<size_t>(v12) + static_cast<size_t>(1));
                                std::get<0>(std::get<0>(state.m_pending[v311])) = v19;
                                std::get<1>(std::get<0>(state.m_pending[v311])) = v95;
                                std::get<0>(std::get<1>(state.m_pending[v311])) = v21;
                                std::get<1>(std::get<1>(state.m_pending[v311])) = v310;
                                const size_t v312 = (static_cast<size_t>(v12) + static_cast<size_t>(2));
                                v313 = false;
                                v314 = v312;
                            }
                            else
                            {
                                v313 = true;
                                v314 = 0;
                            }

                            v315 = v313;
                            v316 = v314;
                        }

                        v317 = v315;
                        v318 = v316;
                    }
                    else
                    {
                        v317 = false;
                        v318 = v12;
                    }

                    v319 = v317;
                    v320 = v318;
                }
                else
                {
                    v319 = false;
                    v320 = v12;
                }

                v321 = v319;
                v322 = v320;
            }
            else
            {
                v321 = true;
                v322 = 0;
            }

            loop_v9 = v322;
            if (v321)
            {
                break;
            }
        }

    }

};
