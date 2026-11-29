#pragma once

// Generated from DSP.GangedRandomLFO.prepareRound. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct GangedRandomLFORound
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        std::uint64_t m_seed;
        std::array<float, 4> m_source;
        std::array<float, 4> m_target;
        std::array<float, 4> m_shape;
        std::array<double, 4> m_waitingIncrement;
        std::array<double, 4> m_movingIncrement;
        std::array<double, 4> m_waitingSamples;
        std::array<double, 4> m_laneEndSamples;
        double m_roundSamples;
        size_t m_initialFrameStart;
        size_t m_initialPosition;
    };

    struct Input
    {
        struct
        {
            struct
            {
                double m_muSeconds;
                double m_sigmaSeconds;
                double m_internalSigmaHz;
            } m_waiting;

            struct
            {
                double m_muSeconds;
                double m_sigmaSeconds;
                double m_internalSigmaHz;
            } m_moving;

            float m_targetInternalSigma;
        } m_parameters;

        double m_sampleRate;
        size_t m_count;
        bool m_initial;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const bool v0 = (input.m_initial == true);
        if (v0)
        {
            const std::uint64_t v1 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
            const std::uint64_t v2 = (v1 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
            const std::uint64_t v3 = (v1 ^ v2);
            const std::uint64_t v4 = (v3 * static_cast<std::uint64_t>(13787848793156543929ULL));
            const std::uint64_t v5 = (v4 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
            const std::uint64_t v6 = (v4 ^ v5);
            const std::uint64_t v7 = (v6 * static_cast<std::uint64_t>(10723151780598845931ULL));
            const std::uint64_t v8 = (v7 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
            const std::uint64_t v9 = (v7 ^ v8);
            const std::uint64_t v10 = (v9 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
            const double v11 = static_cast<double>(v10);
            const double v12 = (v11 + 0x10000000000000p-53);
            const double v13 = (v12 / 0x10000000000000p0);
            state.m_seed = v1;
            const size_t v14 = input.m_count;
            struct loop_v15_Type
            {
            };

            [[maybe_unused]] loop_v15_Type loop_v15;
            for (std::size_t v16 = 0; v16 < v14; ++v16)
            {
                const double v17 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                const bool v18 = (0.0 < v17);
                double v20;
                if (v18)
                {
                    const double v19 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                    v20 = v19;
                }
                else
                {
                    v20 = 0.0;
                }

                const bool v21 = (v20 == 0.0);
                const bool v22 = (v21 == true);
                double v62;
                std::uint64_t v63;
                if (v22)
                {
                    v62 = v13;
                    v63 = state.m_seed;
                }
                else
                {
                    const std::uint64_t v23 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v24 = (v23 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v25 = (v23 ^ v24);
                    const std::uint64_t v26 = (v25 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v27 = (v26 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v28 = (v26 ^ v27);
                    const std::uint64_t v29 = (v28 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v30 = (v29 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v31 = (v29 ^ v30);
                    const std::uint64_t v32 = (v31 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v33 = static_cast<double>(v32);
                    const double v34 = (v33 + 0x10000000000000p-53);
                    const double v35 = (v34 / 0x10000000000000p0);
                    const std::uint64_t v36 = (v23 + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v37 = (v36 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v38 = (v36 ^ v37);
                    const std::uint64_t v39 = (v38 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v40 = (v39 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v41 = (v39 ^ v40);
                    const std::uint64_t v42 = (v41 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v43 = (v42 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v44 = (v42 ^ v43);
                    const std::uint64_t v45 = (v44 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v46 = static_cast<double>(v45);
                    const double v47 = (v46 + 0x10000000000000p-53);
                    const double v48 = (v47 / 0x10000000000000p0);
                    const double v49 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                    const bool v50 = (0.0 < v49);
                    double v52;
                    if (v50)
                    {
                        const double v51 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                        v52 = v51;
                    }
                    else
                    {
                        v52 = 0.0;
                    }

                    const double v53 = (-0x10000000000000p-51);
                    const double v54 = std::log(v35);
                    const double v55 = (v53 * v54);
                    const double v56 = std::sqrt(v55);
                    const double v57 = (v52 * v56);
                    const double v58 = (0x1921fb54442d18p-50 * v48);
                    const double v59 = std::cos(v58);
                    const double v60 = (v57 * v59);
                    const double v61 = (v13 + v60);
                    v62 = v61;
                    v63 = v36;
                }

                state.m_seed = v63;
                const bool v64 = (v62 < 0.0);
                double v67;
                if (v64)
                {
                    v67 = 0.0;
                }
                else
                {
                    const bool v65 = (1.0 < v62);
                    double v66;
                    if (v65)
                    {
                        v66 = 1.0;
                    }
                    else
                    {
                        v66 = v62;
                    }

                    v67 = v66;
                }

                const float v68 = static_cast<float>(v67);
                state.m_source[v16] = v68;
            }

            const bool v69 = (0.0 < input.m_parameters.m_waiting.m_sigmaSeconds);
            double v70;
            if (v69)
            {
                v70 = input.m_parameters.m_waiting.m_sigmaSeconds;
            }
            else
            {
                v70 = 0.0;
            }

            const bool v71 = (v70 == 0.0);
            const bool v72 = (v71 == true);
            double v110;
            std::uint64_t v111;
            if (v72)
            {
                v110 = input.m_parameters.m_waiting.m_muSeconds;
                v111 = state.m_seed;
            }
            else
            {
                const std::uint64_t v73 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v74 = (v73 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v75 = (v73 ^ v74);
                const std::uint64_t v76 = (v75 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v77 = (v76 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v78 = (v76 ^ v77);
                const std::uint64_t v79 = (v78 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v80 = (v79 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v81 = (v79 ^ v80);
                const std::uint64_t v82 = (v81 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v83 = static_cast<double>(v82);
                const double v84 = (v83 + 0x10000000000000p-53);
                const double v85 = (v84 / 0x10000000000000p0);
                const std::uint64_t v86 = (v73 + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v87 = (v86 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v88 = (v86 ^ v87);
                const std::uint64_t v89 = (v88 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v90 = (v89 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v91 = (v89 ^ v90);
                const std::uint64_t v92 = (v91 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v93 = (v92 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v94 = (v92 ^ v93);
                const std::uint64_t v95 = (v94 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v96 = static_cast<double>(v95);
                const double v97 = (v96 + 0x10000000000000p-53);
                const double v98 = (v97 / 0x10000000000000p0);
                const bool v99 = (0.0 < input.m_parameters.m_waiting.m_sigmaSeconds);
                double v100;
                if (v99)
                {
                    v100 = input.m_parameters.m_waiting.m_sigmaSeconds;
                }
                else
                {
                    v100 = 0.0;
                }

                const double v101 = (-0x10000000000000p-51);
                const double v102 = std::log(v85);
                const double v103 = (v101 * v102);
                const double v104 = std::sqrt(v103);
                const double v105 = (v100 * v104);
                const double v106 = (0x1921fb54442d18p-50 * v98);
                const double v107 = std::cos(v106);
                const double v108 = (v105 * v107);
                const double v109 = (input.m_parameters.m_waiting.m_muSeconds + v108);
                v110 = v109;
                v111 = v86;
            }

            state.m_seed = v111;
            const double v112 = (1.0 / input.m_sampleRate);
            const bool v113 = (v110 < 0.0);
            double v115;
            if (v113)
            {
                const double v114 = (-v110);
                v115 = v114;
            }
            else
            {
                v115 = v110;
            }

            const bool v116 = (v112 < v115);
            double v121;
            if (v116)
            {
                const bool v117 = (v110 < 0.0);
                double v119;
                if (v117)
                {
                    const double v118 = (-v110);
                    v119 = v118;
                }
                else
                {
                    v119 = v110;
                }

                v121 = v119;
            }
            else
            {
                const double v120 = (1.0 / input.m_sampleRate);
                v121 = v120;
            }

            const double v122 = (1.0 / v121);
            const double v123 = (input.m_sampleRate * 0x1c200000000000p-41);
            const double v124 = (1.0 / v123);
            const size_t v125 = input.m_count;
            struct loop_v126_Type
            {
            };

            [[maybe_unused]] loop_v126_Type loop_v126;
            for (std::size_t v127 = 0; v127 < v125; ++v127)
            {
                const bool v128 = (0.0 < input.m_parameters.m_waiting.m_internalSigmaHz);
                double v129;
                if (v128)
                {
                    v129 = input.m_parameters.m_waiting.m_internalSigmaHz;
                }
                else
                {
                    v129 = 0.0;
                }

                const bool v130 = (v129 == 0.0);
                const bool v131 = (v130 == true);
                double v169;
                std::uint64_t v170;
                if (v131)
                {
                    v169 = v122;
                    v170 = state.m_seed;
                }
                else
                {
                    const std::uint64_t v132 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v133 = (v132 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v134 = (v132 ^ v133);
                    const std::uint64_t v135 = (v134 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v136 = (v135 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v137 = (v135 ^ v136);
                    const std::uint64_t v138 = (v137 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v139 = (v138 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v140 = (v138 ^ v139);
                    const std::uint64_t v141 = (v140 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v142 = static_cast<double>(v141);
                    const double v143 = (v142 + 0x10000000000000p-53);
                    const double v144 = (v143 / 0x10000000000000p0);
                    const std::uint64_t v145 = (v132 + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v146 = (v145 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v147 = (v145 ^ v146);
                    const std::uint64_t v148 = (v147 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v149 = (v148 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v150 = (v148 ^ v149);
                    const std::uint64_t v151 = (v150 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v152 = (v151 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v153 = (v151 ^ v152);
                    const std::uint64_t v154 = (v153 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v155 = static_cast<double>(v154);
                    const double v156 = (v155 + 0x10000000000000p-53);
                    const double v157 = (v156 / 0x10000000000000p0);
                    const bool v158 = (0.0 < input.m_parameters.m_waiting.m_internalSigmaHz);
                    double v159;
                    if (v158)
                    {
                        v159 = input.m_parameters.m_waiting.m_internalSigmaHz;
                    }
                    else
                    {
                        v159 = 0.0;
                    }

                    const double v160 = (-0x10000000000000p-51);
                    const double v161 = std::log(v144);
                    const double v162 = (v160 * v161);
                    const double v163 = std::sqrt(v162);
                    const double v164 = (v159 * v163);
                    const double v165 = (0x1921fb54442d18p-50 * v157);
                    const double v166 = std::cos(v165);
                    const double v167 = (v164 * v166);
                    const double v168 = (v122 + v167);
                    v169 = v168;
                    v170 = v145;
                }

                state.m_seed = v170;
                const bool v171 = (v169 < 0.0);
                double v173;
                if (v171)
                {
                    const double v172 = (-v169);
                    v173 = v172;
                }
                else
                {
                    v173 = v169;
                }

                const double v174 = (v173 / input.m_sampleRate);
                const bool v175 = (v124 < v174);
                double v180;
                if (v175)
                {
                    const bool v176 = (v169 < 0.0);
                    double v178;
                    if (v176)
                    {
                        const double v177 = (-v169);
                        v178 = v177;
                    }
                    else
                    {
                        v178 = v169;
                    }

                    const double v179 = (v178 / input.m_sampleRate);
                    v180 = v179;
                }
                else
                {
                    v180 = v124;
                }

                state.m_waitingIncrement[v127] = v180;
            }

            const bool v181 = (0.0 < input.m_parameters.m_moving.m_sigmaSeconds);
            double v182;
            if (v181)
            {
                v182 = input.m_parameters.m_moving.m_sigmaSeconds;
            }
            else
            {
                v182 = 0.0;
            }

            const bool v183 = (v182 == 0.0);
            const bool v184 = (v183 == true);
            double v222;
            std::uint64_t v223;
            if (v184)
            {
                v222 = input.m_parameters.m_moving.m_muSeconds;
                v223 = state.m_seed;
            }
            else
            {
                const std::uint64_t v185 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v186 = (v185 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v187 = (v185 ^ v186);
                const std::uint64_t v188 = (v187 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v189 = (v188 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v190 = (v188 ^ v189);
                const std::uint64_t v191 = (v190 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v192 = (v191 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v193 = (v191 ^ v192);
                const std::uint64_t v194 = (v193 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v195 = static_cast<double>(v194);
                const double v196 = (v195 + 0x10000000000000p-53);
                const double v197 = (v196 / 0x10000000000000p0);
                const std::uint64_t v198 = (v185 + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v199 = (v198 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v200 = (v198 ^ v199);
                const std::uint64_t v201 = (v200 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v202 = (v201 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v203 = (v201 ^ v202);
                const std::uint64_t v204 = (v203 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v205 = (v204 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v206 = (v204 ^ v205);
                const std::uint64_t v207 = (v206 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v208 = static_cast<double>(v207);
                const double v209 = (v208 + 0x10000000000000p-53);
                const double v210 = (v209 / 0x10000000000000p0);
                const bool v211 = (0.0 < input.m_parameters.m_moving.m_sigmaSeconds);
                double v212;
                if (v211)
                {
                    v212 = input.m_parameters.m_moving.m_sigmaSeconds;
                }
                else
                {
                    v212 = 0.0;
                }

                const double v213 = (-0x10000000000000p-51);
                const double v214 = std::log(v197);
                const double v215 = (v213 * v214);
                const double v216 = std::sqrt(v215);
                const double v217 = (v212 * v216);
                const double v218 = (0x1921fb54442d18p-50 * v210);
                const double v219 = std::cos(v218);
                const double v220 = (v217 * v219);
                const double v221 = (input.m_parameters.m_moving.m_muSeconds + v220);
                v222 = v221;
                v223 = v198;
            }

            state.m_seed = v223;
            const double v224 = (1.0 / input.m_sampleRate);
            const bool v225 = (v222 < 0.0);
            double v227;
            if (v225)
            {
                const double v226 = (-v222);
                v227 = v226;
            }
            else
            {
                v227 = v222;
            }

            const bool v228 = (v224 < v227);
            double v233;
            if (v228)
            {
                const bool v229 = (v222 < 0.0);
                double v231;
                if (v229)
                {
                    const double v230 = (-v222);
                    v231 = v230;
                }
                else
                {
                    v231 = v222;
                }

                v233 = v231;
            }
            else
            {
                const double v232 = (1.0 / input.m_sampleRate);
                v233 = v232;
            }

            const double v234 = (1.0 / v233);
            const double v235 = (input.m_sampleRate * 0x1c200000000000p-41);
            const double v236 = (1.0 / v235);
            const size_t v237 = input.m_count;
            struct loop_v238_Type
            {
            };

            [[maybe_unused]] loop_v238_Type loop_v238;
            for (std::size_t v239 = 0; v239 < v237; ++v239)
            {
                const bool v240 = (0.0 < input.m_parameters.m_moving.m_internalSigmaHz);
                double v241;
                if (v240)
                {
                    v241 = input.m_parameters.m_moving.m_internalSigmaHz;
                }
                else
                {
                    v241 = 0.0;
                }

                const bool v242 = (v241 == 0.0);
                const bool v243 = (v242 == true);
                double v281;
                std::uint64_t v282;
                if (v243)
                {
                    v281 = v234;
                    v282 = state.m_seed;
                }
                else
                {
                    const std::uint64_t v244 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v245 = (v244 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v246 = (v244 ^ v245);
                    const std::uint64_t v247 = (v246 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v248 = (v247 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v249 = (v247 ^ v248);
                    const std::uint64_t v250 = (v249 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v251 = (v250 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v252 = (v250 ^ v251);
                    const std::uint64_t v253 = (v252 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v254 = static_cast<double>(v253);
                    const double v255 = (v254 + 0x10000000000000p-53);
                    const double v256 = (v255 / 0x10000000000000p0);
                    const std::uint64_t v257 = (v244 + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v258 = (v257 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v259 = (v257 ^ v258);
                    const std::uint64_t v260 = (v259 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v261 = (v260 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v262 = (v260 ^ v261);
                    const std::uint64_t v263 = (v262 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v264 = (v263 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v265 = (v263 ^ v264);
                    const std::uint64_t v266 = (v265 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v267 = static_cast<double>(v266);
                    const double v268 = (v267 + 0x10000000000000p-53);
                    const double v269 = (v268 / 0x10000000000000p0);
                    const bool v270 = (0.0 < input.m_parameters.m_moving.m_internalSigmaHz);
                    double v271;
                    if (v270)
                    {
                        v271 = input.m_parameters.m_moving.m_internalSigmaHz;
                    }
                    else
                    {
                        v271 = 0.0;
                    }

                    const double v272 = (-0x10000000000000p-51);
                    const double v273 = std::log(v256);
                    const double v274 = (v272 * v273);
                    const double v275 = std::sqrt(v274);
                    const double v276 = (v271 * v275);
                    const double v277 = (0x1921fb54442d18p-50 * v269);
                    const double v278 = std::cos(v277);
                    const double v279 = (v276 * v278);
                    const double v280 = (v234 + v279);
                    v281 = v280;
                    v282 = v257;
                }

                state.m_seed = v282;
                const bool v283 = (v281 < 0.0);
                double v285;
                if (v283)
                {
                    const double v284 = (-v281);
                    v285 = v284;
                }
                else
                {
                    v285 = v281;
                }

                const double v286 = (v285 / input.m_sampleRate);
                const bool v287 = (v236 < v286);
                double v292;
                if (v287)
                {
                    const bool v288 = (v281 < 0.0);
                    double v290;
                    if (v288)
                    {
                        const double v289 = (-v281);
                        v290 = v289;
                    }
                    else
                    {
                        v290 = v281;
                    }

                    const double v291 = (v290 / input.m_sampleRate);
                    v292 = v291;
                }
                else
                {
                    v292 = v236;
                }

                state.m_movingIncrement[v239] = v292;
            }

            const std::uint64_t v293 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
            const std::uint64_t v294 = (v293 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
            const std::uint64_t v295 = (v293 ^ v294);
            const std::uint64_t v296 = (v295 * static_cast<std::uint64_t>(13787848793156543929ULL));
            const std::uint64_t v297 = (v296 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
            const std::uint64_t v298 = (v296 ^ v297);
            const std::uint64_t v299 = (v298 * static_cast<std::uint64_t>(10723151780598845931ULL));
            const std::uint64_t v300 = (v299 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
            const std::uint64_t v301 = (v299 ^ v300);
            const std::uint64_t v302 = (v301 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
            const double v303 = static_cast<double>(v302);
            const double v304 = (v303 + 0x10000000000000p-53);
            const double v305 = (v304 / 0x10000000000000p0);
            state.m_seed = v293;
            const size_t v306 = input.m_count;
            struct loop_v307_Type
            {
            };

            [[maybe_unused]] loop_v307_Type loop_v307;
            for (std::size_t v308 = 0; v308 < v306; ++v308)
            {
                const double v309 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                const bool v310 = (0.0 < v309);
                double v312;
                if (v310)
                {
                    const double v311 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                    v312 = v311;
                }
                else
                {
                    v312 = 0.0;
                }

                const bool v313 = (v312 == 0.0);
                const bool v314 = (v313 == true);
                double v354;
                std::uint64_t v355;
                if (v314)
                {
                    v354 = v305;
                    v355 = state.m_seed;
                }
                else
                {
                    const std::uint64_t v315 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v316 = (v315 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v317 = (v315 ^ v316);
                    const std::uint64_t v318 = (v317 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v319 = (v318 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v320 = (v318 ^ v319);
                    const std::uint64_t v321 = (v320 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v322 = (v321 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v323 = (v321 ^ v322);
                    const std::uint64_t v324 = (v323 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v325 = static_cast<double>(v324);
                    const double v326 = (v325 + 0x10000000000000p-53);
                    const double v327 = (v326 / 0x10000000000000p0);
                    const std::uint64_t v328 = (v315 + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v329 = (v328 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v330 = (v328 ^ v329);
                    const std::uint64_t v331 = (v330 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v332 = (v331 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v333 = (v331 ^ v332);
                    const std::uint64_t v334 = (v333 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v335 = (v334 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v336 = (v334 ^ v335);
                    const std::uint64_t v337 = (v336 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v338 = static_cast<double>(v337);
                    const double v339 = (v338 + 0x10000000000000p-53);
                    const double v340 = (v339 / 0x10000000000000p0);
                    const double v341 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                    const bool v342 = (0.0 < v341);
                    double v344;
                    if (v342)
                    {
                        const double v343 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                        v344 = v343;
                    }
                    else
                    {
                        v344 = 0.0;
                    }

                    const double v345 = (-0x10000000000000p-51);
                    const double v346 = std::log(v327);
                    const double v347 = (v345 * v346);
                    const double v348 = std::sqrt(v347);
                    const double v349 = (v344 * v348);
                    const double v350 = (0x1921fb54442d18p-50 * v340);
                    const double v351 = std::cos(v350);
                    const double v352 = (v349 * v351);
                    const double v353 = (v305 + v352);
                    v354 = v353;
                    v355 = v328;
                }

                state.m_seed = v355;
                const bool v356 = (v354 < 0.0);
                double v359;
                if (v356)
                {
                    v359 = 0.0;
                }
                else
                {
                    const bool v357 = (1.0 < v354);
                    double v358;
                    if (v357)
                    {
                        v358 = 1.0;
                    }
                    else
                    {
                        v358 = v354;
                    }

                    v359 = v358;
                }

                const float v360 = static_cast<float>(v359);
                state.m_target[v308] = v360;
            }

            const size_t v361 = input.m_count;
            struct loop_v362_Type
            {
            };

            [[maybe_unused]] loop_v362_Type loop_v362;
            for (std::size_t v363 = 0; v363 < v361; ++v363)
            {
                const std::uint64_t v364 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v365 = (v364 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v366 = (v364 ^ v365);
                const std::uint64_t v367 = (v366 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v368 = (v367 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v369 = (v367 ^ v368);
                const std::uint64_t v370 = (v369 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v371 = (v370 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v372 = (v370 ^ v371);
                const std::uint64_t v373 = (v372 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v374 = static_cast<double>(v373);
                const double v375 = (v374 + 0x10000000000000p-53);
                const double v376 = (v375 / 0x10000000000000p0);
                state.m_seed = v364;
                const float v377 = static_cast<float>(v376);
                state.m_shape[v363] = v377;
            }

            const double v378 = 0.0;
            const size_t v379 = 0;
            const size_t v380 = 0;
            state.m_roundSamples = v378;
            state.m_initialFrameStart = v379;
            state.m_initialPosition = v380;
            const size_t v381 = input.m_count;
            struct loop_v382_Type
            {
            };

            [[maybe_unused]] loop_v382_Type loop_v382;
            for (std::size_t v383 = 0; v383 < v381; ++v383)
            {
                const double v384 = (1.0 / state.m_waitingIncrement[v383]);
                const double v385 = std::ceil(v384);
                const double v386 = (1.0 / state.m_movingIncrement[v383]);
                const double v387 = std::ceil(v386);
                const double v388 = (v385 + v387);
                const double v389 = (v388 / 0x10000000000000p-47);
                const double v390 = std::ceil(v389);
                const double v391 = (v390 * 0x10000000000000p-47);
                const double v392 = (v391 - v385);
                const double v393 = (v392 * state.m_movingIncrement[v383]);
                const bool v394 = (v393 < 1.0);
                double v396;
                if (v394)
                {
                    const double v395 = (v391 + 0x10000000000000p-47);
                    v396 = v395;
                }
                else
                {
                    v396 = v391;
                }

                const double v397 = (v396 - 0x10000000000000p-47);
                const double v398 = (v397 - v385);
                const double v399 = (v398 * state.m_movingIncrement[v383]);
                const bool v400 = (1.0 <= v399);
                double v402;
                if (v400)
                {
                    const double v401 = (v396 - 0x10000000000000p-47);
                    v402 = v401;
                }
                else
                {
                    v402 = v396;
                }

                const bool v403 = (state.m_roundSamples < v402);
                double v404;
                if (v403)
                {
                    v404 = v402;
                }
                else
                {
                    v404 = state.m_roundSamples;
                }

                state.m_waitingSamples[v383] = v385;
                state.m_laneEndSamples[v383] = v402;
                state.m_roundSamples = v404;
            }

            const bool v405 = (input.m_initial == true);
            if (v405)
            {
                const std::uint64_t v406 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v407 = (v406 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v408 = (v406 ^ v407);
                const std::uint64_t v409 = (v408 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v410 = (v409 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v411 = (v409 ^ v410);
                const std::uint64_t v412 = (v411 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v413 = (v412 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v414 = (v412 ^ v413);
                const std::uint64_t v415 = (v414 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v416 = static_cast<double>(v415);
                const double v417 = (v416 + 0x10000000000000p-53);
                const double v418 = (v417 / 0x10000000000000p0);
                state.m_seed = v406;
                const double v419 = (v418 * state.m_roundSamples);
                const double v420 = std::floor(v419);
                const double v421 = (state.m_roundSamples - 1.0);
                const bool v422 = (v420 < v421);
                double v426;
                if (v422)
                {
                    const double v423 = (v418 * state.m_roundSamples);
                    const double v424 = std::floor(v423);
                    v426 = v424;
                }
                else
                {
                    const double v425 = (state.m_roundSamples - 1.0);
                    v426 = v425;
                }

                const double v427 = (v426 / 0x10000000000000p-47);
                const double v428 = std::floor(v427);
                const double v429 = (v428 * 0x10000000000000p-47);
                const double v430 = (v426 - v429);
                const std::int64_t v431 = CodegenInteger::FromFloat(v429);
                const size_t v432 = CodegenInteger::ToIndex(v431);
                const std::int64_t v433 = CodegenInteger::FromFloat(v430);
                const size_t v434 = CodegenInteger::ToIndex(v433);
                const bool v435 = (v432 < 9007199254740961);
                size_t v439;
                size_t v440;
                if (v435)
                {
                    const bool v436 = (v434 < 32);
                    size_t v437;
                    size_t v438;
                    if (v436)
                    {
                        v437 = v432;
                        v438 = v434;
                    }
                    else
                    {
                        v437 = 0;
                        v438 = 0;
                    }

                    v439 = v437;
                    v440 = v438;
                }
                else
                {
                    v439 = 0;
                    v440 = 0;
                }

                state.m_initialFrameStart = v439;
                state.m_initialPosition = v440;
            }
            else
            {
            }

        }
        else
        {
            const std::array<float, 4> v441 = state.m_target;
            state.m_source = v441;
            const bool v442 = (0.0 < input.m_parameters.m_waiting.m_sigmaSeconds);
            double v443;
            if (v442)
            {
                v443 = input.m_parameters.m_waiting.m_sigmaSeconds;
            }
            else
            {
                v443 = 0.0;
            }

            const bool v444 = (v443 == 0.0);
            const bool v445 = (v444 == true);
            double v483;
            std::uint64_t v484;
            if (v445)
            {
                v483 = input.m_parameters.m_waiting.m_muSeconds;
                v484 = state.m_seed;
            }
            else
            {
                const std::uint64_t v446 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v447 = (v446 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v448 = (v446 ^ v447);
                const std::uint64_t v449 = (v448 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v450 = (v449 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v451 = (v449 ^ v450);
                const std::uint64_t v452 = (v451 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v453 = (v452 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v454 = (v452 ^ v453);
                const std::uint64_t v455 = (v454 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v456 = static_cast<double>(v455);
                const double v457 = (v456 + 0x10000000000000p-53);
                const double v458 = (v457 / 0x10000000000000p0);
                const std::uint64_t v459 = (v446 + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v460 = (v459 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v461 = (v459 ^ v460);
                const std::uint64_t v462 = (v461 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v463 = (v462 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v464 = (v462 ^ v463);
                const std::uint64_t v465 = (v464 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v466 = (v465 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v467 = (v465 ^ v466);
                const std::uint64_t v468 = (v467 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v469 = static_cast<double>(v468);
                const double v470 = (v469 + 0x10000000000000p-53);
                const double v471 = (v470 / 0x10000000000000p0);
                const bool v472 = (0.0 < input.m_parameters.m_waiting.m_sigmaSeconds);
                double v473;
                if (v472)
                {
                    v473 = input.m_parameters.m_waiting.m_sigmaSeconds;
                }
                else
                {
                    v473 = 0.0;
                }

                const double v474 = (-0x10000000000000p-51);
                const double v475 = std::log(v458);
                const double v476 = (v474 * v475);
                const double v477 = std::sqrt(v476);
                const double v478 = (v473 * v477);
                const double v479 = (0x1921fb54442d18p-50 * v471);
                const double v480 = std::cos(v479);
                const double v481 = (v478 * v480);
                const double v482 = (input.m_parameters.m_waiting.m_muSeconds + v481);
                v483 = v482;
                v484 = v459;
            }

            state.m_seed = v484;
            const double v485 = (1.0 / input.m_sampleRate);
            const bool v486 = (v483 < 0.0);
            double v488;
            if (v486)
            {
                const double v487 = (-v483);
                v488 = v487;
            }
            else
            {
                v488 = v483;
            }

            const bool v489 = (v485 < v488);
            double v494;
            if (v489)
            {
                const bool v490 = (v483 < 0.0);
                double v492;
                if (v490)
                {
                    const double v491 = (-v483);
                    v492 = v491;
                }
                else
                {
                    v492 = v483;
                }

                v494 = v492;
            }
            else
            {
                const double v493 = (1.0 / input.m_sampleRate);
                v494 = v493;
            }

            const double v495 = (1.0 / v494);
            const double v496 = (input.m_sampleRate * 0x1c200000000000p-41);
            const double v497 = (1.0 / v496);
            const size_t v498 = input.m_count;
            struct loop_v499_Type
            {
            };

            [[maybe_unused]] loop_v499_Type loop_v499;
            for (std::size_t v500 = 0; v500 < v498; ++v500)
            {
                const bool v501 = (0.0 < input.m_parameters.m_waiting.m_internalSigmaHz);
                double v502;
                if (v501)
                {
                    v502 = input.m_parameters.m_waiting.m_internalSigmaHz;
                }
                else
                {
                    v502 = 0.0;
                }

                const bool v503 = (v502 == 0.0);
                const bool v504 = (v503 == true);
                double v542;
                std::uint64_t v543;
                if (v504)
                {
                    v542 = v495;
                    v543 = state.m_seed;
                }
                else
                {
                    const std::uint64_t v505 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v506 = (v505 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v507 = (v505 ^ v506);
                    const std::uint64_t v508 = (v507 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v509 = (v508 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v510 = (v508 ^ v509);
                    const std::uint64_t v511 = (v510 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v512 = (v511 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v513 = (v511 ^ v512);
                    const std::uint64_t v514 = (v513 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v515 = static_cast<double>(v514);
                    const double v516 = (v515 + 0x10000000000000p-53);
                    const double v517 = (v516 / 0x10000000000000p0);
                    const std::uint64_t v518 = (v505 + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v519 = (v518 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v520 = (v518 ^ v519);
                    const std::uint64_t v521 = (v520 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v522 = (v521 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v523 = (v521 ^ v522);
                    const std::uint64_t v524 = (v523 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v525 = (v524 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v526 = (v524 ^ v525);
                    const std::uint64_t v527 = (v526 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v528 = static_cast<double>(v527);
                    const double v529 = (v528 + 0x10000000000000p-53);
                    const double v530 = (v529 / 0x10000000000000p0);
                    const bool v531 = (0.0 < input.m_parameters.m_waiting.m_internalSigmaHz);
                    double v532;
                    if (v531)
                    {
                        v532 = input.m_parameters.m_waiting.m_internalSigmaHz;
                    }
                    else
                    {
                        v532 = 0.0;
                    }

                    const double v533 = (-0x10000000000000p-51);
                    const double v534 = std::log(v517);
                    const double v535 = (v533 * v534);
                    const double v536 = std::sqrt(v535);
                    const double v537 = (v532 * v536);
                    const double v538 = (0x1921fb54442d18p-50 * v530);
                    const double v539 = std::cos(v538);
                    const double v540 = (v537 * v539);
                    const double v541 = (v495 + v540);
                    v542 = v541;
                    v543 = v518;
                }

                state.m_seed = v543;
                const bool v544 = (v542 < 0.0);
                double v546;
                if (v544)
                {
                    const double v545 = (-v542);
                    v546 = v545;
                }
                else
                {
                    v546 = v542;
                }

                const double v547 = (v546 / input.m_sampleRate);
                const bool v548 = (v497 < v547);
                double v553;
                if (v548)
                {
                    const bool v549 = (v542 < 0.0);
                    double v551;
                    if (v549)
                    {
                        const double v550 = (-v542);
                        v551 = v550;
                    }
                    else
                    {
                        v551 = v542;
                    }

                    const double v552 = (v551 / input.m_sampleRate);
                    v553 = v552;
                }
                else
                {
                    v553 = v497;
                }

                state.m_waitingIncrement[v500] = v553;
            }

            const bool v554 = (0.0 < input.m_parameters.m_moving.m_sigmaSeconds);
            double v555;
            if (v554)
            {
                v555 = input.m_parameters.m_moving.m_sigmaSeconds;
            }
            else
            {
                v555 = 0.0;
            }

            const bool v556 = (v555 == 0.0);
            const bool v557 = (v556 == true);
            double v595;
            std::uint64_t v596;
            if (v557)
            {
                v595 = input.m_parameters.m_moving.m_muSeconds;
                v596 = state.m_seed;
            }
            else
            {
                const std::uint64_t v558 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v559 = (v558 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v560 = (v558 ^ v559);
                const std::uint64_t v561 = (v560 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v562 = (v561 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v563 = (v561 ^ v562);
                const std::uint64_t v564 = (v563 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v565 = (v564 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v566 = (v564 ^ v565);
                const std::uint64_t v567 = (v566 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v568 = static_cast<double>(v567);
                const double v569 = (v568 + 0x10000000000000p-53);
                const double v570 = (v569 / 0x10000000000000p0);
                const std::uint64_t v571 = (v558 + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v572 = (v571 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v573 = (v571 ^ v572);
                const std::uint64_t v574 = (v573 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v575 = (v574 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v576 = (v574 ^ v575);
                const std::uint64_t v577 = (v576 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v578 = (v577 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v579 = (v577 ^ v578);
                const std::uint64_t v580 = (v579 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v581 = static_cast<double>(v580);
                const double v582 = (v581 + 0x10000000000000p-53);
                const double v583 = (v582 / 0x10000000000000p0);
                const bool v584 = (0.0 < input.m_parameters.m_moving.m_sigmaSeconds);
                double v585;
                if (v584)
                {
                    v585 = input.m_parameters.m_moving.m_sigmaSeconds;
                }
                else
                {
                    v585 = 0.0;
                }

                const double v586 = (-0x10000000000000p-51);
                const double v587 = std::log(v570);
                const double v588 = (v586 * v587);
                const double v589 = std::sqrt(v588);
                const double v590 = (v585 * v589);
                const double v591 = (0x1921fb54442d18p-50 * v583);
                const double v592 = std::cos(v591);
                const double v593 = (v590 * v592);
                const double v594 = (input.m_parameters.m_moving.m_muSeconds + v593);
                v595 = v594;
                v596 = v571;
            }

            state.m_seed = v596;
            const double v597 = (1.0 / input.m_sampleRate);
            const bool v598 = (v595 < 0.0);
            double v600;
            if (v598)
            {
                const double v599 = (-v595);
                v600 = v599;
            }
            else
            {
                v600 = v595;
            }

            const bool v601 = (v597 < v600);
            double v606;
            if (v601)
            {
                const bool v602 = (v595 < 0.0);
                double v604;
                if (v602)
                {
                    const double v603 = (-v595);
                    v604 = v603;
                }
                else
                {
                    v604 = v595;
                }

                v606 = v604;
            }
            else
            {
                const double v605 = (1.0 / input.m_sampleRate);
                v606 = v605;
            }

            const double v607 = (1.0 / v606);
            const double v608 = (input.m_sampleRate * 0x1c200000000000p-41);
            const double v609 = (1.0 / v608);
            const size_t v610 = input.m_count;
            struct loop_v611_Type
            {
            };

            [[maybe_unused]] loop_v611_Type loop_v611;
            for (std::size_t v612 = 0; v612 < v610; ++v612)
            {
                const bool v613 = (0.0 < input.m_parameters.m_moving.m_internalSigmaHz);
                double v614;
                if (v613)
                {
                    v614 = input.m_parameters.m_moving.m_internalSigmaHz;
                }
                else
                {
                    v614 = 0.0;
                }

                const bool v615 = (v614 == 0.0);
                const bool v616 = (v615 == true);
                double v654;
                std::uint64_t v655;
                if (v616)
                {
                    v654 = v607;
                    v655 = state.m_seed;
                }
                else
                {
                    const std::uint64_t v617 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v618 = (v617 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v619 = (v617 ^ v618);
                    const std::uint64_t v620 = (v619 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v621 = (v620 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v622 = (v620 ^ v621);
                    const std::uint64_t v623 = (v622 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v624 = (v623 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v625 = (v623 ^ v624);
                    const std::uint64_t v626 = (v625 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v627 = static_cast<double>(v626);
                    const double v628 = (v627 + 0x10000000000000p-53);
                    const double v629 = (v628 / 0x10000000000000p0);
                    const std::uint64_t v630 = (v617 + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v631 = (v630 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v632 = (v630 ^ v631);
                    const std::uint64_t v633 = (v632 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v634 = (v633 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v635 = (v633 ^ v634);
                    const std::uint64_t v636 = (v635 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v637 = (v636 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v638 = (v636 ^ v637);
                    const std::uint64_t v639 = (v638 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v640 = static_cast<double>(v639);
                    const double v641 = (v640 + 0x10000000000000p-53);
                    const double v642 = (v641 / 0x10000000000000p0);
                    const bool v643 = (0.0 < input.m_parameters.m_moving.m_internalSigmaHz);
                    double v644;
                    if (v643)
                    {
                        v644 = input.m_parameters.m_moving.m_internalSigmaHz;
                    }
                    else
                    {
                        v644 = 0.0;
                    }

                    const double v645 = (-0x10000000000000p-51);
                    const double v646 = std::log(v629);
                    const double v647 = (v645 * v646);
                    const double v648 = std::sqrt(v647);
                    const double v649 = (v644 * v648);
                    const double v650 = (0x1921fb54442d18p-50 * v642);
                    const double v651 = std::cos(v650);
                    const double v652 = (v649 * v651);
                    const double v653 = (v607 + v652);
                    v654 = v653;
                    v655 = v630;
                }

                state.m_seed = v655;
                const bool v656 = (v654 < 0.0);
                double v658;
                if (v656)
                {
                    const double v657 = (-v654);
                    v658 = v657;
                }
                else
                {
                    v658 = v654;
                }

                const double v659 = (v658 / input.m_sampleRate);
                const bool v660 = (v609 < v659);
                double v665;
                if (v660)
                {
                    const bool v661 = (v654 < 0.0);
                    double v663;
                    if (v661)
                    {
                        const double v662 = (-v654);
                        v663 = v662;
                    }
                    else
                    {
                        v663 = v654;
                    }

                    const double v664 = (v663 / input.m_sampleRate);
                    v665 = v664;
                }
                else
                {
                    v665 = v609;
                }

                state.m_movingIncrement[v612] = v665;
            }

            const std::uint64_t v666 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
            const std::uint64_t v667 = (v666 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
            const std::uint64_t v668 = (v666 ^ v667);
            const std::uint64_t v669 = (v668 * static_cast<std::uint64_t>(13787848793156543929ULL));
            const std::uint64_t v670 = (v669 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
            const std::uint64_t v671 = (v669 ^ v670);
            const std::uint64_t v672 = (v671 * static_cast<std::uint64_t>(10723151780598845931ULL));
            const std::uint64_t v673 = (v672 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
            const std::uint64_t v674 = (v672 ^ v673);
            const std::uint64_t v675 = (v674 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
            const double v676 = static_cast<double>(v675);
            const double v677 = (v676 + 0x10000000000000p-53);
            const double v678 = (v677 / 0x10000000000000p0);
            state.m_seed = v666;
            const size_t v679 = input.m_count;
            struct loop_v680_Type
            {
            };

            [[maybe_unused]] loop_v680_Type loop_v680;
            for (std::size_t v681 = 0; v681 < v679; ++v681)
            {
                const double v682 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                const bool v683 = (0.0 < v682);
                double v685;
                if (v683)
                {
                    const double v684 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                    v685 = v684;
                }
                else
                {
                    v685 = 0.0;
                }

                const bool v686 = (v685 == 0.0);
                const bool v687 = (v686 == true);
                double v727;
                std::uint64_t v728;
                if (v687)
                {
                    v727 = v678;
                    v728 = state.m_seed;
                }
                else
                {
                    const std::uint64_t v688 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v689 = (v688 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v690 = (v688 ^ v689);
                    const std::uint64_t v691 = (v690 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v692 = (v691 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v693 = (v691 ^ v692);
                    const std::uint64_t v694 = (v693 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v695 = (v694 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v696 = (v694 ^ v695);
                    const std::uint64_t v697 = (v696 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v698 = static_cast<double>(v697);
                    const double v699 = (v698 + 0x10000000000000p-53);
                    const double v700 = (v699 / 0x10000000000000p0);
                    const std::uint64_t v701 = (v688 + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v702 = (v701 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v703 = (v701 ^ v702);
                    const std::uint64_t v704 = (v703 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v705 = (v704 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v706 = (v704 ^ v705);
                    const std::uint64_t v707 = (v706 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v708 = (v707 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v709 = (v707 ^ v708);
                    const std::uint64_t v710 = (v709 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v711 = static_cast<double>(v710);
                    const double v712 = (v711 + 0x10000000000000p-53);
                    const double v713 = (v712 / 0x10000000000000p0);
                    const double v714 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                    const bool v715 = (0.0 < v714);
                    double v717;
                    if (v715)
                    {
                        const double v716 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                        v717 = v716;
                    }
                    else
                    {
                        v717 = 0.0;
                    }

                    const double v718 = (-0x10000000000000p-51);
                    const double v719 = std::log(v700);
                    const double v720 = (v718 * v719);
                    const double v721 = std::sqrt(v720);
                    const double v722 = (v717 * v721);
                    const double v723 = (0x1921fb54442d18p-50 * v713);
                    const double v724 = std::cos(v723);
                    const double v725 = (v722 * v724);
                    const double v726 = (v678 + v725);
                    v727 = v726;
                    v728 = v701;
                }

                state.m_seed = v728;
                const bool v729 = (v727 < 0.0);
                double v732;
                if (v729)
                {
                    v732 = 0.0;
                }
                else
                {
                    const bool v730 = (1.0 < v727);
                    double v731;
                    if (v730)
                    {
                        v731 = 1.0;
                    }
                    else
                    {
                        v731 = v727;
                    }

                    v732 = v731;
                }

                const float v733 = static_cast<float>(v732);
                state.m_target[v681] = v733;
            }

            const size_t v734 = input.m_count;
            struct loop_v735_Type
            {
            };

            [[maybe_unused]] loop_v735_Type loop_v735;
            for (std::size_t v736 = 0; v736 < v734; ++v736)
            {
                const std::uint64_t v737 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v738 = (v737 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v739 = (v737 ^ v738);
                const std::uint64_t v740 = (v739 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v741 = (v740 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v742 = (v740 ^ v741);
                const std::uint64_t v743 = (v742 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v744 = (v743 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v745 = (v743 ^ v744);
                const std::uint64_t v746 = (v745 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v747 = static_cast<double>(v746);
                const double v748 = (v747 + 0x10000000000000p-53);
                const double v749 = (v748 / 0x10000000000000p0);
                state.m_seed = v737;
                const float v750 = static_cast<float>(v749);
                state.m_shape[v736] = v750;
            }

            const double v751 = 0.0;
            const size_t v752 = 0;
            const size_t v753 = 0;
            state.m_roundSamples = v751;
            state.m_initialFrameStart = v752;
            state.m_initialPosition = v753;
            const size_t v754 = input.m_count;
            struct loop_v755_Type
            {
            };

            [[maybe_unused]] loop_v755_Type loop_v755;
            for (std::size_t v756 = 0; v756 < v754; ++v756)
            {
                const double v757 = (1.0 / state.m_waitingIncrement[v756]);
                const double v758 = std::ceil(v757);
                const double v759 = (1.0 / state.m_movingIncrement[v756]);
                const double v760 = std::ceil(v759);
                const double v761 = (v758 + v760);
                const double v762 = (v761 / 0x10000000000000p-47);
                const double v763 = std::ceil(v762);
                const double v764 = (v763 * 0x10000000000000p-47);
                const double v765 = (v764 - v758);
                const double v766 = (v765 * state.m_movingIncrement[v756]);
                const bool v767 = (v766 < 1.0);
                double v769;
                if (v767)
                {
                    const double v768 = (v764 + 0x10000000000000p-47);
                    v769 = v768;
                }
                else
                {
                    v769 = v764;
                }

                const double v770 = (v769 - 0x10000000000000p-47);
                const double v771 = (v770 - v758);
                const double v772 = (v771 * state.m_movingIncrement[v756]);
                const bool v773 = (1.0 <= v772);
                double v775;
                if (v773)
                {
                    const double v774 = (v769 - 0x10000000000000p-47);
                    v775 = v774;
                }
                else
                {
                    v775 = v769;
                }

                const bool v776 = (state.m_roundSamples < v775);
                double v777;
                if (v776)
                {
                    v777 = v775;
                }
                else
                {
                    v777 = state.m_roundSamples;
                }

                state.m_waitingSamples[v756] = v758;
                state.m_laneEndSamples[v756] = v775;
                state.m_roundSamples = v777;
            }

            const bool v778 = (input.m_initial == true);
            if (v778)
            {
                const std::uint64_t v779 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v780 = (v779 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v781 = (v779 ^ v780);
                const std::uint64_t v782 = (v781 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v783 = (v782 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v784 = (v782 ^ v783);
                const std::uint64_t v785 = (v784 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v786 = (v785 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v787 = (v785 ^ v786);
                const std::uint64_t v788 = (v787 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v789 = static_cast<double>(v788);
                const double v790 = (v789 + 0x10000000000000p-53);
                const double v791 = (v790 / 0x10000000000000p0);
                state.m_seed = v779;
                const double v792 = (v791 * state.m_roundSamples);
                const double v793 = std::floor(v792);
                const double v794 = (state.m_roundSamples - 1.0);
                const bool v795 = (v793 < v794);
                double v799;
                if (v795)
                {
                    const double v796 = (v791 * state.m_roundSamples);
                    const double v797 = std::floor(v796);
                    v799 = v797;
                }
                else
                {
                    const double v798 = (state.m_roundSamples - 1.0);
                    v799 = v798;
                }

                const double v800 = (v799 / 0x10000000000000p-47);
                const double v801 = std::floor(v800);
                const double v802 = (v801 * 0x10000000000000p-47);
                const double v803 = (v799 - v802);
                const std::int64_t v804 = CodegenInteger::FromFloat(v802);
                const size_t v805 = CodegenInteger::ToIndex(v804);
                const std::int64_t v806 = CodegenInteger::FromFloat(v803);
                const size_t v807 = CodegenInteger::ToIndex(v806);
                const bool v808 = (v805 < 9007199254740961);
                size_t v812;
                size_t v813;
                if (v808)
                {
                    const bool v809 = (v807 < 32);
                    size_t v810;
                    size_t v811;
                    if (v809)
                    {
                        v810 = v805;
                        v811 = v807;
                    }
                    else
                    {
                        v810 = 0;
                        v811 = 0;
                    }

                    v812 = v810;
                    v813 = v811;
                }
                else
                {
                    v812 = 0;
                    v813 = 0;
                }

                state.m_initialFrameStart = v812;
                state.m_initialPosition = v813;
            }
            else
            {
            }

        }

    }

};
