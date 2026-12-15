#pragma once

// Generated from DSP.SpectralModel.DeepVocoder.trackOwned. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "FourierStorage.hpp"
#include "SpectralMatcher32.hpp"
struct DeepVocoderOwnedTracking
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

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
        const size_t v0 = state.m_tracker.m_model.m_count;
        struct loop_v1_Type
        {
        };

        [[maybe_unused]] loop_v1_Type loop_v1;
        for (std::size_t v2 = 0; v2 < v0; ++v2)
        {
            const float v3 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v2]);
            const float v4 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v2]);
            const float v5 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v2]);
            const float v6 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v2]);
            const float v7 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v2]));
            const size_t v8 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v2]));
            const float v9 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v2]);
            const float v10 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v2]);
            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v2]) = v3;
            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v2]) = v4;
            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v2]) = v5;
            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v2]) = v6;
            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v2])) = v7;
            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v2])) = v8;
            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v2]) = v9;
            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v2]) = v10;
            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v2]) = v2;
        }

        const size_t v12 = state.m_tracker.m_model.m_extraction.m_count;
        const bool v13 = (v12 < input.m_tracking.m_budget);
        size_t v14;
        if (v13)
        {
            v14 = v12;
        }
        else
        {
            v14 = input.m_tracking.m_budget;
        }

        const size_t v15 = state.m_tracker.m_model.m_count;
        const bool v16 = (input.m_tracking.m_budget < v12);
        size_t v17;
        if (v16)
        {
            v17 = v12;
        }
        else
        {
            v17 = 0;
        }

        const size_t v18 = (static_cast<size_t>(v17) / static_cast<size_t>(2));
        struct loop_v19_Type
        {
        };

        [[maybe_unused]] loop_v19_Type loop_v19;
        for (std::size_t v20 = 0; v20 < v18; ++v20)
        {
            const size_t v21 = (static_cast<size_t>(v20) + static_cast<size_t>(1));
            const size_t v22 = (static_cast<size_t>(v18) - static_cast<size_t>(v21));
            [[maybe_unused]] size_t loop_v23;
            loop_v23 = v22;
            for (std::size_t v24 = 0; v24 < 12; ++v24)
            {
                const size_t v25 = (static_cast<size_t>(loop_v23) * static_cast<size_t>(2));
                const size_t v26 = (static_cast<size_t>(v25) + static_cast<size_t>(1));
                const bool v27 = (v26 < v17);
                bool v88;
                size_t v89;
                if (v27)
                {
                    const size_t v28 = (static_cast<size_t>(v26) + static_cast<size_t>(1));
                    const bool v29 = (v28 < v17);
                    bool v86;
                    size_t v87;
                    if (v29)
                    {
                        const float v32 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v26]);
                        const float v36 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v28]);
                        const bool v38 = (v36 < v32);
                        bool v39;
                        if (v38)
                        {
                            v39 = true;
                        }
                        else
                        {
                            v39 = false;
                        }

                        const bool v40 = (v39 == true);
                        size_t v41;
                        if (v40)
                        {
                            v41 = v28;
                        }
                        else
                        {
                            v41 = v26;
                        }

                        const float v44 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v23]);
                        const float v48 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v41]);
                        const bool v50 = (v48 < v44);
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
                        bool v62;
                        size_t v63;
                        if (v52)
                        {
                            const float v54 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v23]);
                            const float v55 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v23]);
                            const float v56 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v23]);
                            const float v58 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v41]);
                            const float v59 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v41]);
                            const float v60 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v41]);
                            const size_t v61 = loop_v23;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v61]) = v58;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v61]) = v59;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v61]) = v60;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v41]) = v54;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v41]) = v55;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v41]) = v56;
                            v62 = false;
                            v63 = v41;
                        }
                        else
                        {
                            v62 = true;
                            v63 = loop_v23;
                        }

                        v86 = v62;
                        v87 = v63;
                    }
                    else
                    {
                        const float v66 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v23]);
                        const float v70 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v26]);
                        const bool v72 = (v70 < v66);
                        bool v73;
                        if (v72)
                        {
                            v73 = true;
                        }
                        else
                        {
                            v73 = false;
                        }

                        const bool v74 = (v73 == true);
                        bool v84;
                        size_t v85;
                        if (v74)
                        {
                            const float v76 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v23]);
                            const float v77 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v23]);
                            const float v78 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v23]);
                            const float v80 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v26]);
                            const float v81 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v26]);
                            const float v82 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v26]);
                            const size_t v83 = loop_v23;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v83]) = v80;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v83]) = v81;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v83]) = v82;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v26]) = v76;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v26]) = v77;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v26]) = v78;
                            v84 = false;
                            v85 = v26;
                        }
                        else
                        {
                            v84 = true;
                            v85 = loop_v23;
                        }

                        v86 = v84;
                        v87 = v85;
                    }

                    v88 = v86;
                    v89 = v87;
                }
                else
                {
                    v88 = true;
                    v89 = loop_v23;
                }

                loop_v23 = v89;
                if (v88)
                {
                    break;
                }
            }

        }

        struct loop_v90_Type
        {
        };

        [[maybe_unused]] loop_v90_Type loop_v90;
        for (std::size_t v91 = 0; v91 < v17; ++v91)
        {
            const size_t v92 = (static_cast<size_t>(v91) + static_cast<size_t>(1));
            const size_t v93 = (static_cast<size_t>(v17) - static_cast<size_t>(v92));
            const bool v94 = (0 < v93);
            if (v94)
            {
                const float v96 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v97 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v98 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v100 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v93]);
                const float v101 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v93]);
                const float v102 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v93]);
                const size_t v103 = 0;
                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v103]) = v100;
                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v103]) = v101;
                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v103]) = v102;
                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v93]) = v96;
                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v93]) = v97;
                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v93]) = v98;
                [[maybe_unused]] size_t loop_v104;
                loop_v104 = 0;
                for (std::size_t v105 = 0; v105 < 12; ++v105)
                {
                    const size_t v106 = (static_cast<size_t>(loop_v104) * static_cast<size_t>(2));
                    const size_t v107 = (static_cast<size_t>(v106) + static_cast<size_t>(1));
                    const bool v108 = (v107 < v93);
                    bool v169;
                    size_t v170;
                    if (v108)
                    {
                        const size_t v109 = (static_cast<size_t>(v107) + static_cast<size_t>(1));
                        const bool v110 = (v109 < v93);
                        bool v167;
                        size_t v168;
                        if (v110)
                        {
                            const float v113 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v107]);
                            const float v117 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v109]);
                            const bool v119 = (v117 < v113);
                            bool v120;
                            if (v119)
                            {
                                v120 = true;
                            }
                            else
                            {
                                v120 = false;
                            }

                            const bool v121 = (v120 == true);
                            size_t v122;
                            if (v121)
                            {
                                v122 = v109;
                            }
                            else
                            {
                                v122 = v107;
                            }

                            const float v125 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v104]);
                            const float v129 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v122]);
                            const bool v131 = (v129 < v125);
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
                            bool v143;
                            size_t v144;
                            if (v133)
                            {
                                const float v135 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v104]);
                                const float v136 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v104]);
                                const float v137 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v104]);
                                const float v139 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v122]);
                                const float v140 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v122]);
                                const float v141 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v122]);
                                const size_t v142 = loop_v104;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v142]) = v139;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v142]) = v140;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v142]) = v141;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v122]) = v135;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v122]) = v136;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v122]) = v137;
                                v143 = false;
                                v144 = v122;
                            }
                            else
                            {
                                v143 = true;
                                v144 = loop_v104;
                            }

                            v167 = v143;
                            v168 = v144;
                        }
                        else
                        {
                            const float v147 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v104]);
                            const float v151 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v107]);
                            const bool v153 = (v151 < v147);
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
                            bool v165;
                            size_t v166;
                            if (v155)
                            {
                                const float v157 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v104]);
                                const float v158 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v104]);
                                const float v159 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v104]);
                                const float v161 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v107]);
                                const float v162 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v107]);
                                const float v163 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v107]);
                                const size_t v164 = loop_v104;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v164]) = v161;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v164]) = v162;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v164]) = v163;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v107]) = v157;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v107]) = v158;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v107]) = v159;
                                v165 = false;
                                v166 = v107;
                            }
                            else
                            {
                                v165 = true;
                                v166 = loop_v104;
                            }

                            v167 = v165;
                            v168 = v166;
                        }

                        v169 = v167;
                        v170 = v168;
                    }
                    else
                    {
                        v169 = true;
                        v170 = loop_v104;
                    }

                    loop_v104 = v170;
                    if (v169)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v171 = (static_cast<size_t>(v14) / static_cast<size_t>(2));
        struct loop_v172_Type
        {
        };

        [[maybe_unused]] loop_v172_Type loop_v172;
        for (std::size_t v173 = 0; v173 < v171; ++v173)
        {
            const size_t v174 = (static_cast<size_t>(v173) + static_cast<size_t>(1));
            const size_t v175 = (static_cast<size_t>(v171) - static_cast<size_t>(v174));
            [[maybe_unused]] size_t loop_v176;
            loop_v176 = v175;
            for (std::size_t v177 = 0; v177 < 12; ++v177)
            {
                const size_t v178 = (static_cast<size_t>(loop_v176) * static_cast<size_t>(2));
                const size_t v179 = (static_cast<size_t>(v178) + static_cast<size_t>(1));
                const bool v180 = (v179 < v14);
                bool v241;
                size_t v242;
                if (v180)
                {
                    const size_t v181 = (static_cast<size_t>(v179) + static_cast<size_t>(1));
                    const bool v182 = (v181 < v14);
                    bool v239;
                    size_t v240;
                    if (v182)
                    {
                        const float v184 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v179]);
                        const float v188 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v181]);
                        const bool v191 = (v184 < v188);
                        bool v192;
                        if (v191)
                        {
                            v192 = true;
                        }
                        else
                        {
                            v192 = false;
                        }

                        const bool v193 = (v192 == true);
                        size_t v194;
                        if (v193)
                        {
                            v194 = v181;
                        }
                        else
                        {
                            v194 = v179;
                        }

                        const float v196 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v176]);
                        const float v200 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v194]);
                        const bool v203 = (v196 < v200);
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
                        bool v215;
                        size_t v216;
                        if (v205)
                        {
                            const float v207 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v176]);
                            const float v208 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v176]);
                            const float v209 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v176]);
                            const float v211 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v194]);
                            const float v212 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v194]);
                            const float v213 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v194]);
                            const size_t v214 = loop_v176;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v214]) = v211;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v214]) = v212;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v214]) = v213;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v194]) = v207;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v194]) = v208;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v194]) = v209;
                            v215 = false;
                            v216 = v194;
                        }
                        else
                        {
                            v215 = true;
                            v216 = loop_v176;
                        }

                        v239 = v215;
                        v240 = v216;
                    }
                    else
                    {
                        const float v218 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v176]);
                        const float v222 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v179]);
                        const bool v225 = (v218 < v222);
                        bool v226;
                        if (v225)
                        {
                            v226 = true;
                        }
                        else
                        {
                            v226 = false;
                        }

                        const bool v227 = (v226 == true);
                        bool v237;
                        size_t v238;
                        if (v227)
                        {
                            const float v229 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v176]);
                            const float v230 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v176]);
                            const float v231 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v176]);
                            const float v233 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v179]);
                            const float v234 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v179]);
                            const float v235 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v179]);
                            const size_t v236 = loop_v176;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v236]) = v233;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v236]) = v234;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v236]) = v235;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v179]) = v229;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v179]) = v230;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v179]) = v231;
                            v237 = false;
                            v238 = v179;
                        }
                        else
                        {
                            v237 = true;
                            v238 = loop_v176;
                        }

                        v239 = v237;
                        v240 = v238;
                    }

                    v241 = v239;
                    v242 = v240;
                }
                else
                {
                    v241 = true;
                    v242 = loop_v176;
                }

                loop_v176 = v242;
                if (v241)
                {
                    break;
                }
            }

        }

        struct loop_v243_Type
        {
        };

        [[maybe_unused]] loop_v243_Type loop_v243;
        for (std::size_t v244 = 0; v244 < v14; ++v244)
        {
            const size_t v245 = (static_cast<size_t>(v244) + static_cast<size_t>(1));
            const size_t v246 = (static_cast<size_t>(v14) - static_cast<size_t>(v245));
            const bool v247 = (0 < v246);
            if (v247)
            {
                const float v249 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v250 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v251 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v253 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v246]);
                const float v254 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v246]);
                const float v255 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v246]);
                const size_t v256 = 0;
                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v256]) = v253;
                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v256]) = v254;
                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v256]) = v255;
                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v246]) = v249;
                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v246]) = v250;
                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v246]) = v251;
                [[maybe_unused]] size_t loop_v257;
                loop_v257 = 0;
                for (std::size_t v258 = 0; v258 < 12; ++v258)
                {
                    const size_t v259 = (static_cast<size_t>(loop_v257) * static_cast<size_t>(2));
                    const size_t v260 = (static_cast<size_t>(v259) + static_cast<size_t>(1));
                    const bool v261 = (v260 < v246);
                    bool v322;
                    size_t v323;
                    if (v261)
                    {
                        const size_t v262 = (static_cast<size_t>(v260) + static_cast<size_t>(1));
                        const bool v263 = (v262 < v246);
                        bool v320;
                        size_t v321;
                        if (v263)
                        {
                            const float v265 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v260]);
                            const float v269 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v262]);
                            const bool v272 = (v265 < v269);
                            bool v273;
                            if (v272)
                            {
                                v273 = true;
                            }
                            else
                            {
                                v273 = false;
                            }

                            const bool v274 = (v273 == true);
                            size_t v275;
                            if (v274)
                            {
                                v275 = v262;
                            }
                            else
                            {
                                v275 = v260;
                            }

                            const float v277 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v257]);
                            const float v281 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v275]);
                            const bool v284 = (v277 < v281);
                            bool v285;
                            if (v284)
                            {
                                v285 = true;
                            }
                            else
                            {
                                v285 = false;
                            }

                            const bool v286 = (v285 == true);
                            bool v296;
                            size_t v297;
                            if (v286)
                            {
                                const float v288 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v257]);
                                const float v289 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v257]);
                                const float v290 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v257]);
                                const float v292 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v275]);
                                const float v293 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v275]);
                                const float v294 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v275]);
                                const size_t v295 = loop_v257;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v295]) = v292;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v295]) = v293;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v295]) = v294;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v275]) = v288;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v275]) = v289;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v275]) = v290;
                                v296 = false;
                                v297 = v275;
                            }
                            else
                            {
                                v296 = true;
                                v297 = loop_v257;
                            }

                            v320 = v296;
                            v321 = v297;
                        }
                        else
                        {
                            const float v299 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v257]);
                            const float v303 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v260]);
                            const bool v306 = (v299 < v303);
                            bool v307;
                            if (v306)
                            {
                                v307 = true;
                            }
                            else
                            {
                                v307 = false;
                            }

                            const bool v308 = (v307 == true);
                            bool v318;
                            size_t v319;
                            if (v308)
                            {
                                const float v310 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v257]);
                                const float v311 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v257]);
                                const float v312 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v257]);
                                const float v314 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v260]);
                                const float v315 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v260]);
                                const float v316 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v260]);
                                const size_t v317 = loop_v257;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v317]) = v314;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v317]) = v315;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v317]) = v316;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v260]) = v310;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v260]) = v311;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v260]) = v312;
                                v318 = false;
                                v319 = v260;
                            }
                            else
                            {
                                v318 = true;
                                v319 = loop_v257;
                            }

                            v320 = v318;
                            v321 = v319;
                        }

                        v322 = v320;
                        v323 = v321;
                    }
                    else
                    {
                        v322 = true;
                        v323 = loop_v257;
                    }

                    loop_v257 = v323;
                    if (v322)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v324 = (static_cast<size_t>(v15) / static_cast<size_t>(2));
        struct loop_v325_Type
        {
        };

        [[maybe_unused]] loop_v325_Type loop_v325;
        for (std::size_t v326 = 0; v326 < v324; ++v326)
        {
            const size_t v327 = (static_cast<size_t>(v326) + static_cast<size_t>(1));
            const size_t v328 = (static_cast<size_t>(v324) - static_cast<size_t>(v327));
            [[maybe_unused]] size_t loop_v329;
            loop_v329 = v328;
            for (std::size_t v330 = 0; v330 < 12; ++v330)
            {
                const size_t v331 = (static_cast<size_t>(loop_v329) * static_cast<size_t>(2));
                const size_t v332 = (static_cast<size_t>(v331) + static_cast<size_t>(1));
                const bool v333 = (v332 < v15);
                bool v454;
                size_t v455;
                if (v333)
                {
                    const size_t v334 = (static_cast<size_t>(v332) + static_cast<size_t>(1));
                    const bool v335 = (v334 < v15);
                    bool v452;
                    size_t v453;
                    if (v335)
                    {
                        const float v338 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v332]);
                        const float v348 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v334]);
                        const bool v356 = (v338 < v348);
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
                        size_t v359;
                        if (v358)
                        {
                            v359 = v334;
                        }
                        else
                        {
                            v359 = v332;
                        }

                        const float v362 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                        const float v372 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v359]);
                        const bool v380 = (v362 < v372);
                        bool v381;
                        if (v380)
                        {
                            v381 = true;
                        }
                        else
                        {
                            v381 = false;
                        }

                        const bool v382 = (v381 == true);
                        bool v404;
                        size_t v405;
                        if (v382)
                        {
                            const float v384 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const float v385 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const float v386 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const float v387 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const float v388 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]));
                            const size_t v389 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]));
                            const float v390 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const float v391 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const size_t v392 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const float v394 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v359]);
                            const float v395 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v359]);
                            const float v396 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v359]);
                            const float v397 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v359]);
                            const float v398 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v359]));
                            const size_t v399 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v359]));
                            const float v400 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v359]);
                            const float v401 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v359]);
                            const size_t v402 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v359]);
                            const size_t v403 = loop_v329;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v403]) = v394;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v403]) = v395;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v403]) = v396;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v403]) = v397;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v403])) = v398;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v403])) = v399;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v403]) = v400;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v403]) = v401;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v403]) = v402;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v359]) = v384;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v359]) = v385;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v359]) = v386;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v359]) = v387;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v359])) = v388;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v359])) = v389;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v359]) = v390;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v359]) = v391;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v359]) = v392;
                            v404 = false;
                            v405 = v359;
                        }
                        else
                        {
                            v404 = true;
                            v405 = loop_v329;
                        }

                        v452 = v404;
                        v453 = v405;
                    }
                    else
                    {
                        const float v408 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                        const float v418 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v332]);
                        const bool v426 = (v408 < v418);
                        bool v427;
                        if (v426)
                        {
                            v427 = true;
                        }
                        else
                        {
                            v427 = false;
                        }

                        const bool v428 = (v427 == true);
                        bool v450;
                        size_t v451;
                        if (v428)
                        {
                            const float v430 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const float v431 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const float v432 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const float v433 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const float v434 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]));
                            const size_t v435 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]));
                            const float v436 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const float v437 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const size_t v438 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v329]);
                            const float v440 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v332]);
                            const float v441 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v332]);
                            const float v442 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v332]);
                            const float v443 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v332]);
                            const float v444 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v332]));
                            const size_t v445 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v332]));
                            const float v446 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v332]);
                            const float v447 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v332]);
                            const size_t v448 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v332]);
                            const size_t v449 = loop_v329;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v449]) = v440;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v449]) = v441;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v449]) = v442;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v449]) = v443;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v449])) = v444;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v449])) = v445;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v449]) = v446;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v449]) = v447;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v449]) = v448;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v332]) = v430;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v332]) = v431;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v332]) = v432;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v332]) = v433;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v332])) = v434;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v332])) = v435;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v332]) = v436;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v332]) = v437;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v332]) = v438;
                            v450 = false;
                            v451 = v332;
                        }
                        else
                        {
                            v450 = true;
                            v451 = loop_v329;
                        }

                        v452 = v450;
                        v453 = v451;
                    }

                    v454 = v452;
                    v455 = v453;
                }
                else
                {
                    v454 = true;
                    v455 = loop_v329;
                }

                loop_v329 = v455;
                if (v454)
                {
                    break;
                }
            }

        }

        struct loop_v456_Type
        {
        };

        [[maybe_unused]] loop_v456_Type loop_v456;
        for (std::size_t v457 = 0; v457 < v15; ++v457)
        {
            const size_t v458 = (static_cast<size_t>(v457) + static_cast<size_t>(1));
            const size_t v459 = (static_cast<size_t>(v15) - static_cast<size_t>(v458));
            const bool v460 = (0 < v459);
            if (v460)
            {
                const float v462 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v463 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v464 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v465 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v466 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v467 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v468 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v469 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v470 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v472 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v459]);
                const float v473 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v459]);
                const float v474 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v459]);
                const float v475 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v459]);
                const float v476 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v459]));
                const size_t v477 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v459]));
                const float v478 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v459]);
                const float v479 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v459]);
                const size_t v480 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v459]);
                const size_t v481 = 0;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v481]) = v472;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v481]) = v473;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v481]) = v474;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v481]) = v475;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v481])) = v476;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v481])) = v477;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v481]) = v478;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v481]) = v479;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v481]) = v480;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v459]) = v462;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v459]) = v463;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v459]) = v464;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v459]) = v465;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v459])) = v466;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v459])) = v467;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v459]) = v468;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v459]) = v469;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v459]) = v470;
                [[maybe_unused]] size_t loop_v482;
                loop_v482 = 0;
                for (std::size_t v483 = 0; v483 < 12; ++v483)
                {
                    const size_t v484 = (static_cast<size_t>(loop_v482) * static_cast<size_t>(2));
                    const size_t v485 = (static_cast<size_t>(v484) + static_cast<size_t>(1));
                    const bool v486 = (v485 < v459);
                    bool v607;
                    size_t v608;
                    if (v486)
                    {
                        const size_t v487 = (static_cast<size_t>(v485) + static_cast<size_t>(1));
                        const bool v488 = (v487 < v459);
                        bool v605;
                        size_t v606;
                        if (v488)
                        {
                            const float v491 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v485]);
                            const float v501 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v487]);
                            const bool v509 = (v491 < v501);
                            bool v510;
                            if (v509)
                            {
                                v510 = true;
                            }
                            else
                            {
                                v510 = false;
                            }

                            const bool v511 = (v510 == true);
                            size_t v512;
                            if (v511)
                            {
                                v512 = v487;
                            }
                            else
                            {
                                v512 = v485;
                            }

                            const float v515 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                            const float v525 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v512]);
                            const bool v533 = (v515 < v525);
                            bool v534;
                            if (v533)
                            {
                                v534 = true;
                            }
                            else
                            {
                                v534 = false;
                            }

                            const bool v535 = (v534 == true);
                            bool v557;
                            size_t v558;
                            if (v535)
                            {
                                const float v537 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const float v538 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const float v539 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const float v540 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const float v541 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]));
                                const size_t v542 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]));
                                const float v543 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const float v544 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const size_t v545 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const float v547 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v512]);
                                const float v548 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v512]);
                                const float v549 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v512]);
                                const float v550 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v512]);
                                const float v551 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v512]));
                                const size_t v552 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v512]));
                                const float v553 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v512]);
                                const float v554 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v512]);
                                const size_t v555 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v512]);
                                const size_t v556 = loop_v482;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v556]) = v547;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v556]) = v548;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v556]) = v549;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v556]) = v550;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v556])) = v551;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v556])) = v552;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v556]) = v553;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v556]) = v554;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v556]) = v555;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v537;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v538;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v539;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v540;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v512])) = v541;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v512])) = v542;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v543;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v544;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v545;
                                v557 = false;
                                v558 = v512;
                            }
                            else
                            {
                                v557 = true;
                                v558 = loop_v482;
                            }

                            v605 = v557;
                            v606 = v558;
                        }
                        else
                        {
                            const float v561 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                            const float v571 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v485]);
                            const bool v579 = (v561 < v571);
                            bool v580;
                            if (v579)
                            {
                                v580 = true;
                            }
                            else
                            {
                                v580 = false;
                            }

                            const bool v581 = (v580 == true);
                            bool v603;
                            size_t v604;
                            if (v581)
                            {
                                const float v583 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const float v584 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const float v585 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const float v586 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const float v587 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]));
                                const size_t v588 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]));
                                const float v589 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const float v590 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const size_t v591 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v482]);
                                const float v593 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v485]);
                                const float v594 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v485]);
                                const float v595 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v485]);
                                const float v596 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v485]);
                                const float v597 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v485]));
                                const size_t v598 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v485]));
                                const float v599 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v485]);
                                const float v600 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v485]);
                                const size_t v601 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v485]);
                                const size_t v602 = loop_v482;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v602]) = v593;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v602]) = v594;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v602]) = v595;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v602]) = v596;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v602])) = v597;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v602])) = v598;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v602]) = v599;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v602]) = v600;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v602]) = v601;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v485]) = v583;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v485]) = v584;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v485]) = v585;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v485]) = v586;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v485])) = v587;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v485])) = v588;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v485]) = v589;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v485]) = v590;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v485]) = v591;
                                v603 = false;
                                v604 = v485;
                            }
                            else
                            {
                                v603 = true;
                                v604 = loop_v482;
                            }

                            v605 = v603;
                            v606 = v604;
                        }

                        v607 = v605;
                        v608 = v606;
                    }
                    else
                    {
                        v607 = true;
                        v608 = loop_v482;
                    }

                    loop_v482 = v608;
                    if (v607)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v609_Type
        {
        };

        [[maybe_unused]] loop_v609_Type loop_v609;
        for (std::size_t v610 = 0; v610 < v15; ++v610)
        {
            const float v612 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v610]);
            const float v618 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v610]);
            const float v620 = (1.0f / 0xc00000p-20f);
            std::get<0>(state.m_tracker.m_model.m_matcher.m_atoms[v610]) = v612;
            std::get<1>(state.m_tracker.m_model.m_matcher.m_atoms[v610]) = v618;
            std::get<2>(state.m_tracker.m_model.m_matcher.m_atoms[v610]) = v620;
        }

        struct loop_v621_Type
        {
        };

        [[maybe_unused]] loop_v621_Type loop_v621;
        for (std::size_t v622 = 0; v622 < v14; ++v622)
        {
            const float v623 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v622]);
            const float v624 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v622]);
            const double v626 = static_cast<double>(v623);
            const double v627 = std::log2(v626);
            const float v628 = static_cast<float>(v627);
            std::get<0>(state.m_tracker.m_model.m_matcher.m_peaks[v622]) = v628;
            std::get<1>(state.m_tracker.m_model.m_matcher.m_peaks[v622]) = v624;
            const bool v629 = false;
            state.m_tracker.m_model.m_claimed[v622] = v629;
        }

        SpectralMatcher32::Input v630;
        v630.m_atoms = v15;
        v630.m_peaks = v14;
        SpectralMatcher32::Process(state.m_tracker.m_model.m_matcher, v630);
        struct loop_v631_Type
        {
        };

        [[maybe_unused]] loop_v631_Type loop_v631;
        for (std::size_t v632 = 0; v632 < v15; ++v632)
        {
            const float v633 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v632]);
            const float v634 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v632]);
            const float v636 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v632]);
            const float v637 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v632]));
            const size_t v638 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v632]));
            const float v639 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v632]);
            const float v640 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v632]);
            const size_t v641 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v632]);
            const size_t v642 = state.m_tracker.m_model.m_matcher.m_assignment[v632];
            const bool v643 = (v642 < v14);
            if (v643)
            {
                const float v644 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v642]);
                const float v645 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v642]);
                const float v646 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v642]);
                const float v647 = std::get<0>(state.m_tracker.m_model.m_matcher.m_peaks[v642]);
                const bool v648 = true;
                state.m_tracker.m_model.m_claimed[v642] = v648;
                const bool v649 = (v640 <= v645);
                float v650;
                float v651;
                float v652;
                float v653;
                size_t v654;
                if (v649)
                {
                    v650 = v644;
                    v651 = v647;
                    v652 = v646;
                    v653 = 0.0f;
                    v654 = 0;
                }
                else
                {
                    v650 = v633;
                    v651 = v634;
                    v652 = v636;
                    v653 = v637;
                    v654 = v638;
                }

                const float v655 = (v650 - v639);
                const float v656 = (1.0f * v655);
                const float v657 = (v639 + v656);
                const bool v658 = (v640 < v645);
                float v687;
                if (v658)
                {
                    const double v659 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
                    const double v660 = (v659 * 0x1fef9db22d0e56p-54);
                    const double v661 = static_cast<double>(input.m_tracking.m_attackHops);
                    const double v662 = (1.0 / v661);
                    const bool v663 = (v660 <= v662);
                    double v668;
                    if (v663)
                    {
                        const double v664 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
                        const double v665 = (v664 * 0x1fef9db22d0e56p-54);
                        v668 = v665;
                    }
                    else
                    {
                        const double v666 = static_cast<double>(input.m_tracking.m_attackHops);
                        const double v667 = (1.0 / v666);
                        v668 = v667;
                    }

                    const double v669 = (-v668);
                    const double v670 = std::exp(v669);
                    const double v671 = (1.0 - v670);
                    const float v672 = static_cast<float>(v671);
                    v687 = v672;
                }
                else
                {
                    const double v673 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
                    const double v674 = (v673 * 0x1fef9db22d0e56p-54);
                    const double v675 = static_cast<double>(input.m_tracking.m_decayHops);
                    const double v676 = (1.0 / v675);
                    const bool v677 = (v674 <= v676);
                    double v682;
                    if (v677)
                    {
                        const double v678 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
                        const double v679 = (v678 * 0x1fef9db22d0e56p-54);
                        v682 = v679;
                    }
                    else
                    {
                        const double v680 = static_cast<double>(input.m_tracking.m_decayHops);
                        const double v681 = (1.0 / v680);
                        v682 = v681;
                    }

                    const double v683 = (-v682);
                    const double v684 = std::exp(v683);
                    const double v685 = (1.0 - v684);
                    const float v686 = static_cast<float>(v685);
                    v687 = v686;
                }

                const float v688 = (v645 - v640);
                const float v689 = (v687 * v688);
                const float v690 = (v640 + v689);
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v650;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v651;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v645;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v652;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v632])) = v653;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v632])) = v654;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v657;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v690;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v641;
            }
            else
            {
                const float v691 = std::get<2>(state.m_tracker.m_model.m_matcher.m_atoms[v632]);
                const float v692 = (v634 + v691);
                struct loop_v693_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v693_Type loop_v693;
                loop_v693.m_fst = false;
                loop_v693.m_snd = 0;
                for (std::size_t v694 = 0; v694 < v14; ++v694)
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
                            const float v699 = (v696 - v634);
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
                                const float v705 = (v697 / v640);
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

                            const bool v717 = (v640 < v716);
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
                float v749;
                float v750;
                if (v728)
                {
                    v749 = v639;
                    v750 = 0.0f;
                }
                else
                {
                    const float v729 = (v633 - v639);
                    const float v730 = (1.0f * v729);
                    const float v731 = (v639 + v730);
                    const double v732 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
                    const double v733 = (v732 * 0x1fef9db22d0e56p-54);
                    const double v734 = static_cast<double>(input.m_tracking.m_decayHops);
                    const double v735 = (1.0 / v734);
                    const bool v736 = (v733 <= v735);
                    double v741;
                    if (v736)
                    {
                        const double v737 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
                        const double v738 = (v737 * 0x1fef9db22d0e56p-54);
                        v741 = v738;
                    }
                    else
                    {
                        const double v739 = static_cast<double>(input.m_tracking.m_decayHops);
                        const double v740 = (1.0 / v739);
                        v741 = v740;
                    }

                    const double v742 = (-v741);
                    const double v743 = std::exp(v742);
                    const double v744 = (1.0 - v743);
                    const float v745 = static_cast<float>(v744);
                    const float v746 = (0.0f - v640);
                    const float v747 = (v745 * v746);
                    const float v748 = (v640 + v747);
                    v749 = v731;
                    v750 = v748;
                }

                const float v751 = 0.0f;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v633;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v634;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v751;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v636;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v632])) = v637;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v632])) = v638;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v749;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v750;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v632]) = v641;
            }

        }

        [[maybe_unused]] size_t loop_v752;
        loop_v752 = v15;
        for (std::size_t v753 = 0; v753 < v14; ++v753)
        {
            const float v754 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v753]);
            const float v755 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v753]);
            const float v756 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v753]);
            const bool v757 = state.m_tracker.m_model.m_claimed[v753];
            const bool v758 = !v757;
            bool v761;
            if (v758)
            {
                const bool v759 = (0xa7c5acp-40f <= v755);
                bool v760;
                if (v759)
                {
                    v760 = true;
                }
                else
                {
                    v760 = false;
                }

                v761 = v760;
            }
            else
            {
                v761 = false;
            }

            const bool v762 = (v761 == true);
            size_t v807;
            if (v762)
            {
                const bool v763 = (loop_v752 < 512);
                size_t v806;
                if (v763)
                {
                    const float v764 = std::get<0>(state.m_tracker.m_model.m_matcher.m_peaks[v753]);
                    const double v765 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
                    const double v766 = (v765 * 0x1fef9db22d0e56p-54);
                    const double v767 = static_cast<double>(input.m_tracking.m_attackHops);
                    const double v768 = (1.0 / v767);
                    const bool v769 = (v766 <= v768);
                    double v774;
                    if (v769)
                    {
                        const double v770 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
                        const double v771 = (v770 * 0x1fef9db22d0e56p-54);
                        v774 = v771;
                    }
                    else
                    {
                        const double v772 = static_cast<double>(input.m_tracking.m_attackHops);
                        const double v773 = (1.0 / v772);
                        v774 = v773;
                    }

                    const double v775 = (-v774);
                    const double v776 = std::exp(v775);
                    const double v777 = (1.0 - v776);
                    const float v778 = static_cast<float>(v777);
                    const float v779 = (v755 - 0.0f);
                    const float v780 = (v778 * v779);
                    const float v781 = (0.0f + v780);
                    const bool v782 = (0xa7c5acp-40f <= v781);
                    float v800;
                    if (v782)
                    {
                        const double v783 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
                        const double v784 = (v783 * 0x1fef9db22d0e56p-54);
                        const double v785 = static_cast<double>(input.m_tracking.m_attackHops);
                        const double v786 = (1.0 / v785);
                        const bool v787 = (v784 <= v786);
                        double v792;
                        if (v787)
                        {
                            const double v788 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
                            const double v789 = (v788 * 0x1fef9db22d0e56p-54);
                            v792 = v789;
                        }
                        else
                        {
                            const double v790 = static_cast<double>(input.m_tracking.m_attackHops);
                            const double v791 = (1.0 / v790);
                            v792 = v791;
                        }

                        const double v793 = (-v792);
                        const double v794 = std::exp(v793);
                        const double v795 = (1.0 - v794);
                        const float v796 = static_cast<float>(v795);
                        const float v797 = (v755 - 0.0f);
                        const float v798 = (v796 * v797);
                        const float v799 = (0.0f + v798);
                        v800 = v799;
                    }
                    else
                    {
                        v800 = 0xa7c5acp-40f;
                    }

                    const size_t v801 = loop_v752;
                    const float v802 = 0.0f;
                    const size_t v803 = 0;
                    const size_t v804 = 256;
                    std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v801]) = v754;
                    std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v801]) = v764;
                    std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v801]) = v755;
                    std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v801]) = v756;
                    std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v801])) = v802;
                    std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v801])) = v803;
                    std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v801]) = v754;
                    std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v801]) = v800;
                    std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v801]) = v804;
                    const size_t v805 = (static_cast<size_t>(loop_v752) + static_cast<size_t>(1));
                    v806 = v805;
                }
                else
                {
                    v806 = loop_v752;
                }

                v807 = v806;
            }
            else
            {
                v807 = loop_v752;
            }

            loop_v752 = v807;
        }

        const size_t v808 = (static_cast<size_t>(loop_v752) / static_cast<size_t>(2));
        struct loop_v809_Type
        {
        };

        [[maybe_unused]] loop_v809_Type loop_v809;
        for (std::size_t v810 = 0; v810 < v808; ++v810)
        {
            const size_t v811 = (static_cast<size_t>(v810) + static_cast<size_t>(1));
            const size_t v812 = (static_cast<size_t>(v808) - static_cast<size_t>(v811));
            [[maybe_unused]] size_t loop_v813;
            loop_v813 = v812;
            for (std::size_t v814 = 0; v814 < 12; ++v814)
            {
                const size_t v815 = (static_cast<size_t>(loop_v813) * static_cast<size_t>(2));
                const size_t v816 = (static_cast<size_t>(v815) + static_cast<size_t>(1));
                const bool v817 = (v816 < loop_v752);
                bool v962;
                size_t v963;
                if (v817)
                {
                    const size_t v818 = (static_cast<size_t>(v816) + static_cast<size_t>(1));
                    const bool v819 = (v818 < loop_v752);
                    bool v960;
                    size_t v961;
                    if (v819)
                    {
                        const float v828 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v816]);
                        const float v838 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v818]);
                        const double v840 = static_cast<double>(v828);
                        const bool v841 = std::isfinite(v840);
                        const bool v842 = (v841 == true);
                        bool v849;
                        if (v842)
                        {
                            const double v843 = static_cast<double>(v838);
                            const bool v844 = std::isfinite(v843);
                            const bool v845 = !v844;
                            bool v848;
                            if (v845)
                            {
                                v848 = true;
                            }
                            else
                            {
                                const bool v846 = (v838 < v828);
                                bool v847;
                                if (v846)
                                {
                                    v847 = true;
                                }
                                else
                                {
                                    v847 = false;
                                }

                                v848 = v847;
                            }

                            v849 = v848;
                        }
                        else
                        {
                            v849 = false;
                        }

                        const bool v850 = (v849 == true);
                        size_t v851;
                        if (v850)
                        {
                            v851 = v818;
                        }
                        else
                        {
                            v851 = v816;
                        }

                        const float v860 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                        const float v870 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v851]);
                        const double v872 = static_cast<double>(v860);
                        const bool v873 = std::isfinite(v872);
                        const bool v874 = (v873 == true);
                        bool v881;
                        if (v874)
                        {
                            const double v875 = static_cast<double>(v870);
                            const bool v876 = std::isfinite(v875);
                            const bool v877 = !v876;
                            bool v880;
                            if (v877)
                            {
                                v880 = true;
                            }
                            else
                            {
                                const bool v878 = (v870 < v860);
                                bool v879;
                                if (v878)
                                {
                                    v879 = true;
                                }
                                else
                                {
                                    v879 = false;
                                }

                                v880 = v879;
                            }

                            v881 = v880;
                        }
                        else
                        {
                            v881 = false;
                        }

                        const bool v882 = (v881 == true);
                        bool v904;
                        size_t v905;
                        if (v882)
                        {
                            const float v884 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const float v885 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const float v886 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const float v887 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const float v888 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]));
                            const size_t v889 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]));
                            const float v890 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const float v891 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const size_t v892 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const float v894 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v851]);
                            const float v895 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v851]);
                            const float v896 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v851]);
                            const float v897 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v851]);
                            const float v898 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v851]));
                            const size_t v899 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v851]));
                            const float v900 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v851]);
                            const float v901 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v851]);
                            const size_t v902 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v851]);
                            const size_t v903 = loop_v813;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v903]) = v894;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v903]) = v895;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v903]) = v896;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v903]) = v897;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v903])) = v898;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v903])) = v899;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v903]) = v900;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v903]) = v901;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v903]) = v902;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v851]) = v884;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v851]) = v885;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v851]) = v886;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v851]) = v887;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v851])) = v888;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v851])) = v889;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v851]) = v890;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v851]) = v891;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v851]) = v892;
                            v904 = false;
                            v905 = v851;
                        }
                        else
                        {
                            v904 = true;
                            v905 = loop_v813;
                        }

                        v960 = v904;
                        v961 = v905;
                    }
                    else
                    {
                        const float v914 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                        const float v924 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v816]);
                        const double v926 = static_cast<double>(v914);
                        const bool v927 = std::isfinite(v926);
                        const bool v928 = (v927 == true);
                        bool v935;
                        if (v928)
                        {
                            const double v929 = static_cast<double>(v924);
                            const bool v930 = std::isfinite(v929);
                            const bool v931 = !v930;
                            bool v934;
                            if (v931)
                            {
                                v934 = true;
                            }
                            else
                            {
                                const bool v932 = (v924 < v914);
                                bool v933;
                                if (v932)
                                {
                                    v933 = true;
                                }
                                else
                                {
                                    v933 = false;
                                }

                                v934 = v933;
                            }

                            v935 = v934;
                        }
                        else
                        {
                            v935 = false;
                        }

                        const bool v936 = (v935 == true);
                        bool v958;
                        size_t v959;
                        if (v936)
                        {
                            const float v938 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const float v939 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const float v940 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const float v941 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const float v942 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]));
                            const size_t v943 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]));
                            const float v944 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const float v945 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const size_t v946 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v813]);
                            const float v948 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v816]);
                            const float v949 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v816]);
                            const float v950 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v816]);
                            const float v951 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v816]);
                            const float v952 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v816]));
                            const size_t v953 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v816]));
                            const float v954 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v816]);
                            const float v955 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v816]);
                            const size_t v956 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v816]);
                            const size_t v957 = loop_v813;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v957]) = v948;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v957]) = v949;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v957]) = v950;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v957]) = v951;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v957])) = v952;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v957])) = v953;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v957]) = v954;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v957]) = v955;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v957]) = v956;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v816]) = v938;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v816]) = v939;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v816]) = v940;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v816]) = v941;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v816])) = v942;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v816])) = v943;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v816]) = v944;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v816]) = v945;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v816]) = v946;
                            v958 = false;
                            v959 = v816;
                        }
                        else
                        {
                            v958 = true;
                            v959 = loop_v813;
                        }

                        v960 = v958;
                        v961 = v959;
                    }

                    v962 = v960;
                    v963 = v961;
                }
                else
                {
                    v962 = true;
                    v963 = loop_v813;
                }

                loop_v813 = v963;
                if (v962)
                {
                    break;
                }
            }

        }

        const size_t v964 = loop_v752;
        struct loop_v965_Type
        {
        };

        [[maybe_unused]] loop_v965_Type loop_v965;
        for (std::size_t v966 = 0; v966 < v964; ++v966)
        {
            const size_t v967 = (static_cast<size_t>(v966) + static_cast<size_t>(1));
            const size_t v968 = (static_cast<size_t>(loop_v752) - static_cast<size_t>(v967));
            const bool v969 = (0 < v968);
            if (v969)
            {
                const float v971 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v972 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v973 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v974 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v975 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v976 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v977 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v978 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v979 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v981 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v968]);
                const float v982 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v968]);
                const float v983 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v968]);
                const float v984 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v968]);
                const float v985 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v968]));
                const size_t v986 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v968]));
                const float v987 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v968]);
                const float v988 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v968]);
                const size_t v989 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v968]);
                const size_t v990 = 0;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v990]) = v981;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v990]) = v982;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v990]) = v983;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v990]) = v984;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v990])) = v985;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v990])) = v986;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v990]) = v987;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v990]) = v988;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v990]) = v989;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v968]) = v971;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v968]) = v972;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v968]) = v973;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v968]) = v974;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v968])) = v975;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v968])) = v976;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v968]) = v977;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v968]) = v978;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v968]) = v979;
                [[maybe_unused]] size_t loop_v991;
                loop_v991 = 0;
                for (std::size_t v992 = 0; v992 < 12; ++v992)
                {
                    const size_t v993 = (static_cast<size_t>(loop_v991) * static_cast<size_t>(2));
                    const size_t v994 = (static_cast<size_t>(v993) + static_cast<size_t>(1));
                    const bool v995 = (v994 < v968);
                    bool v1140;
                    size_t v1141;
                    if (v995)
                    {
                        const size_t v996 = (static_cast<size_t>(v994) + static_cast<size_t>(1));
                        const bool v997 = (v996 < v968);
                        bool v1138;
                        size_t v1139;
                        if (v997)
                        {
                            const float v1006 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v994]);
                            const float v1016 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v996]);
                            const double v1018 = static_cast<double>(v1006);
                            const bool v1019 = std::isfinite(v1018);
                            const bool v1020 = (v1019 == true);
                            bool v1027;
                            if (v1020)
                            {
                                const double v1021 = static_cast<double>(v1016);
                                const bool v1022 = std::isfinite(v1021);
                                const bool v1023 = !v1022;
                                bool v1026;
                                if (v1023)
                                {
                                    v1026 = true;
                                }
                                else
                                {
                                    const bool v1024 = (v1016 < v1006);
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

                                v1027 = v1026;
                            }
                            else
                            {
                                v1027 = false;
                            }

                            const bool v1028 = (v1027 == true);
                            size_t v1029;
                            if (v1028)
                            {
                                v1029 = v996;
                            }
                            else
                            {
                                v1029 = v994;
                            }

                            const float v1038 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1048 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1029]);
                            const double v1050 = static_cast<double>(v1038);
                            const bool v1051 = std::isfinite(v1050);
                            const bool v1052 = (v1051 == true);
                            bool v1059;
                            if (v1052)
                            {
                                const double v1053 = static_cast<double>(v1048);
                                const bool v1054 = std::isfinite(v1053);
                                const bool v1055 = !v1054;
                                bool v1058;
                                if (v1055)
                                {
                                    v1058 = true;
                                }
                                else
                                {
                                    const bool v1056 = (v1048 < v1038);
                                    bool v1057;
                                    if (v1056)
                                    {
                                        v1057 = true;
                                    }
                                    else
                                    {
                                        v1057 = false;
                                    }

                                    v1058 = v1057;
                                }

                                v1059 = v1058;
                            }
                            else
                            {
                                v1059 = false;
                            }

                            const bool v1060 = (v1059 == true);
                            bool v1082;
                            size_t v1083;
                            if (v1060)
                            {
                                const float v1062 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const float v1063 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const float v1064 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const float v1065 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const float v1066 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]));
                                const size_t v1067 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]));
                                const float v1068 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const float v1069 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const size_t v1070 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const float v1072 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1029]);
                                const float v1073 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1029]);
                                const float v1074 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1029]);
                                const float v1075 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1029]);
                                const float v1076 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1029]));
                                const size_t v1077 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1029]));
                                const float v1078 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1029]);
                                const float v1079 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1029]);
                                const size_t v1080 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1029]);
                                const size_t v1081 = loop_v991;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1072;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1073;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1074;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1075;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1081])) = v1076;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1081])) = v1077;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1078;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1079;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1080;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1062;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1063;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1064;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1065;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1029])) = v1066;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1029])) = v1067;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1068;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1069;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1070;
                                v1082 = false;
                                v1083 = v1029;
                            }
                            else
                            {
                                v1082 = true;
                                v1083 = loop_v991;
                            }

                            v1138 = v1082;
                            v1139 = v1083;
                        }
                        else
                        {
                            const float v1092 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1102 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v994]);
                            const double v1104 = static_cast<double>(v1092);
                            const bool v1105 = std::isfinite(v1104);
                            const bool v1106 = (v1105 == true);
                            bool v1113;
                            if (v1106)
                            {
                                const double v1107 = static_cast<double>(v1102);
                                const bool v1108 = std::isfinite(v1107);
                                const bool v1109 = !v1108;
                                bool v1112;
                                if (v1109)
                                {
                                    v1112 = true;
                                }
                                else
                                {
                                    const bool v1110 = (v1102 < v1092);
                                    bool v1111;
                                    if (v1110)
                                    {
                                        v1111 = true;
                                    }
                                    else
                                    {
                                        v1111 = false;
                                    }

                                    v1112 = v1111;
                                }

                                v1113 = v1112;
                            }
                            else
                            {
                                v1113 = false;
                            }

                            const bool v1114 = (v1113 == true);
                            bool v1136;
                            size_t v1137;
                            if (v1114)
                            {
                                const float v1116 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const float v1117 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const float v1118 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const float v1119 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const float v1120 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]));
                                const size_t v1121 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]));
                                const float v1122 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const float v1123 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const size_t v1124 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                                const float v1126 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v994]);
                                const float v1127 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v994]);
                                const float v1128 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v994]);
                                const float v1129 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v994]);
                                const float v1130 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v994]));
                                const size_t v1131 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v994]));
                                const float v1132 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v994]);
                                const float v1133 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v994]);
                                const size_t v1134 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v994]);
                                const size_t v1135 = loop_v991;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1126;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1127;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1128;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1129;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1135])) = v1130;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1135])) = v1131;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1132;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1133;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1134;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v994]) = v1116;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v994]) = v1117;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v994]) = v1118;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v994]) = v1119;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v994])) = v1120;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v994])) = v1121;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v994]) = v1122;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v994]) = v1123;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v994]) = v1124;
                                v1136 = false;
                                v1137 = v994;
                            }
                            else
                            {
                                v1136 = true;
                                v1137 = loop_v991;
                            }

                            v1138 = v1136;
                            v1139 = v1137;
                        }

                        v1140 = v1138;
                        v1141 = v1139;
                    }
                    else
                    {
                        v1140 = true;
                        v1141 = loop_v991;
                    }

                    loop_v991 = v1141;
                    if (v1140)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1142 = (loop_v752 < input.m_tracking.m_budget);
        size_t v1143;
        if (v1142)
        {
            v1143 = loop_v752;
        }
        else
        {
            v1143 = input.m_tracking.m_budget;
        }

        [[maybe_unused]] size_t loop_v1144;
        loop_v1144 = 0;
        for (std::size_t v1145 = 0; v1145 < v1143; ++v1145)
        {
            const bool v1146 = (loop_v1144 < 256);
            bool v1165;
            size_t v1166;
            if (v1146)
            {
                const float v1154 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1144]);
                const double v1156 = static_cast<double>(v1154);
                const bool v1157 = std::isfinite(v1156);
                bool v1160;
                if (v1157)
                {
                    const bool v1158 = (0xa7c5acp-40f <= v1154);
                    bool v1159;
                    if (v1158)
                    {
                        v1159 = true;
                    }
                    else
                    {
                        v1159 = false;
                    }

                    v1160 = v1159;
                }
                else
                {
                    v1160 = false;
                }

                const bool v1161 = (v1160 == true);
                bool v1163;
                size_t v1164;
                if (v1161)
                {
                    const size_t v1162 = (static_cast<size_t>(loop_v1144) + static_cast<size_t>(1));
                    v1163 = false;
                    v1164 = v1162;
                }
                else
                {
                    v1163 = true;
                    v1164 = loop_v1144;
                }

                v1165 = v1163;
                v1166 = v1164;
            }
            else
            {
                v1165 = true;
                v1166 = loop_v1144;
            }

            loop_v1144 = v1166;
            if (v1165)
            {
                break;
            }
        }

        const size_t v1167 = loop_v1144;
        state.m_tracker.m_model.m_count = v1167;
        std::array<size_t, 256> v1168;
        for (std::size_t v1169 = 0; v1169 < 256; ++v1169)
        {
            v1168[v1169] = 256;
        }

        const size_t v1170 = state.m_tracker.m_model.m_count;
        struct loop_v1171_Type
        {
        };

        [[maybe_unused]] loop_v1171_Type loop_v1171;
        for (std::size_t v1172 = 0; v1172 < v1170; ++v1172)
        {
            const size_t v1173 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1172]);
            const bool v1174 = (v1173 < 256);
            if (v1174)
            {
                v1168[v1173] = v1172;
            }
            else
            {
            }

        }

        struct loop_v1175_Type
        {
        };

        [[maybe_unused]] loop_v1175_Type loop_v1175;
        for (std::size_t v1176 = 0; v1176 < 9; ++v1176)
        {
            const size_t v1177 = std::get<1>(state.m_voices[v1176]);
            const bool v1178 = (v1177 < 256);
            if (v1178)
            {
                const size_t v1179 = v1168[v1177];
                const float v1180 = std::get<0>(input.m_controls[v1176]);
                const float v1181 = std::get<1>(input.m_controls[v1176]);
                const float v1182 = std::get<2>(input.m_controls[v1176]);
                const float v1183 = std::get<3>(input.m_controls[v1176]);
                const float v1184 = std::get<4>(input.m_controls[v1176]);
                const float v1185 = std::get<5>(input.m_controls[v1176]);
                std::get<0>(std::get<0>(state.m_voices[v1176])) = v1180;
                std::get<1>(std::get<0>(state.m_voices[v1176])) = v1181;
                std::get<2>(std::get<0>(state.m_voices[v1176])) = v1182;
                std::get<3>(std::get<0>(state.m_voices[v1176])) = v1183;
                std::get<4>(std::get<0>(state.m_voices[v1176])) = v1184;
                std::get<5>(std::get<0>(state.m_voices[v1176])) = v1185;
                std::get<1>(state.m_voices[v1176]) = v1179;
            }
            else
            {
                const float v1186 = std::get<0>(input.m_controls[v1176]);
                const float v1187 = std::get<1>(input.m_controls[v1176]);
                const float v1188 = std::get<2>(input.m_controls[v1176]);
                const float v1189 = std::get<3>(input.m_controls[v1176]);
                const float v1190 = std::get<4>(input.m_controls[v1176]);
                const float v1191 = std::get<5>(input.m_controls[v1176]);
                const size_t v1192 = 256;
                std::get<0>(std::get<0>(state.m_voices[v1176])) = v1186;
                std::get<1>(std::get<0>(state.m_voices[v1176])) = v1187;
                std::get<2>(std::get<0>(state.m_voices[v1176])) = v1188;
                std::get<3>(std::get<0>(state.m_voices[v1176])) = v1189;
                std::get<4>(std::get<0>(state.m_voices[v1176])) = v1190;
                std::get<5>(std::get<0>(state.m_voices[v1176])) = v1191;
                std::get<1>(state.m_voices[v1176]) = v1192;
            }

        }

    }

};
