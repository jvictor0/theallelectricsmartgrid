#pragma once

// Generated from DSP.SpectralModel.DeepVocoder.track. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "SpectralMatcher32.hpp"
struct DeepVocoderTracking32
{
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
                            std::array<float, 4096> m_table;
                        } m_input;

                        struct
                        {
                            std::array<float, 2048> m_real;
                            std::array<float, 2048> m_imag;
                        } m_analysis;

                        struct
                        {
                            std::array<float, 2048> m_real;
                            std::array<float, 2048> m_imag;
                        } m_synthesis;

                        struct
                        {
                            std::array<float, 4096> m_table;
                        } m_output;

                    } m_transform;

                    struct
                    {
                        std::array<float, 4097> m_real;
                        std::array<float, 4097> m_imag;
                    } m_hann;

                    struct
                    {
                        std::array<std::tuple<float, float, float>, 1023> m_entries;
                    } m_peaks;

                    size_t m_count;
                } m_extraction;

                struct
                {
                    std::array<std::tuple<float, float, float>, 256> m_atoms;
                    std::array<std::tuple<float, float>, 256> m_peaks;
                    std::array<std::tuple<double, double>, 257> m_forward;
                    std::array<std::tuple<double, double>, 257> m_backward;
                    std::array<size_t, 256> m_assignment;
                    std::array<std::tuple<std::tuple<size_t, size_t>, std::tuple<size_t, size_t>>, 9> m_pending;
                } m_matcher;

                struct
                {
                    std::array<std::tuple<float, float, float, float, std::tuple<float, size_t>, float, float, size_t>, 512> m_entries;
                } m_atoms;

                size_t m_count;
                std::array<float, 2048> m_residual;
                std::array<float, 2048> m_binLogFrequencies;
                std::array<bool, 256> m_claimed;
            } m_model;

            std::array<size_t, 256> m_previousToCurrent;
        } m_tracker;

        std::array<std::tuple<std::tuple<float, float, float, float, float, float>, size_t>, 9> m_voices;
    };

    struct Input
    {
        std::array<std::tuple<float, float, float, float, float, float>, 9> m_controls;
        struct
        {
            size_t m_budget;
            float m_attackHops;
            float m_decayHops;
        } m_tracking;

    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const double v0 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
        const double v1 = (v0 * 0x1fef9db22d0e56p-54);
        const double v2 = static_cast<double>(input.m_tracking.m_attackHops);
        const double v3 = (1.0 / v2);
        const bool v4 = (v1 <= v3);
        double v9;
        if (v4)
        {
            const double v5 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
            const double v6 = (v5 * 0x1fef9db22d0e56p-54);
            v9 = v6;
        }
        else
        {
            const double v7 = static_cast<double>(input.m_tracking.m_attackHops);
            const double v8 = (1.0 / v7);
            v9 = v8;
        }

        const double v10 = (-v9);
        const double v11 = std::exp(v10);
        const double v12 = (1.0 - v11);
        const float v13 = static_cast<float>(v12);
        const double v14 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
        const double v15 = (v14 * 0x1fef9db22d0e56p-54);
        const double v16 = static_cast<double>(input.m_tracking.m_decayHops);
        const double v17 = (1.0 / v16);
        const bool v18 = (v15 <= v17);
        double v23;
        if (v18)
        {
            const double v19 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
            const double v20 = (v19 * 0x1fef9db22d0e56p-54);
            v23 = v20;
        }
        else
        {
            const double v21 = static_cast<double>(input.m_tracking.m_decayHops);
            const double v22 = (1.0 / v21);
            v23 = v22;
        }

        const double v24 = (-v23);
        const double v25 = std::exp(v24);
        const double v26 = (1.0 - v25);
        const float v27 = static_cast<float>(v26);
        const size_t v28 = state.m_tracker.m_model.m_count;
        struct loop_v29_Type
        {
        };

        [[maybe_unused]] loop_v29_Type loop_v29;
        for (std::size_t v30 = 0; v30 < v28; ++v30)
        {
            const float v31 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v30]);
            const float v32 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v30]);
            const float v33 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v30]);
            const float v34 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v30]);
            const float v35 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v30]));
            const size_t v36 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v30]));
            const float v37 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v30]);
            const float v38 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v30]);
            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v30]) = v31;
            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v30]) = v32;
            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v30]) = v33;
            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v30]) = v34;
            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v30])) = v35;
            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v30])) = v36;
            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v30]) = v37;
            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v30]) = v38;
            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v30]) = v30;
        }

        const size_t v40 = state.m_tracker.m_model.m_extraction.m_count;
        const bool v41 = (v40 < input.m_tracking.m_budget);
        size_t v42;
        if (v41)
        {
            v42 = v40;
        }
        else
        {
            v42 = input.m_tracking.m_budget;
        }

        const size_t v43 = state.m_tracker.m_model.m_count;
        const bool v44 = (input.m_tracking.m_budget < v40);
        size_t v45;
        if (v44)
        {
            v45 = v40;
        }
        else
        {
            v45 = 0;
        }

        const size_t v46 = (static_cast<size_t>(v45) / static_cast<size_t>(2));
        struct loop_v47_Type
        {
        };

        [[maybe_unused]] loop_v47_Type loop_v47;
        for (std::size_t v48 = 0; v48 < v46; ++v48)
        {
            const size_t v49 = (static_cast<size_t>(v48) + static_cast<size_t>(1));
            const size_t v50 = (static_cast<size_t>(v46) - static_cast<size_t>(v49));
            [[maybe_unused]] size_t loop_v51;
            loop_v51 = v50;
            for (std::size_t v52 = 0; v52 < 12; ++v52)
            {
                const size_t v53 = (static_cast<size_t>(loop_v51) * static_cast<size_t>(2));
                const size_t v54 = (static_cast<size_t>(v53) + static_cast<size_t>(1));
                const bool v55 = (v54 < v45);
                bool v116;
                size_t v117;
                if (v55)
                {
                    const size_t v56 = (static_cast<size_t>(v54) + static_cast<size_t>(1));
                    const bool v57 = (v56 < v45);
                    bool v114;
                    size_t v115;
                    if (v57)
                    {
                        const float v60 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v54]);
                        const float v64 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v56]);
                        const bool v66 = (v64 < v60);
                        bool v67;
                        if (v66)
                        {
                            v67 = true;
                        }
                        else
                        {
                            v67 = false;
                        }

                        const bool v68 = (v67 == true);
                        size_t v69;
                        if (v68)
                        {
                            v69 = v56;
                        }
                        else
                        {
                            v69 = v54;
                        }

                        const float v72 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v51]);
                        const float v76 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v69]);
                        const bool v78 = (v76 < v72);
                        bool v79;
                        if (v78)
                        {
                            v79 = true;
                        }
                        else
                        {
                            v79 = false;
                        }

                        const bool v80 = (v79 == true);
                        bool v90;
                        size_t v91;
                        if (v80)
                        {
                            const float v82 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v51]);
                            const float v83 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v51]);
                            const float v84 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v51]);
                            const float v86 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v69]);
                            const float v87 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v69]);
                            const float v88 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v69]);
                            const size_t v89 = loop_v51;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v89]) = v86;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v89]) = v87;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v89]) = v88;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v69]) = v82;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v69]) = v83;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v69]) = v84;
                            v90 = false;
                            v91 = v69;
                        }
                        else
                        {
                            v90 = true;
                            v91 = loop_v51;
                        }

                        v114 = v90;
                        v115 = v91;
                    }
                    else
                    {
                        const float v94 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v51]);
                        const float v98 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v54]);
                        const bool v100 = (v98 < v94);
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
                        bool v112;
                        size_t v113;
                        if (v102)
                        {
                            const float v104 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v51]);
                            const float v105 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v51]);
                            const float v106 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v51]);
                            const float v108 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v54]);
                            const float v109 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v54]);
                            const float v110 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v54]);
                            const size_t v111 = loop_v51;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v111]) = v108;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v111]) = v109;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v111]) = v110;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v54]) = v104;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v54]) = v105;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v54]) = v106;
                            v112 = false;
                            v113 = v54;
                        }
                        else
                        {
                            v112 = true;
                            v113 = loop_v51;
                        }

                        v114 = v112;
                        v115 = v113;
                    }

                    v116 = v114;
                    v117 = v115;
                }
                else
                {
                    v116 = true;
                    v117 = loop_v51;
                }

                loop_v51 = v117;
                if (v116)
                {
                    break;
                }
            }

        }

        struct loop_v118_Type
        {
        };

        [[maybe_unused]] loop_v118_Type loop_v118;
        for (std::size_t v119 = 0; v119 < v45; ++v119)
        {
            const size_t v120 = (static_cast<size_t>(v119) + static_cast<size_t>(1));
            const size_t v121 = (static_cast<size_t>(v45) - static_cast<size_t>(v120));
            const bool v122 = (0 < v121);
            if (v122)
            {
                const float v124 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v125 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v126 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v128 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v121]);
                const float v129 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v121]);
                const float v130 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v121]);
                const size_t v131 = 0;
                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v131]) = v128;
                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v131]) = v129;
                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v131]) = v130;
                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v121]) = v124;
                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v121]) = v125;
                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v121]) = v126;
                [[maybe_unused]] size_t loop_v132;
                loop_v132 = 0;
                for (std::size_t v133 = 0; v133 < 12; ++v133)
                {
                    const size_t v134 = (static_cast<size_t>(loop_v132) * static_cast<size_t>(2));
                    const size_t v135 = (static_cast<size_t>(v134) + static_cast<size_t>(1));
                    const bool v136 = (v135 < v121);
                    bool v197;
                    size_t v198;
                    if (v136)
                    {
                        const size_t v137 = (static_cast<size_t>(v135) + static_cast<size_t>(1));
                        const bool v138 = (v137 < v121);
                        bool v195;
                        size_t v196;
                        if (v138)
                        {
                            const float v141 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]);
                            const float v145 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v137]);
                            const bool v147 = (v145 < v141);
                            bool v148;
                            if (v147)
                            {
                                v148 = true;
                            }
                            else
                            {
                                v148 = false;
                            }

                            const bool v149 = (v148 == true);
                            size_t v150;
                            if (v149)
                            {
                                v150 = v137;
                            }
                            else
                            {
                                v150 = v135;
                            }

                            const float v153 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                            const float v157 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]);
                            const bool v159 = (v157 < v153);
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
                            bool v171;
                            size_t v172;
                            if (v161)
                            {
                                const float v163 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                                const float v164 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                                const float v165 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                                const float v167 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]);
                                const float v168 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]);
                                const float v169 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]);
                                const size_t v170 = loop_v132;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v170]) = v167;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v170]) = v168;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v170]) = v169;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]) = v163;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]) = v164;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]) = v165;
                                v171 = false;
                                v172 = v150;
                            }
                            else
                            {
                                v171 = true;
                                v172 = loop_v132;
                            }

                            v195 = v171;
                            v196 = v172;
                        }
                        else
                        {
                            const float v175 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                            const float v179 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]);
                            const bool v181 = (v179 < v175);
                            bool v182;
                            if (v181)
                            {
                                v182 = true;
                            }
                            else
                            {
                                v182 = false;
                            }

                            const bool v183 = (v182 == true);
                            bool v193;
                            size_t v194;
                            if (v183)
                            {
                                const float v185 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                                const float v186 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                                const float v187 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                                const float v189 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]);
                                const float v190 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]);
                                const float v191 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]);
                                const size_t v192 = loop_v132;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v192]) = v189;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v192]) = v190;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v192]) = v191;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]) = v185;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]) = v186;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]) = v187;
                                v193 = false;
                                v194 = v135;
                            }
                            else
                            {
                                v193 = true;
                                v194 = loop_v132;
                            }

                            v195 = v193;
                            v196 = v194;
                        }

                        v197 = v195;
                        v198 = v196;
                    }
                    else
                    {
                        v197 = true;
                        v198 = loop_v132;
                    }

                    loop_v132 = v198;
                    if (v197)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v199 = (static_cast<size_t>(v42) / static_cast<size_t>(2));
        struct loop_v200_Type
        {
        };

        [[maybe_unused]] loop_v200_Type loop_v200;
        for (std::size_t v201 = 0; v201 < v199; ++v201)
        {
            const size_t v202 = (static_cast<size_t>(v201) + static_cast<size_t>(1));
            const size_t v203 = (static_cast<size_t>(v199) - static_cast<size_t>(v202));
            [[maybe_unused]] size_t loop_v204;
            loop_v204 = v203;
            for (std::size_t v205 = 0; v205 < 12; ++v205)
            {
                const size_t v206 = (static_cast<size_t>(loop_v204) * static_cast<size_t>(2));
                const size_t v207 = (static_cast<size_t>(v206) + static_cast<size_t>(1));
                const bool v208 = (v207 < v42);
                bool v269;
                size_t v270;
                if (v208)
                {
                    const size_t v209 = (static_cast<size_t>(v207) + static_cast<size_t>(1));
                    const bool v210 = (v209 < v42);
                    bool v267;
                    size_t v268;
                    if (v210)
                    {
                        const float v212 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v207]);
                        const float v216 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v209]);
                        const bool v219 = (v212 < v216);
                        bool v220;
                        if (v219)
                        {
                            v220 = true;
                        }
                        else
                        {
                            v220 = false;
                        }

                        const bool v221 = (v220 == true);
                        size_t v222;
                        if (v221)
                        {
                            v222 = v209;
                        }
                        else
                        {
                            v222 = v207;
                        }

                        const float v224 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v204]);
                        const float v228 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v222]);
                        const bool v231 = (v224 < v228);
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
                        bool v243;
                        size_t v244;
                        if (v233)
                        {
                            const float v235 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v204]);
                            const float v236 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v204]);
                            const float v237 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v204]);
                            const float v239 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v222]);
                            const float v240 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v222]);
                            const float v241 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v222]);
                            const size_t v242 = loop_v204;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v242]) = v239;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v242]) = v240;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v242]) = v241;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v222]) = v235;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v222]) = v236;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v222]) = v237;
                            v243 = false;
                            v244 = v222;
                        }
                        else
                        {
                            v243 = true;
                            v244 = loop_v204;
                        }

                        v267 = v243;
                        v268 = v244;
                    }
                    else
                    {
                        const float v246 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v204]);
                        const float v250 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v207]);
                        const bool v253 = (v246 < v250);
                        bool v254;
                        if (v253)
                        {
                            v254 = true;
                        }
                        else
                        {
                            v254 = false;
                        }

                        const bool v255 = (v254 == true);
                        bool v265;
                        size_t v266;
                        if (v255)
                        {
                            const float v257 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v204]);
                            const float v258 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v204]);
                            const float v259 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v204]);
                            const float v261 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v207]);
                            const float v262 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v207]);
                            const float v263 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v207]);
                            const size_t v264 = loop_v204;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v264]) = v261;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v264]) = v262;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v264]) = v263;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v207]) = v257;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v207]) = v258;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v207]) = v259;
                            v265 = false;
                            v266 = v207;
                        }
                        else
                        {
                            v265 = true;
                            v266 = loop_v204;
                        }

                        v267 = v265;
                        v268 = v266;
                    }

                    v269 = v267;
                    v270 = v268;
                }
                else
                {
                    v269 = true;
                    v270 = loop_v204;
                }

                loop_v204 = v270;
                if (v269)
                {
                    break;
                }
            }

        }

        struct loop_v271_Type
        {
        };

        [[maybe_unused]] loop_v271_Type loop_v271;
        for (std::size_t v272 = 0; v272 < v42; ++v272)
        {
            const size_t v273 = (static_cast<size_t>(v272) + static_cast<size_t>(1));
            const size_t v274 = (static_cast<size_t>(v42) - static_cast<size_t>(v273));
            const bool v275 = (0 < v274);
            if (v275)
            {
                const float v277 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v278 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v279 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v281 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]);
                const float v282 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]);
                const float v283 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]);
                const size_t v284 = 0;
                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v284]) = v281;
                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v284]) = v282;
                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v284]) = v283;
                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]) = v277;
                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]) = v278;
                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]) = v279;
                [[maybe_unused]] size_t loop_v285;
                loop_v285 = 0;
                for (std::size_t v286 = 0; v286 < 12; ++v286)
                {
                    const size_t v287 = (static_cast<size_t>(loop_v285) * static_cast<size_t>(2));
                    const size_t v288 = (static_cast<size_t>(v287) + static_cast<size_t>(1));
                    const bool v289 = (v288 < v274);
                    bool v350;
                    size_t v351;
                    if (v289)
                    {
                        const size_t v290 = (static_cast<size_t>(v288) + static_cast<size_t>(1));
                        const bool v291 = (v290 < v274);
                        bool v348;
                        size_t v349;
                        if (v291)
                        {
                            const float v293 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                            const float v297 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v290]);
                            const bool v300 = (v293 < v297);
                            bool v301;
                            if (v300)
                            {
                                v301 = true;
                            }
                            else
                            {
                                v301 = false;
                            }

                            const bool v302 = (v301 == true);
                            size_t v303;
                            if (v302)
                            {
                                v303 = v290;
                            }
                            else
                            {
                                v303 = v288;
                            }

                            const float v305 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v309 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]);
                            const bool v312 = (v305 < v309);
                            bool v313;
                            if (v312)
                            {
                                v313 = true;
                            }
                            else
                            {
                                v313 = false;
                            }

                            const bool v314 = (v313 == true);
                            bool v324;
                            size_t v325;
                            if (v314)
                            {
                                const float v316 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                                const float v317 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                                const float v318 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                                const float v320 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]);
                                const float v321 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]);
                                const float v322 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]);
                                const size_t v323 = loop_v285;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v323]) = v320;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v323]) = v321;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v323]) = v322;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]) = v316;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]) = v317;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]) = v318;
                                v324 = false;
                                v325 = v303;
                            }
                            else
                            {
                                v324 = true;
                                v325 = loop_v285;
                            }

                            v348 = v324;
                            v349 = v325;
                        }
                        else
                        {
                            const float v327 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v331 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                            const bool v334 = (v327 < v331);
                            bool v335;
                            if (v334)
                            {
                                v335 = true;
                            }
                            else
                            {
                                v335 = false;
                            }

                            const bool v336 = (v335 == true);
                            bool v346;
                            size_t v347;
                            if (v336)
                            {
                                const float v338 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                                const float v339 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                                const float v340 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                                const float v342 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                                const float v343 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                                const float v344 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                                const size_t v345 = loop_v285;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]) = v342;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]) = v343;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]) = v344;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]) = v338;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]) = v339;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]) = v340;
                                v346 = false;
                                v347 = v288;
                            }
                            else
                            {
                                v346 = true;
                                v347 = loop_v285;
                            }

                            v348 = v346;
                            v349 = v347;
                        }

                        v350 = v348;
                        v351 = v349;
                    }
                    else
                    {
                        v350 = true;
                        v351 = loop_v285;
                    }

                    loop_v285 = v351;
                    if (v350)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v352 = (static_cast<size_t>(v43) / static_cast<size_t>(2));
        struct loop_v353_Type
        {
        };

        [[maybe_unused]] loop_v353_Type loop_v353;
        for (std::size_t v354 = 0; v354 < v352; ++v354)
        {
            const size_t v355 = (static_cast<size_t>(v354) + static_cast<size_t>(1));
            const size_t v356 = (static_cast<size_t>(v352) - static_cast<size_t>(v355));
            [[maybe_unused]] size_t loop_v357;
            loop_v357 = v356;
            for (std::size_t v358 = 0; v358 < 12; ++v358)
            {
                const size_t v359 = (static_cast<size_t>(loop_v357) * static_cast<size_t>(2));
                const size_t v360 = (static_cast<size_t>(v359) + static_cast<size_t>(1));
                const bool v361 = (v360 < v43);
                bool v482;
                size_t v483;
                if (v361)
                {
                    const size_t v362 = (static_cast<size_t>(v360) + static_cast<size_t>(1));
                    const bool v363 = (v362 < v43);
                    bool v480;
                    size_t v481;
                    if (v363)
                    {
                        const float v366 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v360]);
                        const float v376 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v362]);
                        const bool v384 = (v366 < v376);
                        bool v385;
                        if (v384)
                        {
                            v385 = true;
                        }
                        else
                        {
                            v385 = false;
                        }

                        const bool v386 = (v385 == true);
                        size_t v387;
                        if (v386)
                        {
                            v387 = v362;
                        }
                        else
                        {
                            v387 = v360;
                        }

                        const float v390 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                        const float v400 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v387]);
                        const bool v408 = (v390 < v400);
                        bool v409;
                        if (v408)
                        {
                            v409 = true;
                        }
                        else
                        {
                            v409 = false;
                        }

                        const bool v410 = (v409 == true);
                        bool v432;
                        size_t v433;
                        if (v410)
                        {
                            const float v412 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const float v413 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const float v414 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const float v415 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const float v416 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]));
                            const size_t v417 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]));
                            const float v418 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const float v419 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const size_t v420 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const float v422 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v387]);
                            const float v423 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v387]);
                            const float v424 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v387]);
                            const float v425 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v387]);
                            const float v426 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v387]));
                            const size_t v427 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v387]));
                            const float v428 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v387]);
                            const float v429 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v387]);
                            const size_t v430 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v387]);
                            const size_t v431 = loop_v357;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v431]) = v422;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v431]) = v423;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v431]) = v424;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v431]) = v425;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v431])) = v426;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v431])) = v427;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v431]) = v428;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v431]) = v429;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v431]) = v430;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v387]) = v412;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v387]) = v413;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v387]) = v414;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v387]) = v415;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v387])) = v416;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v387])) = v417;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v387]) = v418;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v387]) = v419;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v387]) = v420;
                            v432 = false;
                            v433 = v387;
                        }
                        else
                        {
                            v432 = true;
                            v433 = loop_v357;
                        }

                        v480 = v432;
                        v481 = v433;
                    }
                    else
                    {
                        const float v436 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                        const float v446 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v360]);
                        const bool v454 = (v436 < v446);
                        bool v455;
                        if (v454)
                        {
                            v455 = true;
                        }
                        else
                        {
                            v455 = false;
                        }

                        const bool v456 = (v455 == true);
                        bool v478;
                        size_t v479;
                        if (v456)
                        {
                            const float v458 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const float v459 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const float v460 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const float v461 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const float v462 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]));
                            const size_t v463 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]));
                            const float v464 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const float v465 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const size_t v466 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v357]);
                            const float v468 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v360]);
                            const float v469 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v360]);
                            const float v470 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v360]);
                            const float v471 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v360]);
                            const float v472 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v360]));
                            const size_t v473 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v360]));
                            const float v474 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v360]);
                            const float v475 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v360]);
                            const size_t v476 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v360]);
                            const size_t v477 = loop_v357;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v477]) = v468;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v477]) = v469;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v477]) = v470;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v477]) = v471;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v477])) = v472;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v477])) = v473;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v477]) = v474;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v477]) = v475;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v477]) = v476;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v360]) = v458;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v360]) = v459;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v360]) = v460;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v360]) = v461;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v360])) = v462;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v360])) = v463;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v360]) = v464;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v360]) = v465;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v360]) = v466;
                            v478 = false;
                            v479 = v360;
                        }
                        else
                        {
                            v478 = true;
                            v479 = loop_v357;
                        }

                        v480 = v478;
                        v481 = v479;
                    }

                    v482 = v480;
                    v483 = v481;
                }
                else
                {
                    v482 = true;
                    v483 = loop_v357;
                }

                loop_v357 = v483;
                if (v482)
                {
                    break;
                }
            }

        }

        struct loop_v484_Type
        {
        };

        [[maybe_unused]] loop_v484_Type loop_v484;
        for (std::size_t v485 = 0; v485 < v43; ++v485)
        {
            const size_t v486 = (static_cast<size_t>(v485) + static_cast<size_t>(1));
            const size_t v487 = (static_cast<size_t>(v43) - static_cast<size_t>(v486));
            const bool v488 = (0 < v487);
            if (v488)
            {
                const float v490 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v491 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v492 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v493 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v494 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v495 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v496 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v497 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v498 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v500 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v487]);
                const float v501 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v487]);
                const float v502 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v487]);
                const float v503 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v487]);
                const float v504 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v487]));
                const size_t v505 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v487]));
                const float v506 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v487]);
                const float v507 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v487]);
                const size_t v508 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v487]);
                const size_t v509 = 0;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v509]) = v500;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v509]) = v501;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v509]) = v502;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v509]) = v503;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v509])) = v504;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v509])) = v505;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v509]) = v506;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v509]) = v507;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v509]) = v508;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v487]) = v490;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v487]) = v491;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v487]) = v492;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v487]) = v493;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v487])) = v494;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v487])) = v495;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v487]) = v496;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v487]) = v497;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v487]) = v498;
                [[maybe_unused]] size_t loop_v510;
                loop_v510 = 0;
                for (std::size_t v511 = 0; v511 < 12; ++v511)
                {
                    const size_t v512 = (static_cast<size_t>(loop_v510) * static_cast<size_t>(2));
                    const size_t v513 = (static_cast<size_t>(v512) + static_cast<size_t>(1));
                    const bool v514 = (v513 < v487);
                    bool v635;
                    size_t v636;
                    if (v514)
                    {
                        const size_t v515 = (static_cast<size_t>(v513) + static_cast<size_t>(1));
                        const bool v516 = (v515 < v487);
                        bool v633;
                        size_t v634;
                        if (v516)
                        {
                            const float v519 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v513]);
                            const float v529 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v515]);
                            const bool v537 = (v519 < v529);
                            bool v538;
                            if (v537)
                            {
                                v538 = true;
                            }
                            else
                            {
                                v538 = false;
                            }

                            const bool v539 = (v538 == true);
                            size_t v540;
                            if (v539)
                            {
                                v540 = v515;
                            }
                            else
                            {
                                v540 = v513;
                            }

                            const float v543 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                            const float v553 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v540]);
                            const bool v561 = (v543 < v553);
                            bool v562;
                            if (v561)
                            {
                                v562 = true;
                            }
                            else
                            {
                                v562 = false;
                            }

                            const bool v563 = (v562 == true);
                            bool v585;
                            size_t v586;
                            if (v563)
                            {
                                const float v565 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const float v566 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const float v567 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const float v568 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const float v569 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]));
                                const size_t v570 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]));
                                const float v571 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const float v572 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const size_t v573 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const float v575 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v540]);
                                const float v576 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v540]);
                                const float v577 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v540]);
                                const float v578 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v540]);
                                const float v579 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v540]));
                                const size_t v580 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v540]));
                                const float v581 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v540]);
                                const float v582 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v540]);
                                const size_t v583 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v540]);
                                const size_t v584 = loop_v510;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v584]) = v575;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v584]) = v576;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v584]) = v577;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v584]) = v578;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v584])) = v579;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v584])) = v580;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v584]) = v581;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v584]) = v582;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v584]) = v583;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v540]) = v565;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v540]) = v566;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v540]) = v567;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v540]) = v568;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v540])) = v569;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v540])) = v570;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v540]) = v571;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v540]) = v572;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v540]) = v573;
                                v585 = false;
                                v586 = v540;
                            }
                            else
                            {
                                v585 = true;
                                v586 = loop_v510;
                            }

                            v633 = v585;
                            v634 = v586;
                        }
                        else
                        {
                            const float v589 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                            const float v599 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v513]);
                            const bool v607 = (v589 < v599);
                            bool v608;
                            if (v607)
                            {
                                v608 = true;
                            }
                            else
                            {
                                v608 = false;
                            }

                            const bool v609 = (v608 == true);
                            bool v631;
                            size_t v632;
                            if (v609)
                            {
                                const float v611 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const float v612 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const float v613 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const float v614 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const float v615 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]));
                                const size_t v616 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]));
                                const float v617 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const float v618 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const size_t v619 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v510]);
                                const float v621 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v513]);
                                const float v622 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v513]);
                                const float v623 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v513]);
                                const float v624 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v513]);
                                const float v625 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v513]));
                                const size_t v626 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v513]));
                                const float v627 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v513]);
                                const float v628 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v513]);
                                const size_t v629 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v513]);
                                const size_t v630 = loop_v510;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v630]) = v621;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v630]) = v622;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v630]) = v623;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v630]) = v624;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v630])) = v625;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v630])) = v626;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v630]) = v627;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v630]) = v628;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v630]) = v629;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v513]) = v611;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v513]) = v612;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v513]) = v613;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v513]) = v614;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v513])) = v615;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v513])) = v616;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v513]) = v617;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v513]) = v618;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v513]) = v619;
                                v631 = false;
                                v632 = v513;
                            }
                            else
                            {
                                v631 = true;
                                v632 = loop_v510;
                            }

                            v633 = v631;
                            v634 = v632;
                        }

                        v635 = v633;
                        v636 = v634;
                    }
                    else
                    {
                        v635 = true;
                        v636 = loop_v510;
                    }

                    loop_v510 = v636;
                    if (v635)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v637_Type
        {
        };

        [[maybe_unused]] loop_v637_Type loop_v637;
        for (std::size_t v638 = 0; v638 < v43; ++v638)
        {
            const float v640 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v638]);
            const float v646 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v638]);
            const float v648 = (1.0f / 0xc00000p-20f);
            std::get<0>(state.m_tracker.m_model.m_matcher.m_atoms[v638]) = v640;
            std::get<1>(state.m_tracker.m_model.m_matcher.m_atoms[v638]) = v646;
            std::get<2>(state.m_tracker.m_model.m_matcher.m_atoms[v638]) = v648;
        }

        struct loop_v649_Type
        {
        };

        [[maybe_unused]] loop_v649_Type loop_v649;
        for (std::size_t v650 = 0; v650 < v42; ++v650)
        {
            const float v651 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v650]);
            const float v652 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v650]);
            const double v654 = static_cast<double>(v651);
            const double v655 = std::log2(v654);
            const float v656 = static_cast<float>(v655);
            std::get<0>(state.m_tracker.m_model.m_matcher.m_peaks[v650]) = v656;
            std::get<1>(state.m_tracker.m_model.m_matcher.m_peaks[v650]) = v652;
            const bool v657 = false;
            state.m_tracker.m_model.m_claimed[v650] = v657;
        }

        SpectralMatcher32::Input v658;
        v658.m_atoms = v43;
        v658.m_peaks = v42;
        SpectralMatcher32::Process(state.m_tracker.m_model.m_matcher, v658);
        struct loop_v659_Type
        {
        };

        [[maybe_unused]] loop_v659_Type loop_v659;
        for (std::size_t v660 = 0; v660 < v43; ++v660)
        {
            const float v661 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v660]);
            const float v662 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v660]);
            const float v664 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v660]);
            const float v665 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v660]));
            const size_t v666 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v660]));
            const float v667 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v660]);
            const float v668 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v660]);
            const size_t v669 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v660]);
            const size_t v670 = state.m_tracker.m_model.m_matcher.m_assignment[v660];
            const bool v671 = (v670 < v42);
            if (v671)
            {
                const float v672 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v670]);
                const float v673 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v670]);
                const float v674 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v670]);
                const float v675 = std::get<0>(state.m_tracker.m_model.m_matcher.m_peaks[v670]);
                const bool v676 = true;
                state.m_tracker.m_model.m_claimed[v670] = v676;
                const bool v677 = (v668 <= v673);
                float v678;
                float v679;
                float v680;
                float v681;
                size_t v682;
                if (v677)
                {
                    v678 = v672;
                    v679 = v675;
                    v680 = v674;
                    v681 = 0.0f;
                    v682 = 0;
                }
                else
                {
                    v678 = v661;
                    v679 = v662;
                    v680 = v664;
                    v681 = v665;
                    v682 = v666;
                }

                const float v683 = (v678 - v667);
                const float v684 = (1.0f * v683);
                const float v685 = (v667 + v684);
                const bool v686 = (v668 < v673);
                float v687;
                if (v686)
                {
                    v687 = v13;
                }
                else
                {
                    v687 = v27;
                }

                const float v688 = (v673 - v668);
                const float v689 = (v687 * v688);
                const float v690 = (v668 + v689);
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v678;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v679;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v673;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v680;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v660])) = v681;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v660])) = v682;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v685;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v690;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v669;
            }
            else
            {
                const float v691 = std::get<2>(state.m_tracker.m_model.m_matcher.m_atoms[v660]);
                const float v692 = (v662 + v691);
                struct loop_v693_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v693_Type loop_v693;
                loop_v693.m_fst = false;
                loop_v693.m_snd = 0;
                for (std::size_t v694 = 0; v694 < v42; ++v694)
                {
                    const bool v695 = (loop_v693.m_snd < 256);
                    bool v725;
                    bool v726;
                    size_t v727;
                    if (v695)
                    {
                        const float v696 = std::get<0>(state.m_tracker.m_model.m_matcher.m_peaks[loop_v693.m_snd]);
                        const float v697 = std::get<1>(state.m_tracker.m_model.m_matcher.m_peaks[loop_v693.m_snd]);
                        const bool v698 = (v692 < v696);
                        bool v722;
                        bool v723;
                        size_t v724;
                        if (v698)
                        {
                            v722 = true;
                            v723 = false;
                            v724 = loop_v693.m_snd;
                        }
                        else
                        {
                            const float v699 = (v696 - v662);
                            const bool v700 = (v699 < 0.0f);
                            float v702;
                            if (v700)
                            {
                                const float v701 = (-v699);
                                v702 = v701;
                            }
                            else
                            {
                                v702 = v699;
                            }

                            const bool v703 = (v691 < v702);
                            bool v704;
                            if (v703)
                            {
                                v704 = true;
                            }
                            else
                            {
                                v704 = false;
                            }

                            bool v708;
                            if (v704)
                            {
                                v708 = true;
                            }
                            else
                            {
                                const float v705 = (v697 / v668);
                                const bool v706 = (v705 < 0x83126fp-33f);
                                bool v707;
                                if (v706)
                                {
                                    v707 = true;
                                }
                                else
                                {
                                    v707 = false;
                                }

                                v708 = v707;
                            }

                            const bool v709 = (v708 == true);
                            float v716;
                            if (v709)
                            {
                                const float v710 = (-1.0f);
                                v716 = v710;
                            }
                            else
                            {
                                const bool v711 = (v691 <= 0.0f);
                                float v715;
                                if (v711)
                                {
                                    v715 = v697;
                                }
                                else
                                {
                                    const float v712 = (v702 / v691);
                                    const float v713 = (1.0f - v712);
                                    const float v714 = (v697 * v713);
                                    v715 = v714;
                                }

                                v716 = v715;
                            }

                            const bool v717 = (v668 < v716);
                            bool v719;
                            bool v720;
                            size_t v721;
                            if (v717)
                            {
                                v719 = true;
                                v720 = true;
                                v721 = loop_v693.m_snd;
                            }
                            else
                            {
                                const size_t v718 = (static_cast<size_t>(loop_v693.m_snd) + static_cast<size_t>(1));
                                v719 = false;
                                v720 = false;
                                v721 = v718;
                            }

                            v722 = v719;
                            v723 = v720;
                            v724 = v721;
                        }

                        v725 = v722;
                        v726 = v723;
                        v727 = v724;
                    }
                    else
                    {
                        v725 = true;
                        v726 = false;
                        v727 = loop_v693.m_snd;
                    }

                    loop_v693.m_fst = v726;
                    loop_v693.m_snd = v727;
                    if (v725)
                    {
                        break;
                    }
                }

                const bool v728 = (loop_v693.m_fst == true);
                float v735;
                float v736;
                if (v728)
                {
                    v735 = v667;
                    v736 = 0.0f;
                }
                else
                {
                    const float v729 = (v661 - v667);
                    const float v730 = (1.0f * v729);
                    const float v731 = (v667 + v730);
                    const float v732 = (0.0f - v668);
                    const float v733 = (v27 * v732);
                    const float v734 = (v668 + v733);
                    v735 = v731;
                    v736 = v734;
                }

                const float v737 = 0.0f;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v661;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v662;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v737;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v664;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v660])) = v665;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v660])) = v666;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v735;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v736;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v660]) = v669;
            }

        }

        [[maybe_unused]] size_t loop_v738;
        loop_v738 = v43;
        for (std::size_t v739 = 0; v739 < v42; ++v739)
        {
            const float v740 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v739]);
            const float v741 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v739]);
            const float v742 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v739]);
            const bool v743 = state.m_tracker.m_model.m_claimed[v739];
            const bool v744 = !v743;
            bool v747;
            if (v744)
            {
                const bool v745 = (0xa7c5acp-40f <= v741);
                bool v746;
                if (v745)
                {
                    v746 = true;
                }
                else
                {
                    v746 = false;
                }

                v747 = v746;
            }
            else
            {
                v747 = false;
            }

            const bool v748 = (v747 == true);
            size_t v765;
            if (v748)
            {
                const bool v749 = (loop_v738 < 512);
                size_t v764;
                if (v749)
                {
                    const float v750 = std::get<0>(state.m_tracker.m_model.m_matcher.m_peaks[v739]);
                    const float v751 = (v741 - 0.0f);
                    const float v752 = (v13 * v751);
                    const float v753 = (0.0f + v752);
                    const bool v754 = (0xa7c5acp-40f <= v753);
                    float v758;
                    if (v754)
                    {
                        const float v755 = (v741 - 0.0f);
                        const float v756 = (v13 * v755);
                        const float v757 = (0.0f + v756);
                        v758 = v757;
                    }
                    else
                    {
                        v758 = 0xa7c5acp-40f;
                    }

                    const size_t v759 = loop_v738;
                    const float v760 = 0.0f;
                    const size_t v761 = 0;
                    const size_t v762 = 256;
                    std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v759]) = v740;
                    std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v759]) = v750;
                    std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v759]) = v741;
                    std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v759]) = v742;
                    std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v759])) = v760;
                    std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v759])) = v761;
                    std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v759]) = v740;
                    std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v759]) = v758;
                    std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v759]) = v762;
                    const size_t v763 = (static_cast<size_t>(loop_v738) + static_cast<size_t>(1));
                    v764 = v763;
                }
                else
                {
                    v764 = loop_v738;
                }

                v765 = v764;
            }
            else
            {
                v765 = loop_v738;
            }

            loop_v738 = v765;
        }

        const size_t v766 = (static_cast<size_t>(loop_v738) / static_cast<size_t>(2));
        struct loop_v767_Type
        {
        };

        [[maybe_unused]] loop_v767_Type loop_v767;
        for (std::size_t v768 = 0; v768 < v766; ++v768)
        {
            const size_t v769 = (static_cast<size_t>(v768) + static_cast<size_t>(1));
            const size_t v770 = (static_cast<size_t>(v766) - static_cast<size_t>(v769));
            [[maybe_unused]] size_t loop_v771;
            loop_v771 = v770;
            for (std::size_t v772 = 0; v772 < 12; ++v772)
            {
                const size_t v773 = (static_cast<size_t>(loop_v771) * static_cast<size_t>(2));
                const size_t v774 = (static_cast<size_t>(v773) + static_cast<size_t>(1));
                const bool v775 = (v774 < loop_v738);
                bool v920;
                size_t v921;
                if (v775)
                {
                    const size_t v776 = (static_cast<size_t>(v774) + static_cast<size_t>(1));
                    const bool v777 = (v776 < loop_v738);
                    bool v918;
                    size_t v919;
                    if (v777)
                    {
                        const float v786 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v774]);
                        const float v796 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v776]);
                        const double v798 = static_cast<double>(v786);
                        const bool v799 = std::isfinite(v798);
                        const bool v800 = (v799 == true);
                        bool v807;
                        if (v800)
                        {
                            const double v801 = static_cast<double>(v796);
                            const bool v802 = std::isfinite(v801);
                            const bool v803 = !v802;
                            bool v806;
                            if (v803)
                            {
                                v806 = true;
                            }
                            else
                            {
                                const bool v804 = (v796 < v786);
                                bool v805;
                                if (v804)
                                {
                                    v805 = true;
                                }
                                else
                                {
                                    v805 = false;
                                }

                                v806 = v805;
                            }

                            v807 = v806;
                        }
                        else
                        {
                            v807 = false;
                        }

                        const bool v808 = (v807 == true);
                        size_t v809;
                        if (v808)
                        {
                            v809 = v776;
                        }
                        else
                        {
                            v809 = v774;
                        }

                        const float v818 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                        const float v828 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v809]);
                        const double v830 = static_cast<double>(v818);
                        const bool v831 = std::isfinite(v830);
                        const bool v832 = (v831 == true);
                        bool v839;
                        if (v832)
                        {
                            const double v833 = static_cast<double>(v828);
                            const bool v834 = std::isfinite(v833);
                            const bool v835 = !v834;
                            bool v838;
                            if (v835)
                            {
                                v838 = true;
                            }
                            else
                            {
                                const bool v836 = (v828 < v818);
                                bool v837;
                                if (v836)
                                {
                                    v837 = true;
                                }
                                else
                                {
                                    v837 = false;
                                }

                                v838 = v837;
                            }

                            v839 = v838;
                        }
                        else
                        {
                            v839 = false;
                        }

                        const bool v840 = (v839 == true);
                        bool v862;
                        size_t v863;
                        if (v840)
                        {
                            const float v842 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const float v843 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const float v844 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const float v845 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const float v846 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]));
                            const size_t v847 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]));
                            const float v848 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const float v849 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const size_t v850 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const float v852 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v809]);
                            const float v853 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v809]);
                            const float v854 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v809]);
                            const float v855 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v809]);
                            const float v856 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v809]));
                            const size_t v857 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v809]));
                            const float v858 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v809]);
                            const float v859 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v809]);
                            const size_t v860 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v809]);
                            const size_t v861 = loop_v771;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v861]) = v852;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v861]) = v853;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v861]) = v854;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v861]) = v855;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v861])) = v856;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v861])) = v857;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v861]) = v858;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v861]) = v859;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v861]) = v860;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v809]) = v842;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v809]) = v843;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v809]) = v844;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v809]) = v845;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v809])) = v846;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v809])) = v847;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v809]) = v848;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v809]) = v849;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v809]) = v850;
                            v862 = false;
                            v863 = v809;
                        }
                        else
                        {
                            v862 = true;
                            v863 = loop_v771;
                        }

                        v918 = v862;
                        v919 = v863;
                    }
                    else
                    {
                        const float v872 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                        const float v882 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v774]);
                        const double v884 = static_cast<double>(v872);
                        const bool v885 = std::isfinite(v884);
                        const bool v886 = (v885 == true);
                        bool v893;
                        if (v886)
                        {
                            const double v887 = static_cast<double>(v882);
                            const bool v888 = std::isfinite(v887);
                            const bool v889 = !v888;
                            bool v892;
                            if (v889)
                            {
                                v892 = true;
                            }
                            else
                            {
                                const bool v890 = (v882 < v872);
                                bool v891;
                                if (v890)
                                {
                                    v891 = true;
                                }
                                else
                                {
                                    v891 = false;
                                }

                                v892 = v891;
                            }

                            v893 = v892;
                        }
                        else
                        {
                            v893 = false;
                        }

                        const bool v894 = (v893 == true);
                        bool v916;
                        size_t v917;
                        if (v894)
                        {
                            const float v896 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const float v897 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const float v898 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const float v899 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const float v900 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]));
                            const size_t v901 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]));
                            const float v902 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const float v903 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const size_t v904 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v771]);
                            const float v906 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v774]);
                            const float v907 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v774]);
                            const float v908 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v774]);
                            const float v909 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v774]);
                            const float v910 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v774]));
                            const size_t v911 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v774]));
                            const float v912 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v774]);
                            const float v913 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v774]);
                            const size_t v914 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v774]);
                            const size_t v915 = loop_v771;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v915]) = v906;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v915]) = v907;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v915]) = v908;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v915]) = v909;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v915])) = v910;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v915])) = v911;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v915]) = v912;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v915]) = v913;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v915]) = v914;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v774]) = v896;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v774]) = v897;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v774]) = v898;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v774]) = v899;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v774])) = v900;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v774])) = v901;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v774]) = v902;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v774]) = v903;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v774]) = v904;
                            v916 = false;
                            v917 = v774;
                        }
                        else
                        {
                            v916 = true;
                            v917 = loop_v771;
                        }

                        v918 = v916;
                        v919 = v917;
                    }

                    v920 = v918;
                    v921 = v919;
                }
                else
                {
                    v920 = true;
                    v921 = loop_v771;
                }

                loop_v771 = v921;
                if (v920)
                {
                    break;
                }
            }

        }

        const size_t v922 = loop_v738;
        struct loop_v923_Type
        {
        };

        [[maybe_unused]] loop_v923_Type loop_v923;
        for (std::size_t v924 = 0; v924 < v922; ++v924)
        {
            const size_t v925 = (static_cast<size_t>(v924) + static_cast<size_t>(1));
            const size_t v926 = (static_cast<size_t>(loop_v738) - static_cast<size_t>(v925));
            const bool v927 = (0 < v926);
            if (v927)
            {
                const float v929 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v930 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v931 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v932 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v933 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v934 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v935 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v936 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v937 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v939 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v926]);
                const float v940 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v926]);
                const float v941 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v926]);
                const float v942 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v926]);
                const float v943 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v926]));
                const size_t v944 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v926]));
                const float v945 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v926]);
                const float v946 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v926]);
                const size_t v947 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v926]);
                const size_t v948 = 0;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v948]) = v939;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v948]) = v940;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v948]) = v941;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v948]) = v942;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v948])) = v943;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v948])) = v944;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v948]) = v945;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v948]) = v946;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v948]) = v947;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v926]) = v929;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v926]) = v930;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v926]) = v931;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v926]) = v932;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v926])) = v933;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v926])) = v934;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v926]) = v935;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v926]) = v936;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v926]) = v937;
                [[maybe_unused]] size_t loop_v949;
                loop_v949 = 0;
                for (std::size_t v950 = 0; v950 < 12; ++v950)
                {
                    const size_t v951 = (static_cast<size_t>(loop_v949) * static_cast<size_t>(2));
                    const size_t v952 = (static_cast<size_t>(v951) + static_cast<size_t>(1));
                    const bool v953 = (v952 < v926);
                    bool v1098;
                    size_t v1099;
                    if (v953)
                    {
                        const size_t v954 = (static_cast<size_t>(v952) + static_cast<size_t>(1));
                        const bool v955 = (v954 < v926);
                        bool v1096;
                        size_t v1097;
                        if (v955)
                        {
                            const float v964 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v952]);
                            const float v974 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v954]);
                            const double v976 = static_cast<double>(v964);
                            const bool v977 = std::isfinite(v976);
                            const bool v978 = (v977 == true);
                            bool v985;
                            if (v978)
                            {
                                const double v979 = static_cast<double>(v974);
                                const bool v980 = std::isfinite(v979);
                                const bool v981 = !v980;
                                bool v984;
                                if (v981)
                                {
                                    v984 = true;
                                }
                                else
                                {
                                    const bool v982 = (v974 < v964);
                                    bool v983;
                                    if (v982)
                                    {
                                        v983 = true;
                                    }
                                    else
                                    {
                                        v983 = false;
                                    }

                                    v984 = v983;
                                }

                                v985 = v984;
                            }
                            else
                            {
                                v985 = false;
                            }

                            const bool v986 = (v985 == true);
                            size_t v987;
                            if (v986)
                            {
                                v987 = v954;
                            }
                            else
                            {
                                v987 = v952;
                            }

                            const float v996 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                            const float v1006 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v987]);
                            const double v1008 = static_cast<double>(v996);
                            const bool v1009 = std::isfinite(v1008);
                            const bool v1010 = (v1009 == true);
                            bool v1017;
                            if (v1010)
                            {
                                const double v1011 = static_cast<double>(v1006);
                                const bool v1012 = std::isfinite(v1011);
                                const bool v1013 = !v1012;
                                bool v1016;
                                if (v1013)
                                {
                                    v1016 = true;
                                }
                                else
                                {
                                    const bool v1014 = (v1006 < v996);
                                    bool v1015;
                                    if (v1014)
                                    {
                                        v1015 = true;
                                    }
                                    else
                                    {
                                        v1015 = false;
                                    }

                                    v1016 = v1015;
                                }

                                v1017 = v1016;
                            }
                            else
                            {
                                v1017 = false;
                            }

                            const bool v1018 = (v1017 == true);
                            bool v1040;
                            size_t v1041;
                            if (v1018)
                            {
                                const float v1020 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const float v1021 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const float v1022 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const float v1023 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const float v1024 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]));
                                const size_t v1025 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]));
                                const float v1026 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const float v1027 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const size_t v1028 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const float v1030 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v987]);
                                const float v1031 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v987]);
                                const float v1032 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v987]);
                                const float v1033 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v987]);
                                const float v1034 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v987]));
                                const size_t v1035 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v987]));
                                const float v1036 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v987]);
                                const float v1037 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v987]);
                                const size_t v1038 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v987]);
                                const size_t v1039 = loop_v949;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1039]) = v1030;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1039]) = v1031;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1039]) = v1032;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1039]) = v1033;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1039])) = v1034;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1039])) = v1035;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1039]) = v1036;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1039]) = v1037;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1039]) = v1038;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v987]) = v1020;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v987]) = v1021;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v987]) = v1022;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v987]) = v1023;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v987])) = v1024;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v987])) = v1025;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v987]) = v1026;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v987]) = v1027;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v987]) = v1028;
                                v1040 = false;
                                v1041 = v987;
                            }
                            else
                            {
                                v1040 = true;
                                v1041 = loop_v949;
                            }

                            v1096 = v1040;
                            v1097 = v1041;
                        }
                        else
                        {
                            const float v1050 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                            const float v1060 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v952]);
                            const double v1062 = static_cast<double>(v1050);
                            const bool v1063 = std::isfinite(v1062);
                            const bool v1064 = (v1063 == true);
                            bool v1071;
                            if (v1064)
                            {
                                const double v1065 = static_cast<double>(v1060);
                                const bool v1066 = std::isfinite(v1065);
                                const bool v1067 = !v1066;
                                bool v1070;
                                if (v1067)
                                {
                                    v1070 = true;
                                }
                                else
                                {
                                    const bool v1068 = (v1060 < v1050);
                                    bool v1069;
                                    if (v1068)
                                    {
                                        v1069 = true;
                                    }
                                    else
                                    {
                                        v1069 = false;
                                    }

                                    v1070 = v1069;
                                }

                                v1071 = v1070;
                            }
                            else
                            {
                                v1071 = false;
                            }

                            const bool v1072 = (v1071 == true);
                            bool v1094;
                            size_t v1095;
                            if (v1072)
                            {
                                const float v1074 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const float v1075 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const float v1076 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const float v1077 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const float v1078 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]));
                                const size_t v1079 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]));
                                const float v1080 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const float v1081 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const size_t v1082 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v949]);
                                const float v1084 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v952]);
                                const float v1085 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v952]);
                                const float v1086 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v952]);
                                const float v1087 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v952]);
                                const float v1088 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v952]));
                                const size_t v1089 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v952]));
                                const float v1090 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v952]);
                                const float v1091 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v952]);
                                const size_t v1092 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v952]);
                                const size_t v1093 = loop_v949;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1093]) = v1084;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1093]) = v1085;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1093]) = v1086;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1093]) = v1087;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1093])) = v1088;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1093])) = v1089;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1093]) = v1090;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1093]) = v1091;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1093]) = v1092;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v952]) = v1074;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v952]) = v1075;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v952]) = v1076;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v952]) = v1077;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v952])) = v1078;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v952])) = v1079;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v952]) = v1080;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v952]) = v1081;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v952]) = v1082;
                                v1094 = false;
                                v1095 = v952;
                            }
                            else
                            {
                                v1094 = true;
                                v1095 = loop_v949;
                            }

                            v1096 = v1094;
                            v1097 = v1095;
                        }

                        v1098 = v1096;
                        v1099 = v1097;
                    }
                    else
                    {
                        v1098 = true;
                        v1099 = loop_v949;
                    }

                    loop_v949 = v1099;
                    if (v1098)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1100 = (loop_v738 < input.m_tracking.m_budget);
        size_t v1101;
        if (v1100)
        {
            v1101 = loop_v738;
        }
        else
        {
            v1101 = input.m_tracking.m_budget;
        }

        [[maybe_unused]] size_t loop_v1102;
        loop_v1102 = 0;
        for (std::size_t v1103 = 0; v1103 < v1101; ++v1103)
        {
            const bool v1104 = (loop_v1102 < 256);
            bool v1123;
            size_t v1124;
            if (v1104)
            {
                const float v1112 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1102]);
                const double v1114 = static_cast<double>(v1112);
                const bool v1115 = std::isfinite(v1114);
                bool v1118;
                if (v1115)
                {
                    const bool v1116 = (0xa7c5acp-40f <= v1112);
                    bool v1117;
                    if (v1116)
                    {
                        v1117 = true;
                    }
                    else
                    {
                        v1117 = false;
                    }

                    v1118 = v1117;
                }
                else
                {
                    v1118 = false;
                }

                const bool v1119 = (v1118 == true);
                bool v1121;
                size_t v1122;
                if (v1119)
                {
                    const size_t v1120 = (static_cast<size_t>(loop_v1102) + static_cast<size_t>(1));
                    v1121 = false;
                    v1122 = v1120;
                }
                else
                {
                    v1121 = true;
                    v1122 = loop_v1102;
                }

                v1123 = v1121;
                v1124 = v1122;
            }
            else
            {
                v1123 = true;
                v1124 = loop_v1102;
            }

            loop_v1102 = v1124;
            if (v1123)
            {
                break;
            }
        }

        const size_t v1125 = loop_v1102;
        state.m_tracker.m_model.m_count = v1125;
        struct loop_v1126_Type
        {
        };

        [[maybe_unused]] loop_v1126_Type loop_v1126;
        for (std::size_t v1127 = 0; v1127 < 256; ++v1127)
        {
            const size_t v1128 = 256;
            state.m_tracker.m_previousToCurrent[v1127] = v1128;
        }

        const size_t v1129 = state.m_tracker.m_model.m_count;
        struct loop_v1130_Type
        {
        };

        [[maybe_unused]] loop_v1130_Type loop_v1130;
        for (std::size_t v1131 = 0; v1131 < v1129; ++v1131)
        {
            const size_t v1132 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1131]);
            const bool v1133 = (v1132 < 256);
            if (v1133)
            {
                state.m_tracker.m_previousToCurrent[v1132] = v1131;
            }
            else
            {
            }

        }

        struct loop_v1134_Type
        {
        };

        [[maybe_unused]] loop_v1134_Type loop_v1134;
        for (std::size_t v1135 = 0; v1135 < 9; ++v1135)
        {
            const size_t v1136 = std::get<1>(state.m_voices[v1135]);
            const bool v1137 = (v1136 < 256);
            if (v1137)
            {
                const size_t v1138 = state.m_tracker.m_previousToCurrent[v1136];
                const float v1139 = std::get<0>(input.m_controls[v1135]);
                const float v1140 = std::get<1>(input.m_controls[v1135]);
                const float v1141 = std::get<2>(input.m_controls[v1135]);
                const float v1142 = std::get<3>(input.m_controls[v1135]);
                const float v1143 = std::get<4>(input.m_controls[v1135]);
                const float v1144 = std::get<5>(input.m_controls[v1135]);
                std::get<0>(std::get<0>(state.m_voices[v1135])) = v1139;
                std::get<1>(std::get<0>(state.m_voices[v1135])) = v1140;
                std::get<2>(std::get<0>(state.m_voices[v1135])) = v1141;
                std::get<3>(std::get<0>(state.m_voices[v1135])) = v1142;
                std::get<4>(std::get<0>(state.m_voices[v1135])) = v1143;
                std::get<5>(std::get<0>(state.m_voices[v1135])) = v1144;
                std::get<1>(state.m_voices[v1135]) = v1138;
            }
            else
            {
                const float v1145 = std::get<0>(input.m_controls[v1135]);
                const float v1146 = std::get<1>(input.m_controls[v1135]);
                const float v1147 = std::get<2>(input.m_controls[v1135]);
                const float v1148 = std::get<3>(input.m_controls[v1135]);
                const float v1149 = std::get<4>(input.m_controls[v1135]);
                const float v1150 = std::get<5>(input.m_controls[v1135]);
                const size_t v1151 = 256;
                std::get<0>(std::get<0>(state.m_voices[v1135])) = v1145;
                std::get<1>(std::get<0>(state.m_voices[v1135])) = v1146;
                std::get<2>(std::get<0>(state.m_voices[v1135])) = v1147;
                std::get<3>(std::get<0>(state.m_voices[v1135])) = v1148;
                std::get<4>(std::get<0>(state.m_voices[v1135])) = v1149;
                std::get<5>(std::get<0>(state.m_voices[v1135])) = v1150;
                std::get<1>(state.m_voices[v1135]) = v1151;
            }

        }

    }

};
