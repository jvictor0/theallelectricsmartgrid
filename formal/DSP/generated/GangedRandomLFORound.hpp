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

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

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
                const std::int64_t v431 = CodegenInteger::SaturatingFromFloat(v429);
                const bool v432 = (static_cast<std::int64_t>(0LL) <= v431);
                size_t v435;
                if (v432)
                {
                    const std::int64_t v433 = CodegenInteger::SaturatingFromFloat(v429);
                    const size_t v434 = static_cast<size_t>(v433);
                    v435 = v434;
                }
                else
                {
                    v435 = 0;
                }

                const std::int64_t v436 = CodegenInteger::SaturatingFromFloat(v430);
                const bool v437 = (static_cast<std::int64_t>(0LL) <= v436);
                size_t v440;
                if (v437)
                {
                    const std::int64_t v438 = CodegenInteger::SaturatingFromFloat(v430);
                    const size_t v439 = static_cast<size_t>(v438);
                    v440 = v439;
                }
                else
                {
                    v440 = 0;
                }

                const bool v441 = (v435 < 9007199254740961);
                size_t v445;
                size_t v446;
                if (v441)
                {
                    const bool v442 = (v440 < 32);
                    size_t v443;
                    size_t v444;
                    if (v442)
                    {
                        v443 = v435;
                        v444 = v440;
                    }
                    else
                    {
                        v443 = 0;
                        v444 = 0;
                    }

                    v445 = v443;
                    v446 = v444;
                }
                else
                {
                    v445 = 0;
                    v446 = 0;
                }

                state.m_initialFrameStart = v445;
                state.m_initialPosition = v446;
            }
            else
            {
            }

        }
        else
        {
            const std::array<float, 4> v447 = state.m_target;
            state.m_source = v447;
            const bool v448 = (0.0 < input.m_parameters.m_waiting.m_sigmaSeconds);
            double v449;
            if (v448)
            {
                v449 = input.m_parameters.m_waiting.m_sigmaSeconds;
            }
            else
            {
                v449 = 0.0;
            }

            const bool v450 = (v449 == 0.0);
            const bool v451 = (v450 == true);
            double v489;
            std::uint64_t v490;
            if (v451)
            {
                v489 = input.m_parameters.m_waiting.m_muSeconds;
                v490 = state.m_seed;
            }
            else
            {
                const std::uint64_t v452 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v453 = (v452 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v454 = (v452 ^ v453);
                const std::uint64_t v455 = (v454 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v456 = (v455 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v457 = (v455 ^ v456);
                const std::uint64_t v458 = (v457 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v459 = (v458 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v460 = (v458 ^ v459);
                const std::uint64_t v461 = (v460 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v462 = static_cast<double>(v461);
                const double v463 = (v462 + 0x10000000000000p-53);
                const double v464 = (v463 / 0x10000000000000p0);
                const std::uint64_t v465 = (v452 + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v466 = (v465 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v467 = (v465 ^ v466);
                const std::uint64_t v468 = (v467 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v469 = (v468 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v470 = (v468 ^ v469);
                const std::uint64_t v471 = (v470 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v472 = (v471 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v473 = (v471 ^ v472);
                const std::uint64_t v474 = (v473 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v475 = static_cast<double>(v474);
                const double v476 = (v475 + 0x10000000000000p-53);
                const double v477 = (v476 / 0x10000000000000p0);
                const bool v478 = (0.0 < input.m_parameters.m_waiting.m_sigmaSeconds);
                double v479;
                if (v478)
                {
                    v479 = input.m_parameters.m_waiting.m_sigmaSeconds;
                }
                else
                {
                    v479 = 0.0;
                }

                const double v480 = (-0x10000000000000p-51);
                const double v481 = std::log(v464);
                const double v482 = (v480 * v481);
                const double v483 = std::sqrt(v482);
                const double v484 = (v479 * v483);
                const double v485 = (0x1921fb54442d18p-50 * v477);
                const double v486 = std::cos(v485);
                const double v487 = (v484 * v486);
                const double v488 = (input.m_parameters.m_waiting.m_muSeconds + v487);
                v489 = v488;
                v490 = v465;
            }

            state.m_seed = v490;
            const double v491 = (1.0 / input.m_sampleRate);
            const bool v492 = (v489 < 0.0);
            double v494;
            if (v492)
            {
                const double v493 = (-v489);
                v494 = v493;
            }
            else
            {
                v494 = v489;
            }

            const bool v495 = (v491 < v494);
            double v500;
            if (v495)
            {
                const bool v496 = (v489 < 0.0);
                double v498;
                if (v496)
                {
                    const double v497 = (-v489);
                    v498 = v497;
                }
                else
                {
                    v498 = v489;
                }

                v500 = v498;
            }
            else
            {
                const double v499 = (1.0 / input.m_sampleRate);
                v500 = v499;
            }

            const double v501 = (1.0 / v500);
            const double v502 = (input.m_sampleRate * 0x1c200000000000p-41);
            const double v503 = (1.0 / v502);
            const size_t v504 = input.m_count;
            struct loop_v505_Type
            {
            };

            [[maybe_unused]] loop_v505_Type loop_v505;
            for (std::size_t v506 = 0; v506 < v504; ++v506)
            {
                const bool v507 = (0.0 < input.m_parameters.m_waiting.m_internalSigmaHz);
                double v508;
                if (v507)
                {
                    v508 = input.m_parameters.m_waiting.m_internalSigmaHz;
                }
                else
                {
                    v508 = 0.0;
                }

                const bool v509 = (v508 == 0.0);
                const bool v510 = (v509 == true);
                double v548;
                std::uint64_t v549;
                if (v510)
                {
                    v548 = v501;
                    v549 = state.m_seed;
                }
                else
                {
                    const std::uint64_t v511 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v512 = (v511 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v513 = (v511 ^ v512);
                    const std::uint64_t v514 = (v513 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v515 = (v514 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v516 = (v514 ^ v515);
                    const std::uint64_t v517 = (v516 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v518 = (v517 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v519 = (v517 ^ v518);
                    const std::uint64_t v520 = (v519 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v521 = static_cast<double>(v520);
                    const double v522 = (v521 + 0x10000000000000p-53);
                    const double v523 = (v522 / 0x10000000000000p0);
                    const std::uint64_t v524 = (v511 + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v525 = (v524 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v526 = (v524 ^ v525);
                    const std::uint64_t v527 = (v526 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v528 = (v527 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v529 = (v527 ^ v528);
                    const std::uint64_t v530 = (v529 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v531 = (v530 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v532 = (v530 ^ v531);
                    const std::uint64_t v533 = (v532 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v534 = static_cast<double>(v533);
                    const double v535 = (v534 + 0x10000000000000p-53);
                    const double v536 = (v535 / 0x10000000000000p0);
                    const bool v537 = (0.0 < input.m_parameters.m_waiting.m_internalSigmaHz);
                    double v538;
                    if (v537)
                    {
                        v538 = input.m_parameters.m_waiting.m_internalSigmaHz;
                    }
                    else
                    {
                        v538 = 0.0;
                    }

                    const double v539 = (-0x10000000000000p-51);
                    const double v540 = std::log(v523);
                    const double v541 = (v539 * v540);
                    const double v542 = std::sqrt(v541);
                    const double v543 = (v538 * v542);
                    const double v544 = (0x1921fb54442d18p-50 * v536);
                    const double v545 = std::cos(v544);
                    const double v546 = (v543 * v545);
                    const double v547 = (v501 + v546);
                    v548 = v547;
                    v549 = v524;
                }

                state.m_seed = v549;
                const bool v550 = (v548 < 0.0);
                double v552;
                if (v550)
                {
                    const double v551 = (-v548);
                    v552 = v551;
                }
                else
                {
                    v552 = v548;
                }

                const double v553 = (v552 / input.m_sampleRate);
                const bool v554 = (v503 < v553);
                double v559;
                if (v554)
                {
                    const bool v555 = (v548 < 0.0);
                    double v557;
                    if (v555)
                    {
                        const double v556 = (-v548);
                        v557 = v556;
                    }
                    else
                    {
                        v557 = v548;
                    }

                    const double v558 = (v557 / input.m_sampleRate);
                    v559 = v558;
                }
                else
                {
                    v559 = v503;
                }

                state.m_waitingIncrement[v506] = v559;
            }

            const bool v560 = (0.0 < input.m_parameters.m_moving.m_sigmaSeconds);
            double v561;
            if (v560)
            {
                v561 = input.m_parameters.m_moving.m_sigmaSeconds;
            }
            else
            {
                v561 = 0.0;
            }

            const bool v562 = (v561 == 0.0);
            const bool v563 = (v562 == true);
            double v601;
            std::uint64_t v602;
            if (v563)
            {
                v601 = input.m_parameters.m_moving.m_muSeconds;
                v602 = state.m_seed;
            }
            else
            {
                const std::uint64_t v564 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v565 = (v564 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v566 = (v564 ^ v565);
                const std::uint64_t v567 = (v566 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v568 = (v567 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v569 = (v567 ^ v568);
                const std::uint64_t v570 = (v569 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v571 = (v570 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v572 = (v570 ^ v571);
                const std::uint64_t v573 = (v572 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v574 = static_cast<double>(v573);
                const double v575 = (v574 + 0x10000000000000p-53);
                const double v576 = (v575 / 0x10000000000000p0);
                const std::uint64_t v577 = (v564 + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v578 = (v577 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v579 = (v577 ^ v578);
                const std::uint64_t v580 = (v579 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v581 = (v580 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v582 = (v580 ^ v581);
                const std::uint64_t v583 = (v582 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v584 = (v583 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v585 = (v583 ^ v584);
                const std::uint64_t v586 = (v585 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v587 = static_cast<double>(v586);
                const double v588 = (v587 + 0x10000000000000p-53);
                const double v589 = (v588 / 0x10000000000000p0);
                const bool v590 = (0.0 < input.m_parameters.m_moving.m_sigmaSeconds);
                double v591;
                if (v590)
                {
                    v591 = input.m_parameters.m_moving.m_sigmaSeconds;
                }
                else
                {
                    v591 = 0.0;
                }

                const double v592 = (-0x10000000000000p-51);
                const double v593 = std::log(v576);
                const double v594 = (v592 * v593);
                const double v595 = std::sqrt(v594);
                const double v596 = (v591 * v595);
                const double v597 = (0x1921fb54442d18p-50 * v589);
                const double v598 = std::cos(v597);
                const double v599 = (v596 * v598);
                const double v600 = (input.m_parameters.m_moving.m_muSeconds + v599);
                v601 = v600;
                v602 = v577;
            }

            state.m_seed = v602;
            const double v603 = (1.0 / input.m_sampleRate);
            const bool v604 = (v601 < 0.0);
            double v606;
            if (v604)
            {
                const double v605 = (-v601);
                v606 = v605;
            }
            else
            {
                v606 = v601;
            }

            const bool v607 = (v603 < v606);
            double v612;
            if (v607)
            {
                const bool v608 = (v601 < 0.0);
                double v610;
                if (v608)
                {
                    const double v609 = (-v601);
                    v610 = v609;
                }
                else
                {
                    v610 = v601;
                }

                v612 = v610;
            }
            else
            {
                const double v611 = (1.0 / input.m_sampleRate);
                v612 = v611;
            }

            const double v613 = (1.0 / v612);
            const double v614 = (input.m_sampleRate * 0x1c200000000000p-41);
            const double v615 = (1.0 / v614);
            const size_t v616 = input.m_count;
            struct loop_v617_Type
            {
            };

            [[maybe_unused]] loop_v617_Type loop_v617;
            for (std::size_t v618 = 0; v618 < v616; ++v618)
            {
                const bool v619 = (0.0 < input.m_parameters.m_moving.m_internalSigmaHz);
                double v620;
                if (v619)
                {
                    v620 = input.m_parameters.m_moving.m_internalSigmaHz;
                }
                else
                {
                    v620 = 0.0;
                }

                const bool v621 = (v620 == 0.0);
                const bool v622 = (v621 == true);
                double v660;
                std::uint64_t v661;
                if (v622)
                {
                    v660 = v613;
                    v661 = state.m_seed;
                }
                else
                {
                    const std::uint64_t v623 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v624 = (v623 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v625 = (v623 ^ v624);
                    const std::uint64_t v626 = (v625 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v627 = (v626 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v628 = (v626 ^ v627);
                    const std::uint64_t v629 = (v628 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v630 = (v629 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v631 = (v629 ^ v630);
                    const std::uint64_t v632 = (v631 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v633 = static_cast<double>(v632);
                    const double v634 = (v633 + 0x10000000000000p-53);
                    const double v635 = (v634 / 0x10000000000000p0);
                    const std::uint64_t v636 = (v623 + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v637 = (v636 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v638 = (v636 ^ v637);
                    const std::uint64_t v639 = (v638 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v640 = (v639 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v641 = (v639 ^ v640);
                    const std::uint64_t v642 = (v641 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v643 = (v642 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v644 = (v642 ^ v643);
                    const std::uint64_t v645 = (v644 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v646 = static_cast<double>(v645);
                    const double v647 = (v646 + 0x10000000000000p-53);
                    const double v648 = (v647 / 0x10000000000000p0);
                    const bool v649 = (0.0 < input.m_parameters.m_moving.m_internalSigmaHz);
                    double v650;
                    if (v649)
                    {
                        v650 = input.m_parameters.m_moving.m_internalSigmaHz;
                    }
                    else
                    {
                        v650 = 0.0;
                    }

                    const double v651 = (-0x10000000000000p-51);
                    const double v652 = std::log(v635);
                    const double v653 = (v651 * v652);
                    const double v654 = std::sqrt(v653);
                    const double v655 = (v650 * v654);
                    const double v656 = (0x1921fb54442d18p-50 * v648);
                    const double v657 = std::cos(v656);
                    const double v658 = (v655 * v657);
                    const double v659 = (v613 + v658);
                    v660 = v659;
                    v661 = v636;
                }

                state.m_seed = v661;
                const bool v662 = (v660 < 0.0);
                double v664;
                if (v662)
                {
                    const double v663 = (-v660);
                    v664 = v663;
                }
                else
                {
                    v664 = v660;
                }

                const double v665 = (v664 / input.m_sampleRate);
                const bool v666 = (v615 < v665);
                double v671;
                if (v666)
                {
                    const bool v667 = (v660 < 0.0);
                    double v669;
                    if (v667)
                    {
                        const double v668 = (-v660);
                        v669 = v668;
                    }
                    else
                    {
                        v669 = v660;
                    }

                    const double v670 = (v669 / input.m_sampleRate);
                    v671 = v670;
                }
                else
                {
                    v671 = v615;
                }

                state.m_movingIncrement[v618] = v671;
            }

            const std::uint64_t v672 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
            const std::uint64_t v673 = (v672 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
            const std::uint64_t v674 = (v672 ^ v673);
            const std::uint64_t v675 = (v674 * static_cast<std::uint64_t>(13787848793156543929ULL));
            const std::uint64_t v676 = (v675 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
            const std::uint64_t v677 = (v675 ^ v676);
            const std::uint64_t v678 = (v677 * static_cast<std::uint64_t>(10723151780598845931ULL));
            const std::uint64_t v679 = (v678 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
            const std::uint64_t v680 = (v678 ^ v679);
            const std::uint64_t v681 = (v680 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
            const double v682 = static_cast<double>(v681);
            const double v683 = (v682 + 0x10000000000000p-53);
            const double v684 = (v683 / 0x10000000000000p0);
            state.m_seed = v672;
            const size_t v685 = input.m_count;
            struct loop_v686_Type
            {
            };

            [[maybe_unused]] loop_v686_Type loop_v686;
            for (std::size_t v687 = 0; v687 < v685; ++v687)
            {
                const double v688 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                const bool v689 = (0.0 < v688);
                double v691;
                if (v689)
                {
                    const double v690 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                    v691 = v690;
                }
                else
                {
                    v691 = 0.0;
                }

                const bool v692 = (v691 == 0.0);
                const bool v693 = (v692 == true);
                double v733;
                std::uint64_t v734;
                if (v693)
                {
                    v733 = v684;
                    v734 = state.m_seed;
                }
                else
                {
                    const std::uint64_t v694 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v695 = (v694 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v696 = (v694 ^ v695);
                    const std::uint64_t v697 = (v696 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v698 = (v697 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v699 = (v697 ^ v698);
                    const std::uint64_t v700 = (v699 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v701 = (v700 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v702 = (v700 ^ v701);
                    const std::uint64_t v703 = (v702 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v704 = static_cast<double>(v703);
                    const double v705 = (v704 + 0x10000000000000p-53);
                    const double v706 = (v705 / 0x10000000000000p0);
                    const std::uint64_t v707 = (v694 + static_cast<std::uint64_t>(11400714819323198485ULL));
                    const std::uint64_t v708 = (v707 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                    const std::uint64_t v709 = (v707 ^ v708);
                    const std::uint64_t v710 = (v709 * static_cast<std::uint64_t>(13787848793156543929ULL));
                    const std::uint64_t v711 = (v710 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                    const std::uint64_t v712 = (v710 ^ v711);
                    const std::uint64_t v713 = (v712 * static_cast<std::uint64_t>(10723151780598845931ULL));
                    const std::uint64_t v714 = (v713 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                    const std::uint64_t v715 = (v713 ^ v714);
                    const std::uint64_t v716 = (v715 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                    const double v717 = static_cast<double>(v716);
                    const double v718 = (v717 + 0x10000000000000p-53);
                    const double v719 = (v718 / 0x10000000000000p0);
                    const double v720 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                    const bool v721 = (0.0 < v720);
                    double v723;
                    if (v721)
                    {
                        const double v722 = static_cast<double>(input.m_parameters.m_targetInternalSigma);
                        v723 = v722;
                    }
                    else
                    {
                        v723 = 0.0;
                    }

                    const double v724 = (-0x10000000000000p-51);
                    const double v725 = std::log(v706);
                    const double v726 = (v724 * v725);
                    const double v727 = std::sqrt(v726);
                    const double v728 = (v723 * v727);
                    const double v729 = (0x1921fb54442d18p-50 * v719);
                    const double v730 = std::cos(v729);
                    const double v731 = (v728 * v730);
                    const double v732 = (v684 + v731);
                    v733 = v732;
                    v734 = v707;
                }

                state.m_seed = v734;
                const bool v735 = (v733 < 0.0);
                double v738;
                if (v735)
                {
                    v738 = 0.0;
                }
                else
                {
                    const bool v736 = (1.0 < v733);
                    double v737;
                    if (v736)
                    {
                        v737 = 1.0;
                    }
                    else
                    {
                        v737 = v733;
                    }

                    v738 = v737;
                }

                const float v739 = static_cast<float>(v738);
                state.m_target[v687] = v739;
            }

            const size_t v740 = input.m_count;
            struct loop_v741_Type
            {
            };

            [[maybe_unused]] loop_v741_Type loop_v741;
            for (std::size_t v742 = 0; v742 < v740; ++v742)
            {
                const std::uint64_t v743 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v744 = (v743 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v745 = (v743 ^ v744);
                const std::uint64_t v746 = (v745 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v747 = (v746 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v748 = (v746 ^ v747);
                const std::uint64_t v749 = (v748 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v750 = (v749 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v751 = (v749 ^ v750);
                const std::uint64_t v752 = (v751 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v753 = static_cast<double>(v752);
                const double v754 = (v753 + 0x10000000000000p-53);
                const double v755 = (v754 / 0x10000000000000p0);
                state.m_seed = v743;
                const float v756 = static_cast<float>(v755);
                state.m_shape[v742] = v756;
            }

            const double v757 = 0.0;
            const size_t v758 = 0;
            const size_t v759 = 0;
            state.m_roundSamples = v757;
            state.m_initialFrameStart = v758;
            state.m_initialPosition = v759;
            const size_t v760 = input.m_count;
            struct loop_v761_Type
            {
            };

            [[maybe_unused]] loop_v761_Type loop_v761;
            for (std::size_t v762 = 0; v762 < v760; ++v762)
            {
                const double v763 = (1.0 / state.m_waitingIncrement[v762]);
                const double v764 = std::ceil(v763);
                const double v765 = (1.0 / state.m_movingIncrement[v762]);
                const double v766 = std::ceil(v765);
                const double v767 = (v764 + v766);
                const double v768 = (v767 / 0x10000000000000p-47);
                const double v769 = std::ceil(v768);
                const double v770 = (v769 * 0x10000000000000p-47);
                const double v771 = (v770 - v764);
                const double v772 = (v771 * state.m_movingIncrement[v762]);
                const bool v773 = (v772 < 1.0);
                double v775;
                if (v773)
                {
                    const double v774 = (v770 + 0x10000000000000p-47);
                    v775 = v774;
                }
                else
                {
                    v775 = v770;
                }

                const double v776 = (v775 - 0x10000000000000p-47);
                const double v777 = (v776 - v764);
                const double v778 = (v777 * state.m_movingIncrement[v762]);
                const bool v779 = (1.0 <= v778);
                double v781;
                if (v779)
                {
                    const double v780 = (v775 - 0x10000000000000p-47);
                    v781 = v780;
                }
                else
                {
                    v781 = v775;
                }

                const bool v782 = (state.m_roundSamples < v781);
                double v783;
                if (v782)
                {
                    v783 = v781;
                }
                else
                {
                    v783 = state.m_roundSamples;
                }

                state.m_waitingSamples[v762] = v764;
                state.m_laneEndSamples[v762] = v781;
                state.m_roundSamples = v783;
            }

            const bool v784 = (input.m_initial == true);
            if (v784)
            {
                const std::uint64_t v785 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v786 = (v785 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v787 = (v785 ^ v786);
                const std::uint64_t v788 = (v787 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v789 = (v788 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v790 = (v788 ^ v789);
                const std::uint64_t v791 = (v790 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v792 = (v791 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v793 = (v791 ^ v792);
                const std::uint64_t v794 = (v793 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
                const double v795 = static_cast<double>(v794);
                const double v796 = (v795 + 0x10000000000000p-53);
                const double v797 = (v796 / 0x10000000000000p0);
                state.m_seed = v785;
                const double v798 = (v797 * state.m_roundSamples);
                const double v799 = std::floor(v798);
                const double v800 = (state.m_roundSamples - 1.0);
                const bool v801 = (v799 < v800);
                double v805;
                if (v801)
                {
                    const double v802 = (v797 * state.m_roundSamples);
                    const double v803 = std::floor(v802);
                    v805 = v803;
                }
                else
                {
                    const double v804 = (state.m_roundSamples - 1.0);
                    v805 = v804;
                }

                const double v806 = (v805 / 0x10000000000000p-47);
                const double v807 = std::floor(v806);
                const double v808 = (v807 * 0x10000000000000p-47);
                const double v809 = (v805 - v808);
                const std::int64_t v810 = CodegenInteger::SaturatingFromFloat(v808);
                const bool v811 = (static_cast<std::int64_t>(0LL) <= v810);
                size_t v814;
                if (v811)
                {
                    const std::int64_t v812 = CodegenInteger::SaturatingFromFloat(v808);
                    const size_t v813 = static_cast<size_t>(v812);
                    v814 = v813;
                }
                else
                {
                    v814 = 0;
                }

                const std::int64_t v815 = CodegenInteger::SaturatingFromFloat(v809);
                const bool v816 = (static_cast<std::int64_t>(0LL) <= v815);
                size_t v819;
                if (v816)
                {
                    const std::int64_t v817 = CodegenInteger::SaturatingFromFloat(v809);
                    const size_t v818 = static_cast<size_t>(v817);
                    v819 = v818;
                }
                else
                {
                    v819 = 0;
                }

                const bool v820 = (v814 < 9007199254740961);
                size_t v824;
                size_t v825;
                if (v820)
                {
                    const bool v821 = (v819 < 32);
                    size_t v822;
                    size_t v823;
                    if (v821)
                    {
                        v822 = v814;
                        v823 = v819;
                    }
                    else
                    {
                        v822 = 0;
                        v823 = 0;
                    }

                    v824 = v822;
                    v825 = v823;
                }
                else
                {
                    v824 = 0;
                    v825 = 0;
                }

                state.m_initialFrameStart = v824;
                state.m_initialPosition = v825;
            }
            else
            {
            }

        }

    }

};
