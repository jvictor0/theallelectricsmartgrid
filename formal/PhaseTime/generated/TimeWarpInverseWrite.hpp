#pragma once

// Generated from PhaseTime.InverseRuntime.writeFloat. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "AtomicStorage.hpp"
struct TimeWarpInverseWrite
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename State>
    static void Process(State& state, double input_m_phase, double input_m_time, double input_m_resolution, std::int64_t input_m_capacityMinusOne, double input_m_missing)
    {
        const bool v3 = state.m_writer.m_observations.m_present;
        const double v4 = state.m_writer.m_observations.m_value.m_current.m_phase;
        const double v5 = state.m_writer.m_observations.m_value.m_current.m_time;
        bool v11;
        double v12;
        double v13;
        if (v3)
        {
            v11 = true;
            v12 = v4;
            v13 = v5;
        }
        else
        {
            v11 = false;
            v12 = double{};
            v13 = double{};
        }

        const bool v14 = state.m_writer.m_window.m_present;
        const std::int64_t v15 = state.m_writer.m_window.m_value.m_highest;
        bool v25;
        std::int64_t v26;
        if (v14)
        {
            v25 = true;
            v26 = v15;
        }
        else
        {
            v25 = false;
            v26 = std::int64_t{};
        }

        double v27;
        double v28;
        if (v11)
        {
            v27 = v12;
            v28 = v13;
        }
        else
        {
            v27 = input_m_phase;
            v28 = input_m_time;
        }

        const double v29 = (v27 * input_m_resolution);
        const double v30 = (input_m_phase * input_m_resolution);
        const bool v31 = (v11 == true);
        double v32;
        double v33;
        if (v31)
        {
            v32 = v27;
            v33 = v28;
        }
        else
        {
            v32 = input_m_phase;
            v33 = input_m_time;
        }

        const bool v34 = true;
        const double v35 = input_m_phase;
        const double v36 = input_m_time;
        state.m_writer.m_observations.m_present = v34;
        state.m_writer.m_observations.m_value.m_current.m_phase = v35;
        state.m_writer.m_observations.m_value.m_current.m_time = v36;
        state.m_writer.m_observations.m_value.m_preceding.m_phase = v32;
        state.m_writer.m_observations.m_value.m_preceding.m_time = v33;
        const bool v37 = (v11 == true);
        if (v37)
        {
            const bool v38 = (v27 < input_m_phase);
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
            if (v40)
            {
                const bool v49 = state.m_writer.m_hasForward;
                const bool v52 = (v49 == true);
                if (v52)
                {
                    const bool v62 = state.m_writer.m_descending;
                    const bool v64 = (v62 == true);
                    if (v64)
                    {
                        const bool v65 = (v25 == true);
                        bool v77;
                        if (v65)
                        {
                            std::int64_t v66;
                            if (v25)
                            {
                                v66 = v26;
                            }
                            else
                            {
                                v66 = static_cast<std::int64_t>(0LL);
                            }

                            const std::int64_t v67 = (static_cast<std::int64_t>(v66) - static_cast<std::int64_t>(input_m_capacityMinusOne));
                            const double v68 = std::floor(v29);
                            const std::int64_t v69 = static_cast<std::int64_t>(v68);
                            const bool v70 = (v67 <= v69);
                            bool v76;
                            if (v70)
                            {
                                const double v71 = std::floor(v29);
                                const std::int64_t v72 = static_cast<std::int64_t>(v71);
                                std::int64_t v73;
                                if (v25)
                                {
                                    v73 = v26;
                                }
                                else
                                {
                                    v73 = static_cast<std::int64_t>(0LL);
                                }

                                const bool v74 = (v72 <= v73);
                                bool v75;
                                if (v74)
                                {
                                    v75 = true;
                                }
                                else
                                {
                                    v75 = false;
                                }

                                v76 = v75;
                            }
                            else
                            {
                                v76 = false;
                            }

                            v77 = v76;
                        }
                        else
                        {
                            v77 = false;
                        }

                        const double v78 = std::floor(v29);
                        const std::int64_t v79 = static_cast<std::int64_t>(v78);
                        const double v80 = static_cast<double>(v79);
                        const bool v81 = (v29 == v80);
                        const bool v82 = (v81 == true);
                        if (v82)
                        {
                        }
                        else
                        {
                            const std::uint64_t v83 = (state.m_payload.m_writerRevision + static_cast<std::uint64_t>(1ULL));
                            state.m_payload.m_writerRevision = v83;
                            state.m_payload.m_revision.store(v83);
                            const std::int64_t v84 = static_cast<std::int64_t>(State::x_capacity);
                            const double v85 = std::floor(v29);
                            const std::int64_t v86 = static_cast<std::int64_t>(v85);
                            const std::int64_t v87 = CodegenInteger::FloorMod(v86, v84);
                            const size_t v88 = static_cast<size_t>(v87);
                            [[maybe_unused]] const auto v89 = state.m_payload.m_base[v88].load();
                            const bool v90 = std::isfinite(v89);
                            const bool v91 = (v90 == true);
                            bool v92;
                            double v93;
                            if (v91)
                            {
                                v92 = true;
                                v93 = v89;
                            }
                            else
                            {
                                v92 = false;
                                v93 = double{};
                            }

                            [[maybe_unused]] const auto v94 = state.m_payload.m_seedPhase.load();
                            const bool v95 = std::isfinite(v94);
                            const bool v96 = (v95 == true);
                            bool v98;
                            double v99;
                            std::int64_t v100;
                            if (v96)
                            {
                                [[maybe_unused]] const auto v97 = state.m_payload.m_seedIndex.load();
                                v98 = true;
                                v99 = v94;
                                v100 = v97;
                            }
                            else
                            {
                                v98 = false;
                                v99 = double{};
                                v100 = std::int64_t{};
                            }

                            bool v107;
                            if (v98)
                            {
                                const double v101 = std::floor(v29);
                                const std::int64_t v102 = static_cast<std::int64_t>(v101);
                                const bool v103 = (v100 == v102);
                                bool v106;
                                if (v103)
                                {
                                    const bool v104 = (v29 < v99);
                                    bool v105;
                                    if (v104)
                                    {
                                        v105 = true;
                                    }
                                    else
                                    {
                                        v105 = false;
                                    }

                                    v106 = v105;
                                }
                                else
                                {
                                    v106 = false;
                                }

                                v107 = v106;
                            }
                            else
                            {
                                v107 = false;
                            }

                            const bool v108 = !v77;
                            bool v110;
                            if (v108)
                            {
                                v110 = true;
                            }
                            else
                            {
                                const bool v109 = !v92;
                                v110 = v109;
                            }

                            bool v111;
                            if (v110)
                            {
                                v111 = true;
                            }
                            else
                            {
                                v111 = v107;
                            }

                            const bool v112 = (v111 == true);
                            if (v112)
                            {
                                [[maybe_unused]] const auto v113 = state.m_payload.m_seedPhase.load();
                                const bool v114 = std::isfinite(v113);
                                const bool v115 = (v114 == true);
                                bool v117;
                                [[maybe_unused]] double v118;
                                std::int64_t v119;
                                if (v115)
                                {
                                    [[maybe_unused]] const auto v116 = state.m_payload.m_seedIndex.load();
                                    v117 = true;
                                    v118 = v113;
                                    v119 = v116;
                                }
                                else
                                {
                                    v117 = false;
                                    v118 = double{};
                                    v119 = std::int64_t{};
                                }

                                if (v117)
                                {
                                    const std::int64_t v120 = static_cast<std::int64_t>(State::x_capacity);
                                    const std::int64_t v121 = CodegenInteger::FloorMod(v119, v120);
                                    const size_t v122 = static_cast<size_t>(v121);
                                    state.m_payload.m_base[v122].store(input_m_missing);
                                    const std::int64_t v123 = static_cast<std::int64_t>(State::x_capacity);
                                    const std::int64_t v124 = CodegenInteger::FloorMod(v119, v123);
                                    const size_t v125 = static_cast<size_t>(v124);
                                    state.m_payload.m_fallback[v125].store(input_m_missing);
                                    const std::int64_t v126 = static_cast<std::int64_t>(State::x_capacity);
                                    const std::int64_t v127 = CodegenInteger::FloorMod(v119, v126);
                                    const size_t v128 = static_cast<size_t>(v127);
                                    state.m_payload.m_cut[v128].store(input_m_missing);
                                    const std::int64_t v129 = static_cast<std::int64_t>(State::x_capacity);
                                    const std::int64_t v130 = CodegenInteger::FloorMod(v119, v129);
                                    const size_t v131 = static_cast<size_t>(v130);
                                    state.m_payload.m_startDelta[v131].store(0.0f);
                                    const std::int64_t v132 = static_cast<std::int64_t>(State::x_capacity);
                                    const std::int64_t v133 = CodegenInteger::FloorMod(v119, v132);
                                    const size_t v134 = static_cast<size_t>(v133);
                                    const float v135 = static_cast<float>(input_m_missing);
                                    state.m_payload.m_endDelta[v134].store(v135);
                                }
                                else
                                {
                                }

                                [[maybe_unused]] const auto v136 = state.m_payload.m_seedPhase.load();
                                const bool v137 = std::isfinite(v136);
                                const bool v138 = (v137 == true);
                                bool v140;
                                [[maybe_unused]] double v141;
                                std::int64_t v142;
                                if (v138)
                                {
                                    [[maybe_unused]] const auto v139 = state.m_payload.m_seedIndex.load();
                                    v140 = true;
                                    v141 = v136;
                                    v142 = v139;
                                }
                                else
                                {
                                    v140 = false;
                                    v141 = double{};
                                    v142 = std::int64_t{};
                                }

                                if (v140)
                                {
                                    const std::int64_t v143 = (static_cast<std::int64_t>(input_m_capacityMinusOne) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                    const std::int64_t v144 = CodegenInteger::FloorMod(v142, v143);
                                    const size_t v145 = static_cast<size_t>(v144);
                                    const std::int64_t v146 = (static_cast<std::int64_t>(input_m_capacityMinusOne) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                    const double v147 = std::floor(v29);
                                    const std::int64_t v148 = static_cast<std::int64_t>(v147);
                                    const std::int64_t v149 = CodegenInteger::FloorMod(v148, v146);
                                    const size_t v150 = static_cast<size_t>(v149);
                                    const bool v151 = (v145 == v150);
                                    bool v152;
                                    if (v151)
                                    {
                                        v152 = true;
                                    }
                                    else
                                    {
                                        v152 = false;
                                    }

                                    const bool v153 = (v152 == true);
                                    if (v153)
                                    {
                                        state.m_payload.m_seedPhase.store(input_m_missing);
                                    }
                                    else
                                    {
                                    }

                                }
                                else
                                {
                                }

                                const std::int64_t v154 = static_cast<std::int64_t>(State::x_capacity);
                                const double v155 = std::floor(v29);
                                const std::int64_t v156 = static_cast<std::int64_t>(v155);
                                const std::int64_t v157 = CodegenInteger::FloorMod(v156, v154);
                                const size_t v158 = static_cast<size_t>(v157);
                                state.m_payload.m_base[v158].store(v28);
                                const std::int64_t v159 = static_cast<std::int64_t>(State::x_capacity);
                                const double v160 = std::floor(v29);
                                const std::int64_t v161 = static_cast<std::int64_t>(v160);
                                const std::int64_t v162 = CodegenInteger::FloorMod(v161, v159);
                                const size_t v163 = static_cast<size_t>(v162);
                                state.m_payload.m_fallback[v163].store(input_m_missing);
                                const std::int64_t v164 = static_cast<std::int64_t>(State::x_capacity);
                                const double v165 = std::floor(v29);
                                const std::int64_t v166 = static_cast<std::int64_t>(v165);
                                const std::int64_t v167 = CodegenInteger::FloorMod(v166, v164);
                                const size_t v168 = static_cast<size_t>(v167);
                                state.m_payload.m_cut[v168].store(input_m_missing);
                                const double v169 = std::floor(v29);
                                const std::int64_t v170 = static_cast<std::int64_t>(v169);
                                state.m_payload.m_seedIndex.store(v170);
                                state.m_payload.m_seedPhase.store(v29);
                            }
                            else
                            {
                                const std::int64_t v171 = static_cast<std::int64_t>(State::x_capacity);
                                const double v172 = std::floor(v29);
                                const std::int64_t v173 = static_cast<std::int64_t>(v172);
                                const std::int64_t v174 = CodegenInteger::FloorMod(v173, v171);
                                const size_t v175 = static_cast<size_t>(v174);
                                [[maybe_unused]] const auto v176 = state.m_payload.m_fallback[v175].load();
                                const bool v177 = std::isfinite(v176);
                                const bool v178 = (v177 == true);
                                bool v179;
                                [[maybe_unused]] double v180;
                                if (v178)
                                {
                                    v179 = true;
                                    v180 = v176;
                                }
                                else
                                {
                                    v179 = false;
                                    v180 = double{};
                                }

                                const bool v181 = (v179 == true);
                                if (v181)
                                {
                                    if (v92)
                                    {
                                        const std::int64_t v182 = static_cast<std::int64_t>(State::x_capacity);
                                        const double v183 = std::floor(v29);
                                        const std::int64_t v184 = static_cast<std::int64_t>(v183);
                                        const std::int64_t v185 = CodegenInteger::FloorMod(v184, v182);
                                        const size_t v186 = static_cast<size_t>(v185);
                                        [[maybe_unused]] const auto v187 = state.m_payload.m_cut[v186].load();
                                        const bool v188 = std::isfinite(v187);
                                        const bool v189 = (v188 == true);
                                        bool v190;
                                        double v191;
                                        if (v189)
                                        {
                                            v190 = true;
                                            v191 = v187;
                                        }
                                        else
                                        {
                                            v190 = false;
                                            v191 = double{};
                                        }

                                        [[maybe_unused]] const auto v192 = state.m_payload.m_frontierPhase.load();
                                        [[maybe_unused]] const auto v193 = state.m_payload.m_frontierTime.load();
                                        const bool v194 = std::isfinite(v193);
                                        const bool v195 = (v194 == true);
                                        bool v196;
                                        [[maybe_unused]] double v197;
                                        if (v195)
                                        {
                                            v196 = true;
                                            v197 = v193;
                                        }
                                        else
                                        {
                                            v196 = false;
                                            v197 = double{};
                                        }

                                        bool v198;
                                        double v199;
                                        [[maybe_unused]] double v200;
                                        if (v196)
                                        {
                                            v198 = true;
                                            v199 = v192;
                                            v200 = v197;
                                        }
                                        else
                                        {
                                            v198 = false;
                                            v199 = double{};
                                            v200 = double{};
                                        }

                                        bool v212;
                                        if (v190)
                                        {
                                            bool v211;
                                            if (v198)
                                            {
                                                const double v201 = std::floor(v29);
                                                const std::int64_t v202 = static_cast<std::int64_t>(v201);
                                                const std::int64_t v203 = (static_cast<std::int64_t>(v202) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                                const double v204 = static_cast<double>(v203);
                                                const bool v205 = (v199 <= v204);
                                                bool v206;
                                                if (v205)
                                                {
                                                    v206 = true;
                                                }
                                                else
                                                {
                                                    v206 = false;
                                                }

                                                bool v210;
                                                if (v206)
                                                {
                                                    const bool v207 = (v29 < v191);
                                                    bool v208;
                                                    if (v207)
                                                    {
                                                        v208 = true;
                                                    }
                                                    else
                                                    {
                                                        v208 = false;
                                                    }

                                                    const bool v209 = !v208;
                                                    v210 = v209;
                                                }
                                                else
                                                {
                                                    v210 = false;
                                                }

                                                v211 = v210;
                                            }
                                            else
                                            {
                                                v211 = false;
                                            }

                                            v212 = v211;
                                        }
                                        else
                                        {
                                            v212 = false;
                                        }

                                        const bool v213 = (v212 == true);
                                        if (v213)
                                        {
                                            const std::int64_t v214 = static_cast<std::int64_t>(State::x_capacity);
                                            const double v215 = std::floor(v29);
                                            const std::int64_t v216 = static_cast<std::int64_t>(v215);
                                            const std::int64_t v217 = CodegenInteger::FloorMod(v216, v214);
                                            const size_t v218 = static_cast<size_t>(v217);
                                            const float v219 = static_cast<float>(input_m_missing);
                                            state.m_payload.m_endDelta[v218].store(v219);
                                        }
                                        else
                                        {
                                            bool v222;
                                            if (v190)
                                            {
                                                const bool v220 = (v191 < v29);
                                                bool v221;
                                                if (v220)
                                                {
                                                    v221 = true;
                                                }
                                                else
                                                {
                                                    v221 = false;
                                                }

                                                v222 = v221;
                                            }
                                            else
                                            {
                                                v222 = false;
                                            }

                                            const bool v223 = (v222 == true);
                                            if (v223)
                                            {
                                                const std::uint64_t v224 = (state.m_writer.m_islandReassignments + static_cast<std::uint64_t>(1ULL));
                                                state.m_writer.m_islandReassignments = v224;
                                                const std::int64_t v225 = static_cast<std::int64_t>(State::x_capacity);
                                                const double v226 = std::floor(v29);
                                                const std::int64_t v227 = static_cast<std::int64_t>(v226);
                                                const std::int64_t v228 = CodegenInteger::FloorMod(v227, v225);
                                                const size_t v229 = static_cast<size_t>(v228);
                                                state.m_payload.m_cut[v229].store(v29);
                                                const std::int64_t v230 = static_cast<std::int64_t>(State::x_capacity);
                                                const double v231 = std::floor(v29);
                                                const std::int64_t v232 = static_cast<std::int64_t>(v231);
                                                const std::int64_t v233 = CodegenInteger::FloorMod(v232, v230);
                                                const size_t v234 = static_cast<size_t>(v233);
                                                const double v235 = (v28 - v93);
                                                const float v236 = static_cast<float>(v235);
                                                state.m_payload.m_startDelta[v234].store(v236);
                                                const std::int64_t v237 = static_cast<std::int64_t>(State::x_capacity);
                                                const double v238 = std::floor(v29);
                                                const std::int64_t v239 = static_cast<std::int64_t>(v238);
                                                const std::int64_t v240 = CodegenInteger::FloorMod(v239, v237);
                                                const size_t v241 = static_cast<size_t>(v240);
                                                const float v242 = static_cast<float>(input_m_missing);
                                                state.m_payload.m_endDelta[v241].store(v242);
                                            }
                                            else
                                            {
                                                const std::int64_t v243 = static_cast<std::int64_t>(State::x_capacity);
                                                const double v244 = std::floor(v29);
                                                const std::int64_t v245 = static_cast<std::int64_t>(v244);
                                                const std::int64_t v246 = CodegenInteger::FloorMod(v245, v243);
                                                const size_t v247 = static_cast<size_t>(v246);
                                                state.m_payload.m_cut[v247].store(v29);
                                                const std::int64_t v248 = static_cast<std::int64_t>(State::x_capacity);
                                                const double v249 = std::floor(v29);
                                                const std::int64_t v250 = static_cast<std::int64_t>(v249);
                                                const std::int64_t v251 = CodegenInteger::FloorMod(v250, v248);
                                                const size_t v252 = static_cast<size_t>(v251);
                                                const double v253 = (v28 - v93);
                                                const float v254 = static_cast<float>(v253);
                                                state.m_payload.m_startDelta[v252].store(v254);
                                                const std::int64_t v255 = static_cast<std::int64_t>(State::x_capacity);
                                                const double v256 = std::floor(v29);
                                                const std::int64_t v257 = static_cast<std::int64_t>(v256);
                                                const std::int64_t v258 = CodegenInteger::FloorMod(v257, v255);
                                                const size_t v259 = static_cast<size_t>(v258);
                                                const float v260 = static_cast<float>(input_m_missing);
                                                state.m_payload.m_endDelta[v259].store(v260);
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

                            }

                            state.m_payload.m_frontierPhase.store(v29);
                            state.m_payload.m_frontierTime.store(v28);
                            const std::uint64_t v261 = (state.m_payload.m_writerRevision + static_cast<std::uint64_t>(1ULL));
                            state.m_payload.m_writerRevision = v261;
                            state.m_payload.m_revision.store(v261);
                        }

                    }
                    else
                    {
                    }

                }
                else
                {
                    const bool v262 = (v25 == true);
                    bool v274;
                    if (v262)
                    {
                        std::int64_t v263;
                        if (v25)
                        {
                            v263 = v26;
                        }
                        else
                        {
                            v263 = static_cast<std::int64_t>(0LL);
                        }

                        const std::int64_t v264 = (static_cast<std::int64_t>(v263) - static_cast<std::int64_t>(input_m_capacityMinusOne));
                        const double v265 = std::floor(v29);
                        const std::int64_t v266 = static_cast<std::int64_t>(v265);
                        const bool v267 = (v264 <= v266);
                        bool v273;
                        if (v267)
                        {
                            const double v268 = std::floor(v29);
                            const std::int64_t v269 = static_cast<std::int64_t>(v268);
                            std::int64_t v270;
                            if (v25)
                            {
                                v270 = v26;
                            }
                            else
                            {
                                v270 = static_cast<std::int64_t>(0LL);
                            }

                            const bool v271 = (v269 <= v270);
                            bool v272;
                            if (v271)
                            {
                                v272 = true;
                            }
                            else
                            {
                                v272 = false;
                            }

                            v273 = v272;
                        }
                        else
                        {
                            v273 = false;
                        }

                        v274 = v273;
                    }
                    else
                    {
                        v274 = false;
                    }

                    const double v275 = std::floor(v29);
                    const std::int64_t v276 = static_cast<std::int64_t>(v275);
                    const double v277 = static_cast<double>(v276);
                    const bool v278 = (v29 == v277);
                    const bool v279 = (v278 == true);
                    if (v279)
                    {
                    }
                    else
                    {
                        const std::uint64_t v280 = (state.m_payload.m_writerRevision + static_cast<std::uint64_t>(1ULL));
                        state.m_payload.m_writerRevision = v280;
                        state.m_payload.m_revision.store(v280);
                        const std::int64_t v281 = static_cast<std::int64_t>(State::x_capacity);
                        const double v282 = std::floor(v29);
                        const std::int64_t v283 = static_cast<std::int64_t>(v282);
                        const std::int64_t v284 = CodegenInteger::FloorMod(v283, v281);
                        const size_t v285 = static_cast<size_t>(v284);
                        [[maybe_unused]] const auto v286 = state.m_payload.m_base[v285].load();
                        const bool v287 = std::isfinite(v286);
                        const bool v288 = (v287 == true);
                        bool v289;
                        double v290;
                        if (v288)
                        {
                            v289 = true;
                            v290 = v286;
                        }
                        else
                        {
                            v289 = false;
                            v290 = double{};
                        }

                        [[maybe_unused]] const auto v291 = state.m_payload.m_seedPhase.load();
                        const bool v292 = std::isfinite(v291);
                        const bool v293 = (v292 == true);
                        bool v295;
                        double v296;
                        std::int64_t v297;
                        if (v293)
                        {
                            [[maybe_unused]] const auto v294 = state.m_payload.m_seedIndex.load();
                            v295 = true;
                            v296 = v291;
                            v297 = v294;
                        }
                        else
                        {
                            v295 = false;
                            v296 = double{};
                            v297 = std::int64_t{};
                        }

                        bool v304;
                        if (v295)
                        {
                            const double v298 = std::floor(v29);
                            const std::int64_t v299 = static_cast<std::int64_t>(v298);
                            const bool v300 = (v297 == v299);
                            bool v303;
                            if (v300)
                            {
                                const bool v301 = (v29 < v296);
                                bool v302;
                                if (v301)
                                {
                                    v302 = true;
                                }
                                else
                                {
                                    v302 = false;
                                }

                                v303 = v302;
                            }
                            else
                            {
                                v303 = false;
                            }

                            v304 = v303;
                        }
                        else
                        {
                            v304 = false;
                        }

                        const bool v305 = !v274;
                        bool v307;
                        if (v305)
                        {
                            v307 = true;
                        }
                        else
                        {
                            const bool v306 = !v289;
                            v307 = v306;
                        }

                        bool v308;
                        if (v307)
                        {
                            v308 = true;
                        }
                        else
                        {
                            v308 = v304;
                        }

                        const bool v309 = (v308 == true);
                        if (v309)
                        {
                            [[maybe_unused]] const auto v310 = state.m_payload.m_seedPhase.load();
                            const bool v311 = std::isfinite(v310);
                            const bool v312 = (v311 == true);
                            bool v314;
                            [[maybe_unused]] double v315;
                            std::int64_t v316;
                            if (v312)
                            {
                                [[maybe_unused]] const auto v313 = state.m_payload.m_seedIndex.load();
                                v314 = true;
                                v315 = v310;
                                v316 = v313;
                            }
                            else
                            {
                                v314 = false;
                                v315 = double{};
                                v316 = std::int64_t{};
                            }

                            if (v314)
                            {
                                const std::int64_t v317 = static_cast<std::int64_t>(State::x_capacity);
                                const std::int64_t v318 = CodegenInteger::FloorMod(v316, v317);
                                const size_t v319 = static_cast<size_t>(v318);
                                state.m_payload.m_base[v319].store(input_m_missing);
                                const std::int64_t v320 = static_cast<std::int64_t>(State::x_capacity);
                                const std::int64_t v321 = CodegenInteger::FloorMod(v316, v320);
                                const size_t v322 = static_cast<size_t>(v321);
                                state.m_payload.m_fallback[v322].store(input_m_missing);
                                const std::int64_t v323 = static_cast<std::int64_t>(State::x_capacity);
                                const std::int64_t v324 = CodegenInteger::FloorMod(v316, v323);
                                const size_t v325 = static_cast<size_t>(v324);
                                state.m_payload.m_cut[v325].store(input_m_missing);
                                const std::int64_t v326 = static_cast<std::int64_t>(State::x_capacity);
                                const std::int64_t v327 = CodegenInteger::FloorMod(v316, v326);
                                const size_t v328 = static_cast<size_t>(v327);
                                state.m_payload.m_startDelta[v328].store(0.0f);
                                const std::int64_t v329 = static_cast<std::int64_t>(State::x_capacity);
                                const std::int64_t v330 = CodegenInteger::FloorMod(v316, v329);
                                const size_t v331 = static_cast<size_t>(v330);
                                const float v332 = static_cast<float>(input_m_missing);
                                state.m_payload.m_endDelta[v331].store(v332);
                            }
                            else
                            {
                            }

                            [[maybe_unused]] const auto v333 = state.m_payload.m_seedPhase.load();
                            const bool v334 = std::isfinite(v333);
                            const bool v335 = (v334 == true);
                            bool v337;
                            [[maybe_unused]] double v338;
                            std::int64_t v339;
                            if (v335)
                            {
                                [[maybe_unused]] const auto v336 = state.m_payload.m_seedIndex.load();
                                v337 = true;
                                v338 = v333;
                                v339 = v336;
                            }
                            else
                            {
                                v337 = false;
                                v338 = double{};
                                v339 = std::int64_t{};
                            }

                            if (v337)
                            {
                                const std::int64_t v340 = (static_cast<std::int64_t>(input_m_capacityMinusOne) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const std::int64_t v341 = CodegenInteger::FloorMod(v339, v340);
                                const size_t v342 = static_cast<size_t>(v341);
                                const std::int64_t v343 = (static_cast<std::int64_t>(input_m_capacityMinusOne) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const double v344 = std::floor(v29);
                                const std::int64_t v345 = static_cast<std::int64_t>(v344);
                                const std::int64_t v346 = CodegenInteger::FloorMod(v345, v343);
                                const size_t v347 = static_cast<size_t>(v346);
                                const bool v348 = (v342 == v347);
                                bool v349;
                                if (v348)
                                {
                                    v349 = true;
                                }
                                else
                                {
                                    v349 = false;
                                }

                                const bool v350 = (v349 == true);
                                if (v350)
                                {
                                    state.m_payload.m_seedPhase.store(input_m_missing);
                                }
                                else
                                {
                                }

                            }
                            else
                            {
                            }

                            const std::int64_t v351 = static_cast<std::int64_t>(State::x_capacity);
                            const double v352 = std::floor(v29);
                            const std::int64_t v353 = static_cast<std::int64_t>(v352);
                            const std::int64_t v354 = CodegenInteger::FloorMod(v353, v351);
                            const size_t v355 = static_cast<size_t>(v354);
                            state.m_payload.m_base[v355].store(v28);
                            const std::int64_t v356 = static_cast<std::int64_t>(State::x_capacity);
                            const double v357 = std::floor(v29);
                            const std::int64_t v358 = static_cast<std::int64_t>(v357);
                            const std::int64_t v359 = CodegenInteger::FloorMod(v358, v356);
                            const size_t v360 = static_cast<size_t>(v359);
                            state.m_payload.m_fallback[v360].store(input_m_missing);
                            const std::int64_t v361 = static_cast<std::int64_t>(State::x_capacity);
                            const double v362 = std::floor(v29);
                            const std::int64_t v363 = static_cast<std::int64_t>(v362);
                            const std::int64_t v364 = CodegenInteger::FloorMod(v363, v361);
                            const size_t v365 = static_cast<size_t>(v364);
                            state.m_payload.m_cut[v365].store(input_m_missing);
                            const double v366 = std::floor(v29);
                            const std::int64_t v367 = static_cast<std::int64_t>(v366);
                            state.m_payload.m_seedIndex.store(v367);
                            state.m_payload.m_seedPhase.store(v29);
                        }
                        else
                        {
                            const std::int64_t v368 = static_cast<std::int64_t>(State::x_capacity);
                            const double v369 = std::floor(v29);
                            const std::int64_t v370 = static_cast<std::int64_t>(v369);
                            const std::int64_t v371 = CodegenInteger::FloorMod(v370, v368);
                            const size_t v372 = static_cast<size_t>(v371);
                            [[maybe_unused]] const auto v373 = state.m_payload.m_fallback[v372].load();
                            const bool v374 = std::isfinite(v373);
                            const bool v375 = (v374 == true);
                            bool v376;
                            [[maybe_unused]] double v377;
                            if (v375)
                            {
                                v376 = true;
                                v377 = v373;
                            }
                            else
                            {
                                v376 = false;
                                v377 = double{};
                            }

                            const bool v378 = (v376 == true);
                            if (v378)
                            {
                                if (v289)
                                {
                                    const std::int64_t v379 = static_cast<std::int64_t>(State::x_capacity);
                                    const double v380 = std::floor(v29);
                                    const std::int64_t v381 = static_cast<std::int64_t>(v380);
                                    const std::int64_t v382 = CodegenInteger::FloorMod(v381, v379);
                                    const size_t v383 = static_cast<size_t>(v382);
                                    [[maybe_unused]] const auto v384 = state.m_payload.m_cut[v383].load();
                                    const bool v385 = std::isfinite(v384);
                                    const bool v386 = (v385 == true);
                                    bool v387;
                                    double v388;
                                    if (v386)
                                    {
                                        v387 = true;
                                        v388 = v384;
                                    }
                                    else
                                    {
                                        v387 = false;
                                        v388 = double{};
                                    }

                                    [[maybe_unused]] const auto v389 = state.m_payload.m_frontierPhase.load();
                                    [[maybe_unused]] const auto v390 = state.m_payload.m_frontierTime.load();
                                    const bool v391 = std::isfinite(v390);
                                    const bool v392 = (v391 == true);
                                    bool v393;
                                    [[maybe_unused]] double v394;
                                    if (v392)
                                    {
                                        v393 = true;
                                        v394 = v390;
                                    }
                                    else
                                    {
                                        v393 = false;
                                        v394 = double{};
                                    }

                                    bool v395;
                                    double v396;
                                    [[maybe_unused]] double v397;
                                    if (v393)
                                    {
                                        v395 = true;
                                        v396 = v389;
                                        v397 = v394;
                                    }
                                    else
                                    {
                                        v395 = false;
                                        v396 = double{};
                                        v397 = double{};
                                    }

                                    bool v409;
                                    if (v387)
                                    {
                                        bool v408;
                                        if (v395)
                                        {
                                            const double v398 = std::floor(v29);
                                            const std::int64_t v399 = static_cast<std::int64_t>(v398);
                                            const std::int64_t v400 = (static_cast<std::int64_t>(v399) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const double v401 = static_cast<double>(v400);
                                            const bool v402 = (v396 <= v401);
                                            bool v403;
                                            if (v402)
                                            {
                                                v403 = true;
                                            }
                                            else
                                            {
                                                v403 = false;
                                            }

                                            bool v407;
                                            if (v403)
                                            {
                                                const bool v404 = (v29 < v388);
                                                bool v405;
                                                if (v404)
                                                {
                                                    v405 = true;
                                                }
                                                else
                                                {
                                                    v405 = false;
                                                }

                                                const bool v406 = !v405;
                                                v407 = v406;
                                            }
                                            else
                                            {
                                                v407 = false;
                                            }

                                            v408 = v407;
                                        }
                                        else
                                        {
                                            v408 = false;
                                        }

                                        v409 = v408;
                                    }
                                    else
                                    {
                                        v409 = false;
                                    }

                                    const bool v410 = (v409 == true);
                                    if (v410)
                                    {
                                        const std::int64_t v411 = static_cast<std::int64_t>(State::x_capacity);
                                        const double v412 = std::floor(v29);
                                        const std::int64_t v413 = static_cast<std::int64_t>(v412);
                                        const std::int64_t v414 = CodegenInteger::FloorMod(v413, v411);
                                        const size_t v415 = static_cast<size_t>(v414);
                                        const float v416 = static_cast<float>(input_m_missing);
                                        state.m_payload.m_endDelta[v415].store(v416);
                                    }
                                    else
                                    {
                                        bool v419;
                                        if (v387)
                                        {
                                            const bool v417 = (v388 < v29);
                                            bool v418;
                                            if (v417)
                                            {
                                                v418 = true;
                                            }
                                            else
                                            {
                                                v418 = false;
                                            }

                                            v419 = v418;
                                        }
                                        else
                                        {
                                            v419 = false;
                                        }

                                        const bool v420 = (v419 == true);
                                        if (v420)
                                        {
                                            const std::uint64_t v421 = (state.m_writer.m_islandReassignments + static_cast<std::uint64_t>(1ULL));
                                            state.m_writer.m_islandReassignments = v421;
                                            const std::int64_t v422 = static_cast<std::int64_t>(State::x_capacity);
                                            const double v423 = std::floor(v29);
                                            const std::int64_t v424 = static_cast<std::int64_t>(v423);
                                            const std::int64_t v425 = CodegenInteger::FloorMod(v424, v422);
                                            const size_t v426 = static_cast<size_t>(v425);
                                            state.m_payload.m_cut[v426].store(v29);
                                            const std::int64_t v427 = static_cast<std::int64_t>(State::x_capacity);
                                            const double v428 = std::floor(v29);
                                            const std::int64_t v429 = static_cast<std::int64_t>(v428);
                                            const std::int64_t v430 = CodegenInteger::FloorMod(v429, v427);
                                            const size_t v431 = static_cast<size_t>(v430);
                                            const double v432 = (v28 - v290);
                                            const float v433 = static_cast<float>(v432);
                                            state.m_payload.m_startDelta[v431].store(v433);
                                            const std::int64_t v434 = static_cast<std::int64_t>(State::x_capacity);
                                            const double v435 = std::floor(v29);
                                            const std::int64_t v436 = static_cast<std::int64_t>(v435);
                                            const std::int64_t v437 = CodegenInteger::FloorMod(v436, v434);
                                            const size_t v438 = static_cast<size_t>(v437);
                                            const float v439 = static_cast<float>(input_m_missing);
                                            state.m_payload.m_endDelta[v438].store(v439);
                                        }
                                        else
                                        {
                                            const std::int64_t v440 = static_cast<std::int64_t>(State::x_capacity);
                                            const double v441 = std::floor(v29);
                                            const std::int64_t v442 = static_cast<std::int64_t>(v441);
                                            const std::int64_t v443 = CodegenInteger::FloorMod(v442, v440);
                                            const size_t v444 = static_cast<size_t>(v443);
                                            state.m_payload.m_cut[v444].store(v29);
                                            const std::int64_t v445 = static_cast<std::int64_t>(State::x_capacity);
                                            const double v446 = std::floor(v29);
                                            const std::int64_t v447 = static_cast<std::int64_t>(v446);
                                            const std::int64_t v448 = CodegenInteger::FloorMod(v447, v445);
                                            const size_t v449 = static_cast<size_t>(v448);
                                            const double v450 = (v28 - v290);
                                            const float v451 = static_cast<float>(v450);
                                            state.m_payload.m_startDelta[v449].store(v451);
                                            const std::int64_t v452 = static_cast<std::int64_t>(State::x_capacity);
                                            const double v453 = std::floor(v29);
                                            const std::int64_t v454 = static_cast<std::int64_t>(v453);
                                            const std::int64_t v455 = CodegenInteger::FloorMod(v454, v452);
                                            const size_t v456 = static_cast<size_t>(v455);
                                            const float v457 = static_cast<float>(input_m_missing);
                                            state.m_payload.m_endDelta[v456].store(v457);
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

                        }

                        state.m_payload.m_frontierPhase.store(v29);
                        state.m_payload.m_frontierTime.store(v28);
                        const std::uint64_t v458 = (state.m_payload.m_writerRevision + static_cast<std::uint64_t>(1ULL));
                        state.m_payload.m_writerRevision = v458;
                        state.m_payload.m_revision.store(v458);
                    }

                }

                const double v459 = std::ceil(v29);
                const std::int64_t v460 = static_cast<std::int64_t>(v459);
                const double v461 = std::floor(v30);
                const std::int64_t v462 = static_cast<std::int64_t>(v461);
                const bool v463 = (v460 <= v462);
                if (v463)
                {
                    const std::int64_t v464 = (static_cast<std::int64_t>(v462) - static_cast<std::int64_t>(v460));
                    const std::int64_t v465 = (static_cast<std::int64_t>(v464) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                    const size_t v466 = static_cast<size_t>(v465);
                    [[maybe_unused]] std::int64_t loop_v467;
                    loop_v467 = v460;
                    for (std::size_t v468 = 0; v468 < v466; ++v468)
                    {
                        const std::int64_t v469 = (static_cast<std::int64_t>(v462) - static_cast<std::int64_t>(loop_v467));
                        const std::int64_t v470 = (static_cast<std::int64_t>(v469) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const bool v471 = (static_cast<std::int64_t>(0LL) < v470);
                        bool v605;
                        std::int64_t v606;
                        if (v471)
                        {
                            const std::int64_t v472 = static_cast<std::int64_t>(8);
                            const bool v473 = (v470 <= v472);
                            std::int64_t v474;
                            if (v473)
                            {
                                v474 = v470;
                            }
                            else
                            {
                                v474 = v472;
                            }

                            const std::int64_t v475 = (static_cast<std::int64_t>(v474) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                            const size_t v476 = static_cast<size_t>(v475);
                            const size_t v477 = (static_cast<size_t>(v476) + static_cast<size_t>(1));
                            std::array<double, 8> v478;
                            for (std::size_t v479 = 0; v479 < v477; ++v479)
                            {
                                const std::int64_t v480 = static_cast<std::int64_t>(v479);
                                const std::int64_t v481 = (static_cast<std::int64_t>(loop_v467) + static_cast<std::int64_t>(v480));
                                const double v482 = static_cast<double>(v481);
                                const double v483 = (v482 - v29);
                                const double v484 = (v30 - v29);
                                const double v485 = (v483 / v484);
                                const double v486 = (input_m_time - v28);
                                const double v487 = (v485 * v486);
                                const double v488 = (v28 + v487);
                                v478[v479] = v488;
                            }

                            const std::uint64_t v489 = (state.m_payload.m_writerRevision + static_cast<std::uint64_t>(1ULL));
                            state.m_payload.m_writerRevision = v489;
                            state.m_payload.m_revision.store(v489);
                            const double v490 = static_cast<double>(loop_v467);
                            const bool v491 = (v29 < v490);
                            bool v492;
                            if (v491)
                            {
                                v492 = true;
                            }
                            else
                            {
                                v492 = false;
                            }

                            const bool v493 = (v492 == true);
                            if (v493)
                            {
                                const std::int64_t v494 = static_cast<std::int64_t>(State::x_capacity);
                                const std::int64_t v495 = (static_cast<std::int64_t>(loop_v467) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const std::int64_t v496 = CodegenInteger::FloorMod(v495, v494);
                                const size_t v497 = static_cast<size_t>(v496);
                                [[maybe_unused]] const auto v498 = state.m_payload.m_fallback[v497].load();
                                const bool v499 = std::isfinite(v498);
                                const bool v500 = (v499 == true);
                                bool v501;
                                [[maybe_unused]] double v502;
                                if (v500)
                                {
                                    v501 = true;
                                    v502 = v498;
                                }
                                else
                                {
                                    v501 = false;
                                    v502 = double{};
                                }

                                const bool v503 = !v501;
                                const bool v504 = (v503 == true);
                                if (v504)
                                {
                                    const std::int64_t v505 = static_cast<std::int64_t>(State::x_capacity);
                                    const std::int64_t v506 = (static_cast<std::int64_t>(loop_v467) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                    const std::int64_t v507 = CodegenInteger::FloorMod(v506, v505);
                                    const size_t v508 = static_cast<size_t>(v507);
                                    state.m_payload.m_fallback[v508].store(v478[0]);
                                }
                                else
                                {
                                    const std::int64_t v509 = static_cast<std::int64_t>(State::x_capacity);
                                    const std::int64_t v510 = (static_cast<std::int64_t>(loop_v467) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                    const std::int64_t v511 = CodegenInteger::FloorMod(v510, v509);
                                    const size_t v512 = static_cast<size_t>(v511);
                                    [[maybe_unused]] const auto v513 = state.m_payload.m_cut[v512].load();
                                    const bool v514 = std::isfinite(v513);
                                    const bool v515 = (v514 == true);
                                    bool v516;
                                    [[maybe_unused]] double v517;
                                    if (v515)
                                    {
                                        v516 = true;
                                        v517 = v513;
                                    }
                                    else
                                    {
                                        v516 = false;
                                        v517 = double{};
                                    }

                                    const bool v518 = (v516 == true);
                                    if (v518)
                                    {
                                        const std::int64_t v519 = static_cast<std::int64_t>(State::x_capacity);
                                        const std::int64_t v520 = (static_cast<std::int64_t>(loop_v467) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                        const std::int64_t v521 = CodegenInteger::FloorMod(v520, v519);
                                        const size_t v522 = static_cast<size_t>(v521);
                                        [[maybe_unused]] const auto v523 = state.m_payload.m_base[v522].load();
                                        const bool v524 = std::isfinite(v523);
                                        const bool v525 = (v524 == true);
                                        bool v526;
                                        double v527;
                                        if (v525)
                                        {
                                            v526 = true;
                                            v527 = v523;
                                        }
                                        else
                                        {
                                            v526 = false;
                                            v527 = double{};
                                        }

                                        if (v526)
                                        {
                                            const std::int64_t v528 = static_cast<std::int64_t>(State::x_capacity);
                                            const std::int64_t v529 = (static_cast<std::int64_t>(loop_v467) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const std::int64_t v530 = CodegenInteger::FloorMod(v529, v528);
                                            const size_t v531 = static_cast<size_t>(v530);
                                            const double v532 = (v478[0] - v527);
                                            const float v533 = static_cast<float>(v532);
                                            state.m_payload.m_endDelta[v531].store(v533);
                                        }
                                        else
                                        {
                                            const std::int64_t v534 = static_cast<std::int64_t>(State::x_capacity);
                                            const std::int64_t v535 = (static_cast<std::int64_t>(loop_v467) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const std::int64_t v536 = CodegenInteger::FloorMod(v535, v534);
                                            const size_t v537 = static_cast<size_t>(v536);
                                            const float v538 = static_cast<float>(input_m_missing);
                                            state.m_payload.m_endDelta[v537].store(v538);
                                        }

                                    }
                                    else
                                    {
                                    }

                                }

                            }
                            else
                            {
                            }

                            struct loop_v539_Type
                            {
                            };

                            [[maybe_unused]] loop_v539_Type loop_v539;
                            for (std::size_t v540 = 0; v540 < v476; ++v540)
                            {
                                const size_t v541 = (static_cast<size_t>(v540) + static_cast<size_t>(1));
                                [[maybe_unused]] const auto v542 = state.m_payload.m_seedPhase.load();
                                const bool v543 = std::isfinite(v542);
                                const bool v544 = (v543 == true);
                                bool v546;
                                [[maybe_unused]] double v547;
                                std::int64_t v548;
                                if (v544)
                                {
                                    [[maybe_unused]] const auto v545 = state.m_payload.m_seedIndex.load();
                                    v546 = true;
                                    v547 = v542;
                                    v548 = v545;
                                }
                                else
                                {
                                    v546 = false;
                                    v547 = double{};
                                    v548 = std::int64_t{};
                                }

                                if (v546)
                                {
                                    const std::int64_t v549 = (static_cast<std::int64_t>(input_m_capacityMinusOne) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                    const std::int64_t v550 = CodegenInteger::FloorMod(v548, v549);
                                    const size_t v551 = static_cast<size_t>(v550);
                                    const std::int64_t v552 = (static_cast<std::int64_t>(input_m_capacityMinusOne) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                    const std::int64_t v553 = static_cast<std::int64_t>(v540);
                                    const std::int64_t v554 = (static_cast<std::int64_t>(loop_v467) + static_cast<std::int64_t>(v553));
                                    const std::int64_t v555 = CodegenInteger::FloorMod(v554, v552);
                                    const size_t v556 = static_cast<size_t>(v555);
                                    const bool v557 = (v551 == v556);
                                    bool v558;
                                    if (v557)
                                    {
                                        v558 = true;
                                    }
                                    else
                                    {
                                        v558 = false;
                                    }

                                    const bool v559 = (v558 == true);
                                    if (v559)
                                    {
                                        state.m_payload.m_seedPhase.store(input_m_missing);
                                    }
                                    else
                                    {
                                    }

                                }
                                else
                                {
                                }

                                const std::int64_t v560 = static_cast<std::int64_t>(State::x_capacity);
                                const std::int64_t v561 = static_cast<std::int64_t>(v540);
                                const std::int64_t v562 = (static_cast<std::int64_t>(loop_v467) + static_cast<std::int64_t>(v561));
                                const std::int64_t v563 = CodegenInteger::FloorMod(v562, v560);
                                const size_t v564 = static_cast<size_t>(v563);
                                state.m_payload.m_base[v564].store(v478[v540]);
                                const std::int64_t v565 = static_cast<std::int64_t>(State::x_capacity);
                                const std::int64_t v566 = static_cast<std::int64_t>(v540);
                                const std::int64_t v567 = (static_cast<std::int64_t>(loop_v467) + static_cast<std::int64_t>(v566));
                                const std::int64_t v568 = CodegenInteger::FloorMod(v567, v565);
                                const size_t v569 = static_cast<size_t>(v568);
                                state.m_payload.m_fallback[v569].store(v478[v541]);
                                const std::int64_t v570 = static_cast<std::int64_t>(State::x_capacity);
                                const std::int64_t v571 = static_cast<std::int64_t>(v540);
                                const std::int64_t v572 = (static_cast<std::int64_t>(loop_v467) + static_cast<std::int64_t>(v571));
                                const std::int64_t v573 = CodegenInteger::FloorMod(v572, v570);
                                const size_t v574 = static_cast<size_t>(v573);
                                state.m_payload.m_cut[v574].store(input_m_missing);
                            }

                            const std::int64_t v575 = static_cast<std::int64_t>(v476);
                            const std::int64_t v576 = (static_cast<std::int64_t>(loop_v467) + static_cast<std::int64_t>(v575));
                            [[maybe_unused]] const auto v577 = state.m_payload.m_seedPhase.load();
                            const bool v578 = std::isfinite(v577);
                            const bool v579 = (v578 == true);
                            bool v581;
                            [[maybe_unused]] double v582;
                            std::int64_t v583;
                            if (v579)
                            {
                                [[maybe_unused]] const auto v580 = state.m_payload.m_seedIndex.load();
                                v581 = true;
                                v582 = v577;
                                v583 = v580;
                            }
                            else
                            {
                                v581 = false;
                                v582 = double{};
                                v583 = std::int64_t{};
                            }

                            if (v581)
                            {
                                const std::int64_t v584 = (static_cast<std::int64_t>(input_m_capacityMinusOne) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const std::int64_t v585 = CodegenInteger::FloorMod(v583, v584);
                                const size_t v586 = static_cast<size_t>(v585);
                                const std::int64_t v587 = (static_cast<std::int64_t>(input_m_capacityMinusOne) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const std::int64_t v588 = CodegenInteger::FloorMod(v576, v587);
                                const size_t v589 = static_cast<size_t>(v588);
                                const bool v590 = (v586 == v589);
                                bool v591;
                                if (v590)
                                {
                                    v591 = true;
                                }
                                else
                                {
                                    v591 = false;
                                }

                                const bool v592 = (v591 == true);
                                if (v592)
                                {
                                    state.m_payload.m_seedPhase.store(input_m_missing);
                                }
                                else
                                {
                                }

                            }
                            else
                            {
                            }

                            const std::int64_t v593 = static_cast<std::int64_t>(State::x_capacity);
                            const std::int64_t v594 = CodegenInteger::FloorMod(v576, v593);
                            const size_t v595 = static_cast<size_t>(v594);
                            state.m_payload.m_base[v595].store(v478[v476]);
                            const std::int64_t v596 = static_cast<std::int64_t>(State::x_capacity);
                            const std::int64_t v597 = CodegenInteger::FloorMod(v576, v596);
                            const size_t v598 = static_cast<size_t>(v597);
                            state.m_payload.m_fallback[v598].store(input_m_missing);
                            const std::int64_t v599 = static_cast<std::int64_t>(State::x_capacity);
                            const std::int64_t v600 = CodegenInteger::FloorMod(v576, v599);
                            const size_t v601 = static_cast<size_t>(v600);
                            state.m_payload.m_cut[v601].store(input_m_missing);
                            const double v602 = static_cast<double>(v576);
                            state.m_payload.m_frontierPhase.store(v602);
                            state.m_payload.m_frontierTime.store(v478[v476]);
                            const std::uint64_t v603 = (state.m_payload.m_writerRevision + static_cast<std::uint64_t>(1ULL));
                            state.m_payload.m_writerRevision = v603;
                            state.m_payload.m_revision.store(v603);
                            const std::int64_t v604 = (static_cast<std::int64_t>(loop_v467) + static_cast<std::int64_t>(v474));
                            v605 = false;
                            v606 = v604;
                        }
                        else
                        {
                            v605 = true;
                            v606 = loop_v467;
                        }

                        loop_v467 = v606;
                        if (v605)
                        {
                            break;
                        }
                    }

                }
                else
                {
                }

                const bool v607 = (v25 == true);
                std::int64_t v612;
                if (v607)
                {
                    std::int64_t v608;
                    if (v25)
                    {
                        v608 = v26;
                    }
                    else
                    {
                        v608 = static_cast<std::int64_t>(0LL);
                    }

                    const bool v609 = (v608 <= v462);
                    std::int64_t v611;
                    if (v609)
                    {
                        v611 = v462;
                    }
                    else
                    {
                        std::int64_t v610;
                        if (v25)
                        {
                            v610 = v26;
                        }
                        else
                        {
                            v610 = static_cast<std::int64_t>(0LL);
                        }

                        v611 = v610;
                    }

                    v612 = v611;
                }
                else
                {
                    v612 = v462;
                }

                const std::int64_t v613 = (static_cast<std::int64_t>(v612) - static_cast<std::int64_t>(input_m_capacityMinusOne));
                const double v614 = static_cast<double>(v613);
                const double v615 = (v614 / input_m_resolution);
                const bool v616 = true;
                state.m_writer.m_window.m_present = v616;
                state.m_writer.m_window.m_value.m_highest = v612;
                state.m_writer.m_window.m_value.m_oldest = v615;
                const std::uint64_t v617 = (state.m_payload.m_writerRevision + static_cast<std::uint64_t>(1ULL));
                state.m_payload.m_writerRevision = v617;
                state.m_payload.m_revision.store(v617);
                state.m_payload.m_frontierPhase.store(v30);
                state.m_payload.m_frontierTime.store(input_m_time);
                const std::uint64_t v618 = (state.m_payload.m_writerRevision + static_cast<std::uint64_t>(1ULL));
                state.m_payload.m_writerRevision = v618;
                state.m_payload.m_revision.store(v618);
                const bool v619 = true;
                const bool v620 = false;
                state.m_writer.m_hasForward = v619;
                state.m_writer.m_descending = v620;
            }
            else
            {
                const bool v621 = (input_m_phase < v27);
                bool v622;
                if (v621)
                {
                    v622 = true;
                }
                else
                {
                    v622 = false;
                }

                const bool v623 = (v622 == true);
                if (v623)
                {
                    const bool v624 = true;
                    state.m_writer.m_descending = v624;
                }
                else
                {
                }

            }

        }
        else
        {
        }

    }

};
