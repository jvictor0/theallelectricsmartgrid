#pragma once

// Generated from SmartGridOne.DeepVocoder.preparedHop1. Do not edit.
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

#include "FourierStorage.hpp"
#include "SpectralMatcher32.hpp"
struct DeepVocoderPreparedHop1
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        struct
        {
            float m_sample;
            bool m_enabled;
            struct
            {
                std::array<float, 4096> m_value;
            } m_window;

            struct
            {
                struct
                {
                    std::array<float, 4097> m_real;
                    std::array<float, 4097> m_imag;
                } m_value;

            } m_kernel;

        } m_signal;

        struct
        {
            std::array<std::tuple<float, float, float, float, float, float>, 9> m_value;
        } m_controls;

        struct
        {
            size_t m_budget;
            float m_attackHops;
            float m_decayHops;
        } m_tracking;

    };

    template<typename State, typename InputView>
    [[gnu::noinline]] static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const bool v0 = (input.m_tracking.m_budget < 257);
        size_t v1;
        if (v0)
        {
            v1 = input.m_tracking.m_budget;
        }
        else
        {
            v1 = 256;
        }

        const double v2 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
        const double v3 = (v2 * 0x1fef9db22d0e56p-54);
        const bool v4 = (input.m_tracking.m_budget < 257);
        if (v4)
        {
        }
        else
        {
        }

        const double v6 = static_cast<double>(input.m_tracking.m_attackHops);
        const double v7 = (1.0 / v6);
        const bool v8 = (v3 <= v7);
        double v15;
        if (v8)
        {
            const double v9 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
            const double v10 = (v9 * 0x1fef9db22d0e56p-54);
            v15 = v10;
        }
        else
        {
            const bool v11 = (input.m_tracking.m_budget < 257);
            if (v11)
            {
            }
            else
            {
            }

            const double v13 = static_cast<double>(input.m_tracking.m_attackHops);
            const double v14 = (1.0 / v13);
            v15 = v14;
        }

        const double v16 = (-v15);
        const double v17 = std::exp(v16);
        const double v18 = (1.0 - v17);
        const float v19 = static_cast<float>(v18);
        const double v20 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
        const double v21 = (v20 * 0x1fef9db22d0e56p-54);
        const bool v22 = (input.m_tracking.m_budget < 257);
        if (v22)
        {
        }
        else
        {
        }

        const double v24 = static_cast<double>(input.m_tracking.m_decayHops);
        const double v25 = (1.0 / v24);
        const bool v26 = (v21 <= v25);
        double v33;
        if (v26)
        {
            const double v27 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
            const double v28 = (v27 * 0x1fef9db22d0e56p-54);
            v33 = v28;
        }
        else
        {
            const bool v29 = (input.m_tracking.m_budget < 257);
            if (v29)
            {
            }
            else
            {
            }

            const double v31 = static_cast<double>(input.m_tracking.m_decayHops);
            const double v32 = (1.0 / v31);
            v33 = v32;
        }

        const double v34 = (-v33);
        const double v35 = std::exp(v34);
        const double v36 = (1.0 - v35);
        const float v37 = static_cast<float>(v36);
        const size_t v38 = state.m_stream.m_capture.m_clock.m_hostIndex;
        struct loop_v39_Type
        {
        };

        [[maybe_unused]] loop_v39_Type loop_v39;
        for (std::size_t v40 = 0; v40 < 4096; ++v40)
        {
            const size_t v41 = (static_cast<size_t>(v38) + static_cast<size_t>(v40));
            const bool v42 = (v41 < 4096);
            size_t v44;
            if (v42)
            {
                v44 = v41;
            }
            else
            {
                const size_t v43 = (static_cast<size_t>(v41) - static_cast<size_t>(4096));
                v44 = v43;
            }

            const float v45 = (state.m_stream.m_capture.m_history[v44] * input.m_signal.m_window.m_value[v40]);
            state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_input.m_table[v40][0] = v45;
        }

        state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.Transform(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_input, state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_workspace);
        const size_t v46 = 0;
        state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_count = v46;
        const size_t v47 = 2048;
        std::array<float, 2048> v48;
        for (std::size_t v49 = 0; v49 < v47; ++v49)
        {
            const float v50 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v49].m_real[0];
            const float v51 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v49].m_real[0];
            const float v52 = (v50 * v51);
            const float v53 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v49].m_imag[0];
            const float v54 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v49].m_imag[0];
            const float v55 = (v53 * v54);
            const float v56 = (v52 + v55);
            const float v57 = std::sqrt(v56);
            v48[v49] = v57;
        }

        struct loop_v58_Type
        {
        };

        [[maybe_unused]] loop_v58_Type loop_v58;
        for (std::size_t v59 = 0; v59 < 2045; ++v59)
        {
            const size_t v60 = (static_cast<size_t>(2046) - static_cast<size_t>(v59));
            const size_t v61 = (static_cast<size_t>(v60) - static_cast<size_t>(1));
            const size_t v62 = (static_cast<size_t>(v60) + static_cast<size_t>(1));
            const bool v63 = (v48[v61] < v48[v60]);
            bool v64;
            if (v63)
            {
                v64 = true;
            }
            else
            {
                v64 = false;
            }

            bool v67;
            if (v64)
            {
                const bool v65 = (v48[v62] <= v48[v60]);
                bool v66;
                if (v65)
                {
                    v66 = true;
                }
                else
                {
                    v66 = false;
                }

                v67 = v66;
            }
            else
            {
                v67 = false;
            }

            bool v70;
            if (v67)
            {
                const bool v68 = (0xd1b717p-37f <= v48[v60]);
                bool v69;
                if (v68)
                {
                    v69 = true;
                }
                else
                {
                    v69 = false;
                }

                v70 = v69;
            }
            else
            {
                v70 = false;
            }

            const bool v71 = (v70 == true);
            if (v71)
            {
                const float v72 = static_cast<float>(v60);
                const bool v73 = (v48[v61] <= 0xbce508p-90f);
                float v74;
                if (v73)
                {
                    v74 = 0xbce508p-90f;
                }
                else
                {
                    v74 = v48[v61];
                }

                const double v75 = static_cast<double>(v74);
                const double v76 = std::log(v75);
                const float v77 = static_cast<float>(v76);
                const bool v78 = (v48[v60] <= 0xbce508p-90f);
                float v79;
                if (v78)
                {
                    v79 = 0xbce508p-90f;
                }
                else
                {
                    v79 = v48[v60];
                }

                const double v80 = static_cast<double>(v79);
                const double v81 = std::log(v80);
                const float v82 = static_cast<float>(v81);
                const bool v83 = (v48[v62] <= 0xbce508p-90f);
                float v84;
                if (v83)
                {
                    v84 = 0xbce508p-90f;
                }
                else
                {
                    v84 = v48[v62];
                }

                const double v85 = static_cast<double>(v84);
                const double v86 = std::log(v85);
                const float v87 = static_cast<float>(v86);
                const float v88 = (0x800000p-22f * v82);
                const float v89 = (v77 - v88);
                const float v90 = (v89 + v87);
                const bool v91 = (v90 < 0.0f);
                float v93;
                if (v91)
                {
                    const float v92 = (-v90);
                    v93 = v92;
                }
                else
                {
                    v93 = v90;
                }

                const bool v94 = (0xdbe6ffp-57f < v93);
                float v98;
                if (v94)
                {
                    const float v95 = (v77 - v87);
                    const float v96 = (0x800000p-24f * v95);
                    const float v97 = (v96 / v90);
                    v98 = v97;
                }
                else
                {
                    v98 = 0.0f;
                }

                const float v99 = (v72 + v98);
                const float v100 = std::floor(v99);
                const double v101 = static_cast<double>(v100);
                const std::int64_t v102 = CodegenInteger::SaturatingFromFloat(v101);
                struct loop_v103_Type
                {
                    struct
                    {
                        float m_real;
                        float m_imag;
                    } m_fst;

                    float m_snd;
                };

                [[maybe_unused]] loop_v103_Type loop_v103;
                loop_v103.m_fst.m_real = 0.0f;
                loop_v103.m_fst.m_imag = 0.0f;
                loop_v103.m_snd = 0.0f;
                for (std::size_t v104 = 0; v104 < 17; ++v104)
                {
                    const bool v105 = (static_cast<std::int64_t>(-8LL) <= v102);
                    bool v106;
                    if (v105)
                    {
                        v106 = true;
                    }
                    else
                    {
                        v106 = false;
                    }

                    bool v121;
                    size_t v122;
                    if (v106)
                    {
                        const bool v107 = (v102 <= static_cast<std::int64_t>(2055LL));
                        bool v108;
                        if (v107)
                        {
                            v108 = true;
                        }
                        else
                        {
                            v108 = false;
                        }

                        bool v119;
                        size_t v120;
                        if (v108)
                        {
                            const std::int64_t v109 = static_cast<std::int64_t>(v104);
                            const std::int64_t v110 = (static_cast<std::int64_t>(v102) + static_cast<std::int64_t>(v109));
                            const std::int64_t v111 = (static_cast<std::int64_t>(v110) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                            const bool v112 = (static_cast<std::int64_t>(0LL) < v111);
                            bool v117;
                            size_t v118;
                            if (v112)
                            {
                                const bool v113 = (v111 < static_cast<std::int64_t>(2048LL));
                                bool v115;
                                size_t v116;
                                if (v113)
                                {
                                    const size_t v114 = static_cast<size_t>(v111);
                                    v115 = true;
                                    v116 = v114;
                                }
                                else
                                {
                                    v115 = false;
                                    v116 = size_t{};
                                }

                                v117 = v115;
                                v118 = v116;
                            }
                            else
                            {
                                v117 = false;
                                v118 = size_t{};
                            }

                            v119 = v117;
                            v120 = v118;
                        }
                        else
                        {
                            v119 = false;
                            v120 = size_t{};
                        }

                        v121 = v119;
                        v122 = v120;
                    }
                    else
                    {
                        v121 = false;
                        v122 = size_t{};
                    }

                    float v167;
                    float v168;
                    float v169;
                    if (v121)
                    {
                        const float v123 = static_cast<float>(v122);
                        const float v124 = (v99 - v123);
                        const float v125 = (v124 + 0x800000p-20f);
                        const float v126 = (v125 * 0x800000p-11f);
                        const float v127 = (v126 / 0x880000p-19f);
                        const double v128 = static_cast<double>(v127);
                        const std::int64_t v129 = CodegenInteger::SaturatingFromFloat(v128);
                        const bool v130 = (v127 <= 0.0f);
                        float v149;
                        float v150;
                        if (v130)
                        {
                            v149 = input.m_signal.m_kernel.m_value.m_real[0];
                            v150 = input.m_signal.m_kernel.m_value.m_imag[0];
                        }
                        else
                        {
                            const bool v131 = (static_cast<std::int64_t>(0LL) <= v129);
                            float v147;
                            float v148;
                            if (v131)
                            {
                                const size_t v132 = static_cast<size_t>(v129);
                                const bool v133 = (v132 < 4096);
                                float v145;
                                float v146;
                                if (v133)
                                {
                                    const size_t v134 = (static_cast<size_t>(v132) + static_cast<size_t>(1));
                                    const float v135 = static_cast<float>(v132);
                                    const float v136 = (v127 - v135);
                                    const float v137 = (1.0f - v136);
                                    const float v138 = (input.m_signal.m_kernel.m_value.m_real[v132] * v137);
                                    const float v139 = (input.m_signal.m_kernel.m_value.m_real[v134] * v136);
                                    const float v140 = (v138 + v139);
                                    const float v141 = (1.0f - v136);
                                    const float v142 = (input.m_signal.m_kernel.m_value.m_imag[v132] * v141);
                                    const float v143 = (input.m_signal.m_kernel.m_value.m_imag[v134] * v136);
                                    const float v144 = (v142 + v143);
                                    v145 = v140;
                                    v146 = v144;
                                }
                                else
                                {
                                    v145 = input.m_signal.m_kernel.m_value.m_real[4096];
                                    v146 = input.m_signal.m_kernel.m_value.m_imag[4096];
                                }

                                v147 = v145;
                                v148 = v146;
                            }
                            else
                            {
                                v147 = input.m_signal.m_kernel.m_value.m_real[0];
                                v148 = input.m_signal.m_kernel.m_value.m_imag[0];
                            }

                            v149 = v147;
                            v150 = v148;
                        }

                        const float v151 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v122].m_real[0];
                        const float v152 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v122].m_imag[0];
                        const float v153 = (v149 * v151);
                        const float v154 = (-v150);
                        const float v155 = (v154 * v152);
                        const float v156 = (v153 - v155);
                        const float v157 = (v149 * v152);
                        const float v158 = (-v150);
                        const float v159 = (v158 * v151);
                        const float v160 = (v157 + v159);
                        const float v161 = (loop_v103.m_fst.m_real + v156);
                        const float v162 = (loop_v103.m_fst.m_imag + v160);
                        const float v163 = (v149 * v149);
                        const float v164 = (v150 * v150);
                        const float v165 = (v163 + v164);
                        const float v166 = (loop_v103.m_snd + v165);
                        v167 = v161;
                        v168 = v162;
                        v169 = v166;
                    }
                    else
                    {
                        v167 = loop_v103.m_fst.m_real;
                        v168 = loop_v103.m_fst.m_imag;
                        v169 = loop_v103.m_snd;
                    }

                    loop_v103.m_fst.m_real = v167;
                    loop_v103.m_fst.m_imag = v168;
                    loop_v103.m_snd = v169;
                }

                const bool v170 = (0.0f < loop_v103.m_snd);
                if (v170)
                {
                    const float v171 = (loop_v103.m_fst.m_real / loop_v103.m_snd);
                    const float v172 = (loop_v103.m_fst.m_imag / loop_v103.m_snd);
                    const float v173 = (v99 / 0x800000p-11f);
                    const float v174 = (v171 * v171);
                    const float v175 = (v172 * v172);
                    const float v176 = (v174 + v175);
                    const float v177 = std::sqrt(v176);
                    const float v178 = (0x800000p-24f * v177);
                    const float v179 = (Math::ATan2(v172, v171) / 0xC90FDBp-21f);
                    const float v180 = std::floor(v99);
                    const double v181 = static_cast<double>(v180);
                    const std::int64_t v182 = CodegenInteger::SaturatingFromFloat(v181);
                    const float v183 = (0x800000p-22f * v178);
                    const float v184 = (v179 + 0x800000p-24f);
                    const float v185 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v184))[0];
                    const float v186 = (v183 * v185);
                    const float v187 = (0x800000p-22f * v178);
                    const float v188 = (v179 + 0x800000p-24f);
                    const float v189 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v188))[0];
                    const float v190 = (v187 * v189);
                    struct loop_v191_Type
                    {
                    };

                    [[maybe_unused]] loop_v191_Type loop_v191;
                    for (std::size_t v192 = 0; v192 < 17; ++v192)
                    {
                        const bool v193 = (static_cast<std::int64_t>(-8LL) <= v182);
                        bool v194;
                        if (v193)
                        {
                            v194 = true;
                        }
                        else
                        {
                            v194 = false;
                        }

                        bool v209;
                        size_t v210;
                        if (v194)
                        {
                            const bool v195 = (v182 <= static_cast<std::int64_t>(2055LL));
                            bool v196;
                            if (v195)
                            {
                                v196 = true;
                            }
                            else
                            {
                                v196 = false;
                            }

                            bool v207;
                            size_t v208;
                            if (v196)
                            {
                                const std::int64_t v197 = static_cast<std::int64_t>(v192);
                                const std::int64_t v198 = (static_cast<std::int64_t>(v182) + static_cast<std::int64_t>(v197));
                                const std::int64_t v199 = (static_cast<std::int64_t>(v198) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v200 = (static_cast<std::int64_t>(0LL) < v199);
                                bool v205;
                                size_t v206;
                                if (v200)
                                {
                                    const bool v201 = (v199 < static_cast<std::int64_t>(2048LL));
                                    bool v203;
                                    size_t v204;
                                    if (v201)
                                    {
                                        const size_t v202 = static_cast<size_t>(v199);
                                        v203 = true;
                                        v204 = v202;
                                    }
                                    else
                                    {
                                        v203 = false;
                                        v204 = size_t{};
                                    }

                                    v205 = v203;
                                    v206 = v204;
                                }
                                else
                                {
                                    v205 = false;
                                    v206 = size_t{};
                                }

                                v207 = v205;
                                v208 = v206;
                            }
                            else
                            {
                                v207 = false;
                                v208 = size_t{};
                            }

                            v209 = v207;
                            v210 = v208;
                        }
                        else
                        {
                            v209 = false;
                            v210 = size_t{};
                        }

                        if (v209)
                        {
                            const float v211 = static_cast<float>(v210);
                            const float v212 = (v99 - v211);
                            const float v213 = (v212 + 0x800000p-20f);
                            const float v214 = (v213 * 0x800000p-11f);
                            const float v215 = (v214 / 0x880000p-19f);
                            const double v216 = static_cast<double>(v215);
                            const std::int64_t v217 = CodegenInteger::SaturatingFromFloat(v216);
                            const bool v218 = (v215 <= 0.0f);
                            float v237;
                            float v238;
                            if (v218)
                            {
                                v237 = input.m_signal.m_kernel.m_value.m_real[0];
                                v238 = input.m_signal.m_kernel.m_value.m_imag[0];
                            }
                            else
                            {
                                const bool v219 = (static_cast<std::int64_t>(0LL) <= v217);
                                float v235;
                                float v236;
                                if (v219)
                                {
                                    const size_t v220 = static_cast<size_t>(v217);
                                    const bool v221 = (v220 < 4096);
                                    float v233;
                                    float v234;
                                    if (v221)
                                    {
                                        const size_t v222 = (static_cast<size_t>(v220) + static_cast<size_t>(1));
                                        const float v223 = static_cast<float>(v220);
                                        const float v224 = (v215 - v223);
                                        const float v225 = (1.0f - v224);
                                        const float v226 = (input.m_signal.m_kernel.m_value.m_real[v220] * v225);
                                        const float v227 = (input.m_signal.m_kernel.m_value.m_real[v222] * v224);
                                        const float v228 = (v226 + v227);
                                        const float v229 = (1.0f - v224);
                                        const float v230 = (input.m_signal.m_kernel.m_value.m_imag[v220] * v229);
                                        const float v231 = (input.m_signal.m_kernel.m_value.m_imag[v222] * v224);
                                        const float v232 = (v230 + v231);
                                        v233 = v228;
                                        v234 = v232;
                                    }
                                    else
                                    {
                                        v233 = input.m_signal.m_kernel.m_value.m_real[4096];
                                        v234 = input.m_signal.m_kernel.m_value.m_imag[4096];
                                    }

                                    v235 = v233;
                                    v236 = v234;
                                }
                                else
                                {
                                    v235 = input.m_signal.m_kernel.m_value.m_real[0];
                                    v236 = input.m_signal.m_kernel.m_value.m_imag[0];
                                }

                                v237 = v235;
                                v238 = v236;
                            }

                            const float v239 = (v186 * v237);
                            const float v240 = (v190 * v238);
                            const float v241 = (v239 - v240);
                            const float v242 = (v186 * v238);
                            const float v243 = (v190 * v237);
                            const float v244 = (v242 + v243);
                            const float v245 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v210].m_real[0];
                            const float v246 = (v245 + v241);
                            state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v210].m_real[0] = v246;
                            const float v247 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v210].m_imag[0];
                            const float v248 = (v247 + v244);
                            state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v210].m_imag[0] = v248;
                        }
                        else
                        {
                        }

                    }

                    const size_t v249 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_count;
                    const bool v250 = (v249 < 1023);
                    if (v250)
                    {
                        std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v249]) = v173;
                        std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v249]) = v178;
                        std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v249]) = v179;
                        const size_t v251 = (static_cast<size_t>(v249) + static_cast<size_t>(1));
                        state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_count = v251;
                    }
                    else
                    {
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

        const size_t v252 = state.m_stream.m_vocoder.m_tracker.m_model.m_count;
        struct loop_v253_Type
        {
        };

        [[maybe_unused]] loop_v253_Type loop_v253;
        for (std::size_t v254 = 0; v254 < v252; ++v254)
        {
            const float v255 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]);
            const float v256 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]);
            const float v257 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]);
            const float v258 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]);
            const float v259 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]));
            const size_t v260 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]));
            const float v261 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]);
            const float v262 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]);
            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]) = v255;
            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]) = v256;
            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]) = v257;
            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]) = v258;
            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254])) = v259;
            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254])) = v260;
            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]) = v261;
            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]) = v262;
            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v254]) = v254;
        }

        const size_t v264 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_count;
        const bool v265 = (v264 < v1);
        size_t v266;
        if (v265)
        {
            v266 = v264;
        }
        else
        {
            v266 = v1;
        }

        const size_t v267 = state.m_stream.m_vocoder.m_tracker.m_model.m_count;
        const bool v268 = (v1 < v264);
        size_t v269;
        if (v268)
        {
            v269 = v264;
        }
        else
        {
            v269 = 0;
        }

        const size_t v270 = (static_cast<size_t>(v269) / static_cast<size_t>(2));
        struct loop_v271_Type
        {
        };

        [[maybe_unused]] loop_v271_Type loop_v271;
        for (std::size_t v272 = 0; v272 < v270; ++v272)
        {
            const size_t v273 = (static_cast<size_t>(v272) + static_cast<size_t>(1));
            const size_t v274 = (static_cast<size_t>(v270) - static_cast<size_t>(v273));
            [[maybe_unused]] size_t loop_v275;
            loop_v275 = v274;
            for (std::size_t v276 = 0; v276 < 12; ++v276)
            {
                const size_t v277 = (static_cast<size_t>(loop_v275) * static_cast<size_t>(2));
                const size_t v278 = (static_cast<size_t>(v277) + static_cast<size_t>(1));
                const bool v279 = (v278 < v269);
                bool v340;
                size_t v341;
                if (v279)
                {
                    const size_t v280 = (static_cast<size_t>(v278) + static_cast<size_t>(1));
                    const bool v281 = (v280 < v269);
                    bool v338;
                    size_t v339;
                    if (v281)
                    {
                        const float v284 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v278]);
                        const float v288 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v280]);
                        const bool v290 = (v288 < v284);
                        bool v291;
                        if (v290)
                        {
                            v291 = true;
                        }
                        else
                        {
                            v291 = false;
                        }

                        const bool v292 = (v291 == true);
                        size_t v293;
                        if (v292)
                        {
                            v293 = v280;
                        }
                        else
                        {
                            v293 = v278;
                        }

                        const float v296 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v275]);
                        const float v300 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v293]);
                        const bool v302 = (v300 < v296);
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
                        bool v314;
                        size_t v315;
                        if (v304)
                        {
                            const float v306 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v275]);
                            const float v307 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v275]);
                            const float v308 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v275]);
                            const float v310 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v293]);
                            const float v311 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v293]);
                            const float v312 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v293]);
                            const size_t v313 = loop_v275;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v313]) = v310;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v313]) = v311;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v313]) = v312;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v293]) = v306;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v293]) = v307;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v293]) = v308;
                            v314 = false;
                            v315 = v293;
                        }
                        else
                        {
                            v314 = true;
                            v315 = loop_v275;
                        }

                        v338 = v314;
                        v339 = v315;
                    }
                    else
                    {
                        const float v318 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v275]);
                        const float v322 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v278]);
                        const bool v324 = (v322 < v318);
                        bool v325;
                        if (v324)
                        {
                            v325 = true;
                        }
                        else
                        {
                            v325 = false;
                        }

                        const bool v326 = (v325 == true);
                        bool v336;
                        size_t v337;
                        if (v326)
                        {
                            const float v328 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v275]);
                            const float v329 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v275]);
                            const float v330 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v275]);
                            const float v332 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v278]);
                            const float v333 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v278]);
                            const float v334 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v278]);
                            const size_t v335 = loop_v275;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v335]) = v332;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v335]) = v333;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v335]) = v334;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v278]) = v328;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v278]) = v329;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v278]) = v330;
                            v336 = false;
                            v337 = v278;
                        }
                        else
                        {
                            v336 = true;
                            v337 = loop_v275;
                        }

                        v338 = v336;
                        v339 = v337;
                    }

                    v340 = v338;
                    v341 = v339;
                }
                else
                {
                    v340 = true;
                    v341 = loop_v275;
                }

                loop_v275 = v341;
                if (v340)
                {
                    break;
                }
            }

        }

        struct loop_v342_Type
        {
        };

        [[maybe_unused]] loop_v342_Type loop_v342;
        for (std::size_t v343 = 0; v343 < v269; ++v343)
        {
            const size_t v344 = (static_cast<size_t>(v343) + static_cast<size_t>(1));
            const size_t v345 = (static_cast<size_t>(v269) - static_cast<size_t>(v344));
            const bool v346 = (0 < v345);
            if (v346)
            {
                const float v348 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v349 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v350 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v352 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]);
                const float v353 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]);
                const float v354 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]);
                const size_t v355 = 0;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]) = v352;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]) = v353;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]) = v354;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]) = v348;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]) = v349;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]) = v350;
                [[maybe_unused]] size_t loop_v356;
                loop_v356 = 0;
                for (std::size_t v357 = 0; v357 < 12; ++v357)
                {
                    const size_t v358 = (static_cast<size_t>(loop_v356) * static_cast<size_t>(2));
                    const size_t v359 = (static_cast<size_t>(v358) + static_cast<size_t>(1));
                    const bool v360 = (v359 < v345);
                    bool v421;
                    size_t v422;
                    if (v360)
                    {
                        const size_t v361 = (static_cast<size_t>(v359) + static_cast<size_t>(1));
                        const bool v362 = (v361 < v345);
                        bool v419;
                        size_t v420;
                        if (v362)
                        {
                            const float v365 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v359]);
                            const float v369 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v361]);
                            const bool v371 = (v369 < v365);
                            bool v372;
                            if (v371)
                            {
                                v372 = true;
                            }
                            else
                            {
                                v372 = false;
                            }

                            const bool v373 = (v372 == true);
                            size_t v374;
                            if (v373)
                            {
                                v374 = v361;
                            }
                            else
                            {
                                v374 = v359;
                            }

                            const float v377 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v356]);
                            const float v381 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v374]);
                            const bool v383 = (v381 < v377);
                            bool v384;
                            if (v383)
                            {
                                v384 = true;
                            }
                            else
                            {
                                v384 = false;
                            }

                            const bool v385 = (v384 == true);
                            bool v395;
                            size_t v396;
                            if (v385)
                            {
                                const float v387 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v356]);
                                const float v388 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v356]);
                                const float v389 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v356]);
                                const float v391 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v374]);
                                const float v392 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v374]);
                                const float v393 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v374]);
                                const size_t v394 = loop_v356;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v394]) = v391;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v394]) = v392;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v394]) = v393;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v374]) = v387;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v374]) = v388;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v374]) = v389;
                                v395 = false;
                                v396 = v374;
                            }
                            else
                            {
                                v395 = true;
                                v396 = loop_v356;
                            }

                            v419 = v395;
                            v420 = v396;
                        }
                        else
                        {
                            const float v399 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v356]);
                            const float v403 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v359]);
                            const bool v405 = (v403 < v399);
                            bool v406;
                            if (v405)
                            {
                                v406 = true;
                            }
                            else
                            {
                                v406 = false;
                            }

                            const bool v407 = (v406 == true);
                            bool v417;
                            size_t v418;
                            if (v407)
                            {
                                const float v409 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v356]);
                                const float v410 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v356]);
                                const float v411 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v356]);
                                const float v413 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v359]);
                                const float v414 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v359]);
                                const float v415 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v359]);
                                const size_t v416 = loop_v356;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v416]) = v413;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v416]) = v414;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v416]) = v415;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v359]) = v409;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v359]) = v410;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v359]) = v411;
                                v417 = false;
                                v418 = v359;
                            }
                            else
                            {
                                v417 = true;
                                v418 = loop_v356;
                            }

                            v419 = v417;
                            v420 = v418;
                        }

                        v421 = v419;
                        v422 = v420;
                    }
                    else
                    {
                        v421 = true;
                        v422 = loop_v356;
                    }

                    loop_v356 = v422;
                    if (v421)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v423 = (static_cast<size_t>(v266) / static_cast<size_t>(2));
        struct loop_v424_Type
        {
        };

        [[maybe_unused]] loop_v424_Type loop_v424;
        for (std::size_t v425 = 0; v425 < v423; ++v425)
        {
            const size_t v426 = (static_cast<size_t>(v425) + static_cast<size_t>(1));
            const size_t v427 = (static_cast<size_t>(v423) - static_cast<size_t>(v426));
            [[maybe_unused]] size_t loop_v428;
            loop_v428 = v427;
            for (std::size_t v429 = 0; v429 < 12; ++v429)
            {
                const size_t v430 = (static_cast<size_t>(loop_v428) * static_cast<size_t>(2));
                const size_t v431 = (static_cast<size_t>(v430) + static_cast<size_t>(1));
                const bool v432 = (v431 < v266);
                bool v493;
                size_t v494;
                if (v432)
                {
                    const size_t v433 = (static_cast<size_t>(v431) + static_cast<size_t>(1));
                    const bool v434 = (v433 < v266);
                    bool v491;
                    size_t v492;
                    if (v434)
                    {
                        const float v436 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v431]);
                        const float v440 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v433]);
                        const bool v443 = (v436 < v440);
                        bool v444;
                        if (v443)
                        {
                            v444 = true;
                        }
                        else
                        {
                            v444 = false;
                        }

                        const bool v445 = (v444 == true);
                        size_t v446;
                        if (v445)
                        {
                            v446 = v433;
                        }
                        else
                        {
                            v446 = v431;
                        }

                        const float v448 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v428]);
                        const float v452 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v446]);
                        const bool v455 = (v448 < v452);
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
                        bool v467;
                        size_t v468;
                        if (v457)
                        {
                            const float v459 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v428]);
                            const float v460 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v428]);
                            const float v461 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v428]);
                            const float v463 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v446]);
                            const float v464 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v446]);
                            const float v465 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v446]);
                            const size_t v466 = loop_v428;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v466]) = v463;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v466]) = v464;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v466]) = v465;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v446]) = v459;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v446]) = v460;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v446]) = v461;
                            v467 = false;
                            v468 = v446;
                        }
                        else
                        {
                            v467 = true;
                            v468 = loop_v428;
                        }

                        v491 = v467;
                        v492 = v468;
                    }
                    else
                    {
                        const float v470 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v428]);
                        const float v474 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v431]);
                        const bool v477 = (v470 < v474);
                        bool v478;
                        if (v477)
                        {
                            v478 = true;
                        }
                        else
                        {
                            v478 = false;
                        }

                        const bool v479 = (v478 == true);
                        bool v489;
                        size_t v490;
                        if (v479)
                        {
                            const float v481 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v428]);
                            const float v482 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v428]);
                            const float v483 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v428]);
                            const float v485 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v431]);
                            const float v486 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v431]);
                            const float v487 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v431]);
                            const size_t v488 = loop_v428;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v488]) = v485;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v488]) = v486;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v488]) = v487;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v431]) = v481;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v431]) = v482;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v431]) = v483;
                            v489 = false;
                            v490 = v431;
                        }
                        else
                        {
                            v489 = true;
                            v490 = loop_v428;
                        }

                        v491 = v489;
                        v492 = v490;
                    }

                    v493 = v491;
                    v494 = v492;
                }
                else
                {
                    v493 = true;
                    v494 = loop_v428;
                }

                loop_v428 = v494;
                if (v493)
                {
                    break;
                }
            }

        }

        struct loop_v495_Type
        {
        };

        [[maybe_unused]] loop_v495_Type loop_v495;
        for (std::size_t v496 = 0; v496 < v266; ++v496)
        {
            const size_t v497 = (static_cast<size_t>(v496) + static_cast<size_t>(1));
            const size_t v498 = (static_cast<size_t>(v266) - static_cast<size_t>(v497));
            const bool v499 = (0 < v498);
            if (v499)
            {
                const float v501 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v502 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v503 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v505 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v498]);
                const float v506 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v498]);
                const float v507 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v498]);
                const size_t v508 = 0;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]) = v505;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]) = v506;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]) = v507;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v498]) = v501;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v498]) = v502;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v498]) = v503;
                [[maybe_unused]] size_t loop_v509;
                loop_v509 = 0;
                for (std::size_t v510 = 0; v510 < 12; ++v510)
                {
                    const size_t v511 = (static_cast<size_t>(loop_v509) * static_cast<size_t>(2));
                    const size_t v512 = (static_cast<size_t>(v511) + static_cast<size_t>(1));
                    const bool v513 = (v512 < v498);
                    bool v574;
                    size_t v575;
                    if (v513)
                    {
                        const size_t v514 = (static_cast<size_t>(v512) + static_cast<size_t>(1));
                        const bool v515 = (v514 < v498);
                        bool v572;
                        size_t v573;
                        if (v515)
                        {
                            const float v517 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v512]);
                            const float v521 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v514]);
                            const bool v524 = (v517 < v521);
                            bool v525;
                            if (v524)
                            {
                                v525 = true;
                            }
                            else
                            {
                                v525 = false;
                            }

                            const bool v526 = (v525 == true);
                            size_t v527;
                            if (v526)
                            {
                                v527 = v514;
                            }
                            else
                            {
                                v527 = v512;
                            }

                            const float v529 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v509]);
                            const float v533 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v527]);
                            const bool v536 = (v529 < v533);
                            bool v537;
                            if (v536)
                            {
                                v537 = true;
                            }
                            else
                            {
                                v537 = false;
                            }

                            const bool v538 = (v537 == true);
                            bool v548;
                            size_t v549;
                            if (v538)
                            {
                                const float v540 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v509]);
                                const float v541 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v509]);
                                const float v542 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v509]);
                                const float v544 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v527]);
                                const float v545 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v527]);
                                const float v546 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v527]);
                                const size_t v547 = loop_v509;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v547]) = v544;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v547]) = v545;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v547]) = v546;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v527]) = v540;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v527]) = v541;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v527]) = v542;
                                v548 = false;
                                v549 = v527;
                            }
                            else
                            {
                                v548 = true;
                                v549 = loop_v509;
                            }

                            v572 = v548;
                            v573 = v549;
                        }
                        else
                        {
                            const float v551 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v509]);
                            const float v555 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v512]);
                            const bool v558 = (v551 < v555);
                            bool v559;
                            if (v558)
                            {
                                v559 = true;
                            }
                            else
                            {
                                v559 = false;
                            }

                            const bool v560 = (v559 == true);
                            bool v570;
                            size_t v571;
                            if (v560)
                            {
                                const float v562 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v509]);
                                const float v563 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v509]);
                                const float v564 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v509]);
                                const float v566 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v512]);
                                const float v567 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v512]);
                                const float v568 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v512]);
                                const size_t v569 = loop_v509;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v569]) = v566;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v569]) = v567;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v569]) = v568;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v512]) = v562;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v512]) = v563;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v512]) = v564;
                                v570 = false;
                                v571 = v512;
                            }
                            else
                            {
                                v570 = true;
                                v571 = loop_v509;
                            }

                            v572 = v570;
                            v573 = v571;
                        }

                        v574 = v572;
                        v575 = v573;
                    }
                    else
                    {
                        v574 = true;
                        v575 = loop_v509;
                    }

                    loop_v509 = v575;
                    if (v574)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v576 = (static_cast<size_t>(v267) / static_cast<size_t>(2));
        struct loop_v577_Type
        {
        };

        [[maybe_unused]] loop_v577_Type loop_v577;
        for (std::size_t v578 = 0; v578 < v576; ++v578)
        {
            const size_t v579 = (static_cast<size_t>(v578) + static_cast<size_t>(1));
            const size_t v580 = (static_cast<size_t>(v576) - static_cast<size_t>(v579));
            [[maybe_unused]] size_t loop_v581;
            loop_v581 = v580;
            for (std::size_t v582 = 0; v582 < 12; ++v582)
            {
                const size_t v583 = (static_cast<size_t>(loop_v581) * static_cast<size_t>(2));
                const size_t v584 = (static_cast<size_t>(v583) + static_cast<size_t>(1));
                const bool v585 = (v584 < v267);
                bool v706;
                size_t v707;
                if (v585)
                {
                    const size_t v586 = (static_cast<size_t>(v584) + static_cast<size_t>(1));
                    const bool v587 = (v586 < v267);
                    bool v704;
                    size_t v705;
                    if (v587)
                    {
                        const float v590 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]);
                        const float v600 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v586]);
                        const bool v608 = (v590 < v600);
                        bool v609;
                        if (v608)
                        {
                            v609 = true;
                        }
                        else
                        {
                            v609 = false;
                        }

                        const bool v610 = (v609 == true);
                        size_t v611;
                        if (v610)
                        {
                            v611 = v586;
                        }
                        else
                        {
                            v611 = v584;
                        }

                        const float v614 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                        const float v624 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]);
                        const bool v632 = (v614 < v624);
                        bool v633;
                        if (v632)
                        {
                            v633 = true;
                        }
                        else
                        {
                            v633 = false;
                        }

                        const bool v634 = (v633 == true);
                        bool v656;
                        size_t v657;
                        if (v634)
                        {
                            const float v636 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const float v637 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const float v638 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const float v639 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const float v640 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]));
                            const size_t v641 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]));
                            const float v642 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const float v643 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const size_t v644 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const float v646 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]);
                            const float v647 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]);
                            const float v648 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]);
                            const float v649 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]);
                            const float v650 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]));
                            const size_t v651 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]));
                            const float v652 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]);
                            const float v653 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]);
                            const size_t v654 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]);
                            const size_t v655 = loop_v581;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v655]) = v646;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v655]) = v647;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v655]) = v648;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v655]) = v649;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v655])) = v650;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v655])) = v651;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v655]) = v652;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v655]) = v653;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v655]) = v654;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]) = v636;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]) = v637;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]) = v638;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]) = v639;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611])) = v640;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611])) = v641;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]) = v642;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]) = v643;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v611]) = v644;
                            v656 = false;
                            v657 = v611;
                        }
                        else
                        {
                            v656 = true;
                            v657 = loop_v581;
                        }

                        v704 = v656;
                        v705 = v657;
                    }
                    else
                    {
                        const float v660 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                        const float v670 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]);
                        const bool v678 = (v660 < v670);
                        bool v679;
                        if (v678)
                        {
                            v679 = true;
                        }
                        else
                        {
                            v679 = false;
                        }

                        const bool v680 = (v679 == true);
                        bool v702;
                        size_t v703;
                        if (v680)
                        {
                            const float v682 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const float v683 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const float v684 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const float v685 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const float v686 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]));
                            const size_t v687 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]));
                            const float v688 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const float v689 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const size_t v690 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v581]);
                            const float v692 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]);
                            const float v693 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]);
                            const float v694 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]);
                            const float v695 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]);
                            const float v696 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]));
                            const size_t v697 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]));
                            const float v698 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]);
                            const float v699 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]);
                            const size_t v700 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]);
                            const size_t v701 = loop_v581;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v701]) = v692;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v701]) = v693;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v701]) = v694;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v701]) = v695;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v701])) = v696;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v701])) = v697;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v701]) = v698;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v701]) = v699;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v701]) = v700;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]) = v682;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]) = v683;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]) = v684;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]) = v685;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584])) = v686;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584])) = v687;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]) = v688;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]) = v689;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v584]) = v690;
                            v702 = false;
                            v703 = v584;
                        }
                        else
                        {
                            v702 = true;
                            v703 = loop_v581;
                        }

                        v704 = v702;
                        v705 = v703;
                    }

                    v706 = v704;
                    v707 = v705;
                }
                else
                {
                    v706 = true;
                    v707 = loop_v581;
                }

                loop_v581 = v707;
                if (v706)
                {
                    break;
                }
            }

        }

        struct loop_v708_Type
        {
        };

        [[maybe_unused]] loop_v708_Type loop_v708;
        for (std::size_t v709 = 0; v709 < v267; ++v709)
        {
            const size_t v710 = (static_cast<size_t>(v709) + static_cast<size_t>(1));
            const size_t v711 = (static_cast<size_t>(v267) - static_cast<size_t>(v710));
            const bool v712 = (0 < v711);
            if (v712)
            {
                const float v714 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v715 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v716 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v717 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v718 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v719 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v720 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v721 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v722 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v724 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]);
                const float v725 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]);
                const float v726 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]);
                const float v727 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]);
                const float v728 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]));
                const size_t v729 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]));
                const float v730 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]);
                const float v731 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]);
                const size_t v732 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]);
                const size_t v733 = 0;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v724;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v725;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v726;
                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v727;
                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733])) = v728;
                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733])) = v729;
                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v730;
                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v731;
                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v732;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v714;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v715;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v716;
                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v717;
                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711])) = v718;
                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711])) = v719;
                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v720;
                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v721;
                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v722;
                [[maybe_unused]] size_t loop_v734;
                loop_v734 = 0;
                for (std::size_t v735 = 0; v735 < 12; ++v735)
                {
                    const size_t v736 = (static_cast<size_t>(loop_v734) * static_cast<size_t>(2));
                    const size_t v737 = (static_cast<size_t>(v736) + static_cast<size_t>(1));
                    const bool v738 = (v737 < v711);
                    bool v859;
                    size_t v860;
                    if (v738)
                    {
                        const size_t v739 = (static_cast<size_t>(v737) + static_cast<size_t>(1));
                        const bool v740 = (v739 < v711);
                        bool v857;
                        size_t v858;
                        if (v740)
                        {
                            const float v743 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]);
                            const float v753 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v739]);
                            const bool v761 = (v743 < v753);
                            bool v762;
                            if (v761)
                            {
                                v762 = true;
                            }
                            else
                            {
                                v762 = false;
                            }

                            const bool v763 = (v762 == true);
                            size_t v764;
                            if (v763)
                            {
                                v764 = v739;
                            }
                            else
                            {
                                v764 = v737;
                            }

                            const float v767 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                            const float v777 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]);
                            const bool v785 = (v767 < v777);
                            bool v786;
                            if (v785)
                            {
                                v786 = true;
                            }
                            else
                            {
                                v786 = false;
                            }

                            const bool v787 = (v786 == true);
                            bool v809;
                            size_t v810;
                            if (v787)
                            {
                                const float v789 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const float v790 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const float v791 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const float v792 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const float v793 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]));
                                const size_t v794 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]));
                                const float v795 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const float v796 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const size_t v797 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const float v799 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]);
                                const float v800 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]);
                                const float v801 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]);
                                const float v802 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]);
                                const float v803 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]));
                                const size_t v804 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]));
                                const float v805 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]);
                                const float v806 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]);
                                const size_t v807 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]);
                                const size_t v808 = loop_v734;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v808]) = v799;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v808]) = v800;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v808]) = v801;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v808]) = v802;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v808])) = v803;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v808])) = v804;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v808]) = v805;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v808]) = v806;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v808]) = v807;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]) = v789;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]) = v790;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]) = v791;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]) = v792;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764])) = v793;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764])) = v794;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]) = v795;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]) = v796;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v764]) = v797;
                                v809 = false;
                                v810 = v764;
                            }
                            else
                            {
                                v809 = true;
                                v810 = loop_v734;
                            }

                            v857 = v809;
                            v858 = v810;
                        }
                        else
                        {
                            const float v813 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                            const float v823 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]);
                            const bool v831 = (v813 < v823);
                            bool v832;
                            if (v831)
                            {
                                v832 = true;
                            }
                            else
                            {
                                v832 = false;
                            }

                            const bool v833 = (v832 == true);
                            bool v855;
                            size_t v856;
                            if (v833)
                            {
                                const float v835 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const float v836 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const float v837 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const float v838 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const float v839 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]));
                                const size_t v840 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]));
                                const float v841 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const float v842 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const size_t v843 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v734]);
                                const float v845 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]);
                                const float v846 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]);
                                const float v847 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]);
                                const float v848 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]);
                                const float v849 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]));
                                const size_t v850 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]));
                                const float v851 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]);
                                const float v852 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]);
                                const size_t v853 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]);
                                const size_t v854 = loop_v734;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v854]) = v845;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v854]) = v846;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v854]) = v847;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v854]) = v848;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v854])) = v849;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v854])) = v850;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v854]) = v851;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v854]) = v852;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v854]) = v853;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]) = v835;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]) = v836;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]) = v837;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]) = v838;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737])) = v839;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737])) = v840;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]) = v841;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]) = v842;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v737]) = v843;
                                v855 = false;
                                v856 = v737;
                            }
                            else
                            {
                                v855 = true;
                                v856 = loop_v734;
                            }

                            v857 = v855;
                            v858 = v856;
                        }

                        v859 = v857;
                        v860 = v858;
                    }
                    else
                    {
                        v859 = true;
                        v860 = loop_v734;
                    }

                    loop_v734 = v860;
                    if (v859)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v861_Type
        {
        };

        [[maybe_unused]] loop_v861_Type loop_v861;
        for (std::size_t v862 = 0; v862 < v267; ++v862)
        {
            const float v864 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v862]);
            const float v870 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v862]);
            const float v872 = (1.0f / 0xc00000p-20f);
            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v862]) = v864;
            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v862]) = v870;
            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v862]) = v872;
        }

        struct loop_v873_Type
        {
        };

        [[maybe_unused]] loop_v873_Type loop_v873;
        for (std::size_t v874 = 0; v874 < v266; ++v874)
        {
            const float v875 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v874]);
            const float v876 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v874]);
            const double v878 = static_cast<double>(v875);
            const double v879 = std::log2(v878);
            const float v880 = static_cast<float>(v879);
            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v874]) = v880;
            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v874]) = v876;
            const bool v881 = false;
            state.m_stream.m_vocoder.m_tracker.m_model.m_claimed[v874] = v881;
        }

        SpectralMatcher32::Input v882;
        v882.m_atoms = v267;
        v882.m_peaks = v266;
        SpectralMatcher32::Process(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher, v882);
        struct loop_v883_Type
        {
        };

        [[maybe_unused]] loop_v883_Type loop_v883;
        for (std::size_t v884 = 0; v884 < v267; ++v884)
        {
            const float v885 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]);
            const float v886 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]);
            const float v888 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]);
            const float v889 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]));
            const size_t v890 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]));
            const float v891 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]);
            const float v892 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]);
            const size_t v893 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]);
            const size_t v894 = state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_assignment[v884];
            const bool v895 = (v894 < v266);
            if (v895)
            {
                const float v896 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v894]);
                const float v897 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v894]);
                const float v898 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v894]);
                const float v899 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v894]);
                const bool v900 = true;
                state.m_stream.m_vocoder.m_tracker.m_model.m_claimed[v894] = v900;
                const bool v901 = (v892 <= v897);
                float v902;
                float v903;
                float v904;
                float v905;
                size_t v906;
                if (v901)
                {
                    v902 = v896;
                    v903 = v899;
                    v904 = v898;
                    v905 = 0.0f;
                    v906 = 0;
                }
                else
                {
                    v902 = v885;
                    v903 = v886;
                    v904 = v888;
                    v905 = v889;
                    v906 = v890;
                }

                const float v907 = (v902 - v891);
                const float v908 = (1.0f * v907);
                const float v909 = (v891 + v908);
                const bool v910 = (v892 < v897);
                float v911;
                if (v910)
                {
                    v911 = v19;
                }
                else
                {
                    v911 = v37;
                }

                const float v912 = (v897 - v892);
                const float v913 = (v911 * v912);
                const float v914 = (v892 + v913);
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v902;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v903;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v897;
                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v904;
                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884])) = v905;
                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884])) = v906;
                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v909;
                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v914;
                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v893;
            }
            else
            {
                const float v915 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v884]);
                const float v916 = (v886 + v915);
                struct loop_v917_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v917_Type loop_v917;
                loop_v917.m_fst = false;
                loop_v917.m_snd = 0;
                for (std::size_t v918 = 0; v918 < v266; ++v918)
                {
                    const bool v919 = (loop_v917.m_snd < 256);
                    bool v949;
                    bool v950;
                    size_t v951;
                    if (v919)
                    {
                        const float v920 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[loop_v917.m_snd]);
                        const float v921 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[loop_v917.m_snd]);
                        const bool v922 = (v916 < v920);
                        bool v946;
                        bool v947;
                        size_t v948;
                        if (v922)
                        {
                            v946 = true;
                            v947 = false;
                            v948 = loop_v917.m_snd;
                        }
                        else
                        {
                            const float v923 = (v920 - v886);
                            const bool v924 = (v923 < 0.0f);
                            float v926;
                            if (v924)
                            {
                                const float v925 = (-v923);
                                v926 = v925;
                            }
                            else
                            {
                                v926 = v923;
                            }

                            const bool v927 = (v915 < v926);
                            bool v928;
                            if (v927)
                            {
                                v928 = true;
                            }
                            else
                            {
                                v928 = false;
                            }

                            bool v932;
                            if (v928)
                            {
                                v932 = true;
                            }
                            else
                            {
                                const float v929 = (v921 / v892);
                                const bool v930 = (v929 < 0x83126fp-33f);
                                bool v931;
                                if (v930)
                                {
                                    v931 = true;
                                }
                                else
                                {
                                    v931 = false;
                                }

                                v932 = v931;
                            }

                            const bool v933 = (v932 == true);
                            float v940;
                            if (v933)
                            {
                                const float v934 = (-1.0f);
                                v940 = v934;
                            }
                            else
                            {
                                const bool v935 = (v915 <= 0.0f);
                                float v939;
                                if (v935)
                                {
                                    v939 = v921;
                                }
                                else
                                {
                                    const float v936 = (v926 / v915);
                                    const float v937 = (1.0f - v936);
                                    const float v938 = (v921 * v937);
                                    v939 = v938;
                                }

                                v940 = v939;
                            }

                            const bool v941 = (v892 < v940);
                            bool v943;
                            bool v944;
                            size_t v945;
                            if (v941)
                            {
                                v943 = true;
                                v944 = true;
                                v945 = loop_v917.m_snd;
                            }
                            else
                            {
                                const size_t v942 = (static_cast<size_t>(loop_v917.m_snd) + static_cast<size_t>(1));
                                v943 = false;
                                v944 = false;
                                v945 = v942;
                            }

                            v946 = v943;
                            v947 = v944;
                            v948 = v945;
                        }

                        v949 = v946;
                        v950 = v947;
                        v951 = v948;
                    }
                    else
                    {
                        v949 = true;
                        v950 = false;
                        v951 = loop_v917.m_snd;
                    }

                    loop_v917.m_fst = v950;
                    loop_v917.m_snd = v951;
                    if (v949)
                    {
                        break;
                    }
                }

                const bool v952 = (loop_v917.m_fst == true);
                float v959;
                float v960;
                if (v952)
                {
                    v959 = v891;
                    v960 = 0.0f;
                }
                else
                {
                    const float v953 = (v885 - v891);
                    const float v954 = (1.0f * v953);
                    const float v955 = (v891 + v954);
                    const float v956 = (0.0f - v892);
                    const float v957 = (v37 * v956);
                    const float v958 = (v892 + v957);
                    v959 = v955;
                    v960 = v958;
                }

                const float v961 = 0.0f;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v885;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v886;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v961;
                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v888;
                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884])) = v889;
                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884])) = v890;
                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v959;
                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v960;
                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v884]) = v893;
            }

        }

        [[maybe_unused]] size_t loop_v962;
        loop_v962 = v267;
        for (std::size_t v963 = 0; v963 < v266; ++v963)
        {
            const float v964 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v963]);
            const float v965 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v963]);
            const float v966 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v963]);
            const bool v967 = state.m_stream.m_vocoder.m_tracker.m_model.m_claimed[v963];
            const bool v968 = !v967;
            bool v971;
            if (v968)
            {
                const bool v969 = (0xa7c5acp-40f <= v965);
                bool v970;
                if (v969)
                {
                    v970 = true;
                }
                else
                {
                    v970 = false;
                }

                v971 = v970;
            }
            else
            {
                v971 = false;
            }

            const bool v972 = (v971 == true);
            size_t v989;
            if (v972)
            {
                const bool v973 = (loop_v962 < 512);
                size_t v988;
                if (v973)
                {
                    const float v974 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v963]);
                    const float v975 = (v965 - 0.0f);
                    const float v976 = (v19 * v975);
                    const float v977 = (0.0f + v976);
                    const bool v978 = (0xa7c5acp-40f <= v977);
                    float v982;
                    if (v978)
                    {
                        const float v979 = (v965 - 0.0f);
                        const float v980 = (v19 * v979);
                        const float v981 = (0.0f + v980);
                        v982 = v981;
                    }
                    else
                    {
                        v982 = 0xa7c5acp-40f;
                    }

                    const size_t v983 = loop_v962;
                    const float v984 = 0.0f;
                    const size_t v985 = 0;
                    const size_t v986 = 256;
                    std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v983]) = v964;
                    std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v983]) = v974;
                    std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v983]) = v965;
                    std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v983]) = v966;
                    std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v983])) = v984;
                    std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v983])) = v985;
                    std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v983]) = v964;
                    std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v983]) = v982;
                    std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v983]) = v986;
                    const size_t v987 = (static_cast<size_t>(loop_v962) + static_cast<size_t>(1));
                    v988 = v987;
                }
                else
                {
                    v988 = loop_v962;
                }

                v989 = v988;
            }
            else
            {
                v989 = loop_v962;
            }

            loop_v962 = v989;
        }

        const size_t v990 = (static_cast<size_t>(loop_v962) / static_cast<size_t>(2));
        struct loop_v991_Type
        {
        };

        [[maybe_unused]] loop_v991_Type loop_v991;
        for (std::size_t v992 = 0; v992 < v990; ++v992)
        {
            const size_t v993 = (static_cast<size_t>(v992) + static_cast<size_t>(1));
            const size_t v994 = (static_cast<size_t>(v990) - static_cast<size_t>(v993));
            [[maybe_unused]] size_t loop_v995;
            loop_v995 = v994;
            for (std::size_t v996 = 0; v996 < 12; ++v996)
            {
                const size_t v997 = (static_cast<size_t>(loop_v995) * static_cast<size_t>(2));
                const size_t v998 = (static_cast<size_t>(v997) + static_cast<size_t>(1));
                const bool v999 = (v998 < loop_v962);
                bool v1144;
                size_t v1145;
                if (v999)
                {
                    const size_t v1000 = (static_cast<size_t>(v998) + static_cast<size_t>(1));
                    const bool v1001 = (v1000 < loop_v962);
                    bool v1142;
                    size_t v1143;
                    if (v1001)
                    {
                        const float v1010 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]);
                        const float v1020 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1000]);
                        const double v1022 = static_cast<double>(v1010);
                        const bool v1023 = std::isfinite(v1022);
                        const bool v1024 = (v1023 == true);
                        bool v1031;
                        if (v1024)
                        {
                            const double v1025 = static_cast<double>(v1020);
                            const bool v1026 = std::isfinite(v1025);
                            const bool v1027 = !v1026;
                            bool v1030;
                            if (v1027)
                            {
                                v1030 = true;
                            }
                            else
                            {
                                const bool v1028 = (v1020 < v1010);
                                bool v1029;
                                if (v1028)
                                {
                                    v1029 = true;
                                }
                                else
                                {
                                    v1029 = false;
                                }

                                v1030 = v1029;
                            }

                            v1031 = v1030;
                        }
                        else
                        {
                            v1031 = false;
                        }

                        const bool v1032 = (v1031 == true);
                        size_t v1033;
                        if (v1032)
                        {
                            v1033 = v1000;
                        }
                        else
                        {
                            v1033 = v998;
                        }

                        const float v1042 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                        const float v1052 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]);
                        const double v1054 = static_cast<double>(v1042);
                        const bool v1055 = std::isfinite(v1054);
                        const bool v1056 = (v1055 == true);
                        bool v1063;
                        if (v1056)
                        {
                            const double v1057 = static_cast<double>(v1052);
                            const bool v1058 = std::isfinite(v1057);
                            const bool v1059 = !v1058;
                            bool v1062;
                            if (v1059)
                            {
                                v1062 = true;
                            }
                            else
                            {
                                const bool v1060 = (v1052 < v1042);
                                bool v1061;
                                if (v1060)
                                {
                                    v1061 = true;
                                }
                                else
                                {
                                    v1061 = false;
                                }

                                v1062 = v1061;
                            }

                            v1063 = v1062;
                        }
                        else
                        {
                            v1063 = false;
                        }

                        const bool v1064 = (v1063 == true);
                        bool v1086;
                        size_t v1087;
                        if (v1064)
                        {
                            const float v1066 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const float v1067 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const float v1068 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const float v1069 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const float v1070 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]));
                            const size_t v1071 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]));
                            const float v1072 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const float v1073 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const size_t v1074 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const float v1076 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]);
                            const float v1077 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]);
                            const float v1078 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]);
                            const float v1079 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]);
                            const float v1080 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]));
                            const size_t v1081 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]));
                            const float v1082 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]);
                            const float v1083 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]);
                            const size_t v1084 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]);
                            const size_t v1085 = loop_v995;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1085]) = v1076;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1085]) = v1077;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1085]) = v1078;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1085]) = v1079;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1085])) = v1080;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1085])) = v1081;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1085]) = v1082;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1085]) = v1083;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1085]) = v1084;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]) = v1066;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]) = v1067;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]) = v1068;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]) = v1069;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033])) = v1070;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033])) = v1071;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]) = v1072;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]) = v1073;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1033]) = v1074;
                            v1086 = false;
                            v1087 = v1033;
                        }
                        else
                        {
                            v1086 = true;
                            v1087 = loop_v995;
                        }

                        v1142 = v1086;
                        v1143 = v1087;
                    }
                    else
                    {
                        const float v1096 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                        const float v1106 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]);
                        const double v1108 = static_cast<double>(v1096);
                        const bool v1109 = std::isfinite(v1108);
                        const bool v1110 = (v1109 == true);
                        bool v1117;
                        if (v1110)
                        {
                            const double v1111 = static_cast<double>(v1106);
                            const bool v1112 = std::isfinite(v1111);
                            const bool v1113 = !v1112;
                            bool v1116;
                            if (v1113)
                            {
                                v1116 = true;
                            }
                            else
                            {
                                const bool v1114 = (v1106 < v1096);
                                bool v1115;
                                if (v1114)
                                {
                                    v1115 = true;
                                }
                                else
                                {
                                    v1115 = false;
                                }

                                v1116 = v1115;
                            }

                            v1117 = v1116;
                        }
                        else
                        {
                            v1117 = false;
                        }

                        const bool v1118 = (v1117 == true);
                        bool v1140;
                        size_t v1141;
                        if (v1118)
                        {
                            const float v1120 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const float v1121 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const float v1122 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const float v1123 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const float v1124 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]));
                            const size_t v1125 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]));
                            const float v1126 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const float v1127 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const size_t v1128 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v995]);
                            const float v1130 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]);
                            const float v1131 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]);
                            const float v1132 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]);
                            const float v1133 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]);
                            const float v1134 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]));
                            const size_t v1135 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]));
                            const float v1136 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]);
                            const float v1137 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]);
                            const size_t v1138 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]);
                            const size_t v1139 = loop_v995;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1139]) = v1130;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1139]) = v1131;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1139]) = v1132;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1139]) = v1133;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1139])) = v1134;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1139])) = v1135;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1139]) = v1136;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1139]) = v1137;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1139]) = v1138;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]) = v1120;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]) = v1121;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]) = v1122;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]) = v1123;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998])) = v1124;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998])) = v1125;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]) = v1126;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]) = v1127;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v998]) = v1128;
                            v1140 = false;
                            v1141 = v998;
                        }
                        else
                        {
                            v1140 = true;
                            v1141 = loop_v995;
                        }

                        v1142 = v1140;
                        v1143 = v1141;
                    }

                    v1144 = v1142;
                    v1145 = v1143;
                }
                else
                {
                    v1144 = true;
                    v1145 = loop_v995;
                }

                loop_v995 = v1145;
                if (v1144)
                {
                    break;
                }
            }

        }

        const size_t v1146 = loop_v962;
        struct loop_v1147_Type
        {
        };

        [[maybe_unused]] loop_v1147_Type loop_v1147;
        for (std::size_t v1148 = 0; v1148 < v1146; ++v1148)
        {
            const size_t v1149 = (static_cast<size_t>(v1148) + static_cast<size_t>(1));
            const size_t v1150 = (static_cast<size_t>(loop_v962) - static_cast<size_t>(v1149));
            const bool v1151 = (0 < v1150);
            if (v1151)
            {
                const float v1153 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1154 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1155 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1156 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1157 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v1158 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v1159 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1160 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v1161 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1163 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]);
                const float v1164 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]);
                const float v1165 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]);
                const float v1166 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]);
                const float v1167 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]));
                const size_t v1168 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]));
                const float v1169 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]);
                const float v1170 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]);
                const size_t v1171 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]);
                const size_t v1172 = 0;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1163;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1164;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1165;
                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1166;
                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172])) = v1167;
                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172])) = v1168;
                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1169;
                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1170;
                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1171;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]) = v1153;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]) = v1154;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]) = v1155;
                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]) = v1156;
                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150])) = v1157;
                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150])) = v1158;
                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]) = v1159;
                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]) = v1160;
                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1150]) = v1161;
                [[maybe_unused]] size_t loop_v1173;
                loop_v1173 = 0;
                for (std::size_t v1174 = 0; v1174 < 12; ++v1174)
                {
                    const size_t v1175 = (static_cast<size_t>(loop_v1173) * static_cast<size_t>(2));
                    const size_t v1176 = (static_cast<size_t>(v1175) + static_cast<size_t>(1));
                    const bool v1177 = (v1176 < v1150);
                    bool v1322;
                    size_t v1323;
                    if (v1177)
                    {
                        const size_t v1178 = (static_cast<size_t>(v1176) + static_cast<size_t>(1));
                        const bool v1179 = (v1178 < v1150);
                        bool v1320;
                        size_t v1321;
                        if (v1179)
                        {
                            const float v1188 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]);
                            const float v1198 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1178]);
                            const double v1200 = static_cast<double>(v1188);
                            const bool v1201 = std::isfinite(v1200);
                            const bool v1202 = (v1201 == true);
                            bool v1209;
                            if (v1202)
                            {
                                const double v1203 = static_cast<double>(v1198);
                                const bool v1204 = std::isfinite(v1203);
                                const bool v1205 = !v1204;
                                bool v1208;
                                if (v1205)
                                {
                                    v1208 = true;
                                }
                                else
                                {
                                    const bool v1206 = (v1198 < v1188);
                                    bool v1207;
                                    if (v1206)
                                    {
                                        v1207 = true;
                                    }
                                    else
                                    {
                                        v1207 = false;
                                    }

                                    v1208 = v1207;
                                }

                                v1209 = v1208;
                            }
                            else
                            {
                                v1209 = false;
                            }

                            const bool v1210 = (v1209 == true);
                            size_t v1211;
                            if (v1210)
                            {
                                v1211 = v1178;
                            }
                            else
                            {
                                v1211 = v1176;
                            }

                            const float v1220 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                            const float v1230 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]);
                            const double v1232 = static_cast<double>(v1220);
                            const bool v1233 = std::isfinite(v1232);
                            const bool v1234 = (v1233 == true);
                            bool v1241;
                            if (v1234)
                            {
                                const double v1235 = static_cast<double>(v1230);
                                const bool v1236 = std::isfinite(v1235);
                                const bool v1237 = !v1236;
                                bool v1240;
                                if (v1237)
                                {
                                    v1240 = true;
                                }
                                else
                                {
                                    const bool v1238 = (v1230 < v1220);
                                    bool v1239;
                                    if (v1238)
                                    {
                                        v1239 = true;
                                    }
                                    else
                                    {
                                        v1239 = false;
                                    }

                                    v1240 = v1239;
                                }

                                v1241 = v1240;
                            }
                            else
                            {
                                v1241 = false;
                            }

                            const bool v1242 = (v1241 == true);
                            bool v1264;
                            size_t v1265;
                            if (v1242)
                            {
                                const float v1244 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const float v1245 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const float v1246 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const float v1247 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const float v1248 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]));
                                const size_t v1249 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]));
                                const float v1250 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const float v1251 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const size_t v1252 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const float v1254 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]);
                                const float v1255 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]);
                                const float v1256 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]);
                                const float v1257 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]);
                                const float v1258 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]));
                                const size_t v1259 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]));
                                const float v1260 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]);
                                const float v1261 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]);
                                const size_t v1262 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]);
                                const size_t v1263 = loop_v1173;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1263]) = v1254;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1263]) = v1255;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1263]) = v1256;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1263]) = v1257;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1263])) = v1258;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1263])) = v1259;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1263]) = v1260;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1263]) = v1261;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1263]) = v1262;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]) = v1244;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]) = v1245;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]) = v1246;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]) = v1247;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211])) = v1248;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211])) = v1249;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]) = v1250;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]) = v1251;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1211]) = v1252;
                                v1264 = false;
                                v1265 = v1211;
                            }
                            else
                            {
                                v1264 = true;
                                v1265 = loop_v1173;
                            }

                            v1320 = v1264;
                            v1321 = v1265;
                        }
                        else
                        {
                            const float v1274 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                            const float v1284 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]);
                            const double v1286 = static_cast<double>(v1274);
                            const bool v1287 = std::isfinite(v1286);
                            const bool v1288 = (v1287 == true);
                            bool v1295;
                            if (v1288)
                            {
                                const double v1289 = static_cast<double>(v1284);
                                const bool v1290 = std::isfinite(v1289);
                                const bool v1291 = !v1290;
                                bool v1294;
                                if (v1291)
                                {
                                    v1294 = true;
                                }
                                else
                                {
                                    const bool v1292 = (v1284 < v1274);
                                    bool v1293;
                                    if (v1292)
                                    {
                                        v1293 = true;
                                    }
                                    else
                                    {
                                        v1293 = false;
                                    }

                                    v1294 = v1293;
                                }

                                v1295 = v1294;
                            }
                            else
                            {
                                v1295 = false;
                            }

                            const bool v1296 = (v1295 == true);
                            bool v1318;
                            size_t v1319;
                            if (v1296)
                            {
                                const float v1298 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const float v1299 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const float v1300 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const float v1301 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const float v1302 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]));
                                const size_t v1303 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]));
                                const float v1304 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const float v1305 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const size_t v1306 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1173]);
                                const float v1308 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]);
                                const float v1309 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]);
                                const float v1310 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]);
                                const float v1311 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]);
                                const float v1312 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]));
                                const size_t v1313 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]));
                                const float v1314 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]);
                                const float v1315 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]);
                                const size_t v1316 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]);
                                const size_t v1317 = loop_v1173;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1317]) = v1308;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1317]) = v1309;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1317]) = v1310;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1317]) = v1311;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1317])) = v1312;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1317])) = v1313;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1317]) = v1314;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1317]) = v1315;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1317]) = v1316;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]) = v1298;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]) = v1299;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]) = v1300;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]) = v1301;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176])) = v1302;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176])) = v1303;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]) = v1304;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]) = v1305;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1176]) = v1306;
                                v1318 = false;
                                v1319 = v1176;
                            }
                            else
                            {
                                v1318 = true;
                                v1319 = loop_v1173;
                            }

                            v1320 = v1318;
                            v1321 = v1319;
                        }

                        v1322 = v1320;
                        v1323 = v1321;
                    }
                    else
                    {
                        v1322 = true;
                        v1323 = loop_v1173;
                    }

                    loop_v1173 = v1323;
                    if (v1322)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1324 = (loop_v962 < v1);
        size_t v1325;
        if (v1324)
        {
            v1325 = loop_v962;
        }
        else
        {
            v1325 = v1;
        }

        [[maybe_unused]] size_t loop_v1326;
        loop_v1326 = 0;
        for (std::size_t v1327 = 0; v1327 < v1325; ++v1327)
        {
            const bool v1328 = (loop_v1326 < 256);
            bool v1347;
            size_t v1348;
            if (v1328)
            {
                const float v1336 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1326]);
                const double v1338 = static_cast<double>(v1336);
                const bool v1339 = std::isfinite(v1338);
                bool v1342;
                if (v1339)
                {
                    const bool v1340 = (0xa7c5acp-40f <= v1336);
                    bool v1341;
                    if (v1340)
                    {
                        v1341 = true;
                    }
                    else
                    {
                        v1341 = false;
                    }

                    v1342 = v1341;
                }
                else
                {
                    v1342 = false;
                }

                const bool v1343 = (v1342 == true);
                bool v1345;
                size_t v1346;
                if (v1343)
                {
                    const size_t v1344 = (static_cast<size_t>(loop_v1326) + static_cast<size_t>(1));
                    v1345 = false;
                    v1346 = v1344;
                }
                else
                {
                    v1345 = true;
                    v1346 = loop_v1326;
                }

                v1347 = v1345;
                v1348 = v1346;
            }
            else
            {
                v1347 = true;
                v1348 = loop_v1326;
            }

            loop_v1326 = v1348;
            if (v1347)
            {
                break;
            }
        }

        const size_t v1349 = loop_v1326;
        state.m_stream.m_vocoder.m_tracker.m_model.m_count = v1349;
        std::array<size_t, 256> v1350;
        for (std::size_t v1351 = 0; v1351 < 256; ++v1351)
        {
            v1350[v1351] = 256;
        }

        const size_t v1352 = state.m_stream.m_vocoder.m_tracker.m_model.m_count;
        struct loop_v1353_Type
        {
        };

        [[maybe_unused]] loop_v1353_Type loop_v1353;
        for (std::size_t v1354 = 0; v1354 < v1352; ++v1354)
        {
            const size_t v1355 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1354]);
            const bool v1356 = (v1355 < 256);
            if (v1356)
            {
                v1350[v1355] = v1354;
            }
            else
            {
            }

        }

        struct loop_v1357_Type
        {
        };

        [[maybe_unused]] loop_v1357_Type loop_v1357;
        for (std::size_t v1358 = 0; v1358 < 9; ++v1358)
        {
            const size_t v1359 = std::get<1>(state.m_stream.m_vocoder.m_voices[v1358]);
            const bool v1360 = (v1359 < 256);
            if (v1360)
            {
                const size_t v1361 = v1350[v1359];
                std::array<std::tuple<float, float, float, float, float, float>, 9> v1362;
                for (std::size_t v1363 = 0; v1363 < 9; ++v1363)
                {
                    std::get<0>(v1362[v1363]) = std::get<0>(input.m_controls.m_value[v1363]);
                    std::get<1>(v1362[v1363]) = std::get<1>(input.m_controls.m_value[v1363]);
                    std::get<2>(v1362[v1363]) = std::get<2>(input.m_controls.m_value[v1363]);
                    std::get<3>(v1362[v1363]) = std::get<3>(input.m_controls.m_value[v1363]);
                    std::get<4>(v1362[v1363]) = std::get<4>(input.m_controls.m_value[v1363]);
                    std::get<5>(v1362[v1363]) = std::get<5>(input.m_controls.m_value[v1363]);
                }

                const float v1364 = std::get<0>(v1362[v1358]);
                const float v1365 = std::get<1>(v1362[v1358]);
                const float v1366 = std::get<2>(v1362[v1358]);
                const float v1367 = std::get<3>(v1362[v1358]);
                const float v1368 = std::get<4>(v1362[v1358]);
                const float v1369 = std::get<5>(v1362[v1358]);
                std::get<0>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1358])) = v1364;
                std::get<1>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1358])) = v1365;
                std::get<2>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1358])) = v1366;
                std::get<3>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1358])) = v1367;
                std::get<4>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1358])) = v1368;
                std::get<5>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1358])) = v1369;
                std::get<1>(state.m_stream.m_vocoder.m_voices[v1358]) = v1361;
            }
            else
            {
                std::array<std::tuple<float, float, float, float, float, float>, 9> v1370;
                for (std::size_t v1371 = 0; v1371 < 9; ++v1371)
                {
                    std::get<0>(v1370[v1371]) = std::get<0>(input.m_controls.m_value[v1371]);
                    std::get<1>(v1370[v1371]) = std::get<1>(input.m_controls.m_value[v1371]);
                    std::get<2>(v1370[v1371]) = std::get<2>(input.m_controls.m_value[v1371]);
                    std::get<3>(v1370[v1371]) = std::get<3>(input.m_controls.m_value[v1371]);
                    std::get<4>(v1370[v1371]) = std::get<4>(input.m_controls.m_value[v1371]);
                    std::get<5>(v1370[v1371]) = std::get<5>(input.m_controls.m_value[v1371]);
                }

                const float v1372 = std::get<0>(v1370[v1358]);
                const float v1373 = std::get<1>(v1370[v1358]);
                const float v1374 = std::get<2>(v1370[v1358]);
                const float v1375 = std::get<3>(v1370[v1358]);
                const float v1376 = std::get<4>(v1370[v1358]);
                const float v1377 = std::get<5>(v1370[v1358]);
                const size_t v1378 = 256;
                std::get<0>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1358])) = v1372;
                std::get<1>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1358])) = v1373;
                std::get<2>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1358])) = v1374;
                std::get<3>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1358])) = v1375;
                std::get<4>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1358])) = v1376;
                std::get<5>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1358])) = v1377;
                std::get<1>(state.m_stream.m_vocoder.m_voices[v1358]) = v1378;
            }

        }

    }

};
