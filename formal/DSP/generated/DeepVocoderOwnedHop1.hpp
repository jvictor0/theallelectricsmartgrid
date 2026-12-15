#pragma once

// Generated from SmartGridOne.DeepVocoder.hop1. Do not edit.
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
struct DeepVocoderOwnedHop1
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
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

    };

    template<typename State, typename InputView>
    [[gnu::noinline]] static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        std::array<std::tuple<float, float, float, float, float, float>, 9> v0;
        for (std::size_t v1 = 0; v1 < 9; ++v1)
        {
            std::get<0>(v0[v1]) = std::get<1>(std::get<0>(std::get<0>(state.m_voices[v1])));
            std::get<1>(v0[v1]) = std::get<1>(std::get<3>(std::get<0>(state.m_voices[v1])));
            std::get<2>(v0[v1]) = std::get<1>(std::get<2>(std::get<0>(state.m_voices[v1])));
            std::get<3>(v0[v1]) = std::get<1>(std::get<1>(std::get<0>(state.m_voices[v1])));
            std::get<4>(v0[v1]) = std::get<1>(state.m_voices[v1]);
            std::get<5>(v0[v1]) = std::get<2>(state.m_voices[v1]);
        }

        const bool v2 = (state.m_budget < 257);
        size_t v3;
        if (v2)
        {
            v3 = state.m_budget;
        }
        else
        {
            v3 = 256;
        }

        const float v4 = state.m_tracking.m_up.m_cache.m_mapped;
        const float v5 = state.m_tracking.m_down.m_cache.m_mapped;
        const double v6 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
        const double v7 = (v6 * 0x1fef9db22d0e56p-54);
        const double v8 = static_cast<double>(v4);
        const double v9 = (1.0 / v8);
        const bool v10 = (v7 <= v9);
        double v15;
        if (v10)
        {
            const double v11 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
            const double v12 = (v11 * 0x1fef9db22d0e56p-54);
            v15 = v12;
        }
        else
        {
            const double v13 = static_cast<double>(v4);
            const double v14 = (1.0 / v13);
            v15 = v14;
        }

        const double v16 = (-v15);
        const double v17 = std::exp(v16);
        const double v18 = (1.0 - v17);
        const float v19 = static_cast<float>(v18);
        const double v20 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
        const double v21 = (v20 * 0x1fef9db22d0e56p-54);
        const double v22 = static_cast<double>(v5);
        const double v23 = (1.0 / v22);
        const bool v24 = (v21 <= v23);
        double v29;
        if (v24)
        {
            const double v25 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
            const double v26 = (v25 * 0x1fef9db22d0e56p-54);
            v29 = v26;
        }
        else
        {
            const double v27 = static_cast<double>(v5);
            const double v28 = (1.0 / v27);
            v29 = v28;
        }

        const double v30 = (-v29);
        const double v31 = std::exp(v30);
        const double v32 = (1.0 - v31);
        const float v33 = static_cast<float>(v32);
        const size_t v34 = state.m_stream.m_capture.m_clock.m_hostIndex;
        struct loop_v35_Type
        {
        };

        [[maybe_unused]] loop_v35_Type loop_v35;
        for (std::size_t v36 = 0; v36 < 4096; ++v36)
        {
            const size_t v37 = (static_cast<size_t>(v34) + static_cast<size_t>(v36));
            const bool v38 = (v37 < 4096);
            size_t v40;
            if (v38)
            {
                v40 = v37;
            }
            else
            {
                const size_t v39 = (static_cast<size_t>(v37) - static_cast<size_t>(4096));
                v40 = v39;
            }

            const float v41 = (state.m_stream.m_capture.m_history[v40] * input.m_window.m_value[v36]);
            state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_input.m_table[v36][0] = v41;
        }

        state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.Transform(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_input, state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_workspace);
        const size_t v42 = 0;
        state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_count = v42;
        const size_t v43 = 2048;
        std::array<float, 2048> v44;
        for (std::size_t v45 = 0; v45 < v43; ++v45)
        {
            const float v46 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v45].m_real[0];
            const float v47 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v45].m_real[0];
            const float v48 = (v46 * v47);
            const float v49 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v45].m_imag[0];
            const float v50 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v45].m_imag[0];
            const float v51 = (v49 * v50);
            const float v52 = (v48 + v51);
            const float v53 = std::sqrt(v52);
            v44[v45] = v53;
        }

        struct loop_v54_Type
        {
        };

        [[maybe_unused]] loop_v54_Type loop_v54;
        for (std::size_t v55 = 0; v55 < 2045; ++v55)
        {
            const size_t v56 = (static_cast<size_t>(2046) - static_cast<size_t>(v55));
            const size_t v57 = (static_cast<size_t>(v56) - static_cast<size_t>(1));
            const size_t v58 = (static_cast<size_t>(v56) + static_cast<size_t>(1));
            const bool v59 = (v44[v57] < v44[v56]);
            bool v60;
            if (v59)
            {
                v60 = true;
            }
            else
            {
                v60 = false;
            }

            bool v63;
            if (v60)
            {
                const bool v61 = (v44[v58] <= v44[v56]);
                bool v62;
                if (v61)
                {
                    v62 = true;
                }
                else
                {
                    v62 = false;
                }

                v63 = v62;
            }
            else
            {
                v63 = false;
            }

            bool v66;
            if (v63)
            {
                const bool v64 = (0xd1b717p-37f <= v44[v56]);
                bool v65;
                if (v64)
                {
                    v65 = true;
                }
                else
                {
                    v65 = false;
                }

                v66 = v65;
            }
            else
            {
                v66 = false;
            }

            const bool v67 = (v66 == true);
            if (v67)
            {
                const float v68 = static_cast<float>(v56);
                const bool v69 = (v44[v57] <= 0xbce508p-90f);
                float v70;
                if (v69)
                {
                    v70 = 0xbce508p-90f;
                }
                else
                {
                    v70 = v44[v57];
                }

                const double v71 = static_cast<double>(v70);
                const double v72 = std::log(v71);
                const float v73 = static_cast<float>(v72);
                const bool v74 = (v44[v56] <= 0xbce508p-90f);
                float v75;
                if (v74)
                {
                    v75 = 0xbce508p-90f;
                }
                else
                {
                    v75 = v44[v56];
                }

                const double v76 = static_cast<double>(v75);
                const double v77 = std::log(v76);
                const float v78 = static_cast<float>(v77);
                const bool v79 = (v44[v58] <= 0xbce508p-90f);
                float v80;
                if (v79)
                {
                    v80 = 0xbce508p-90f;
                }
                else
                {
                    v80 = v44[v58];
                }

                const double v81 = static_cast<double>(v80);
                const double v82 = std::log(v81);
                const float v83 = static_cast<float>(v82);
                const float v84 = (0x800000p-22f * v78);
                const float v85 = (v73 - v84);
                const float v86 = (v85 + v83);
                const bool v87 = (v86 < 0.0f);
                float v89;
                if (v87)
                {
                    const float v88 = (-v86);
                    v89 = v88;
                }
                else
                {
                    v89 = v86;
                }

                const bool v90 = (0xdbe6ffp-57f < v89);
                float v94;
                if (v90)
                {
                    const float v91 = (v73 - v83);
                    const float v92 = (0x800000p-24f * v91);
                    const float v93 = (v92 / v86);
                    v94 = v93;
                }
                else
                {
                    v94 = 0.0f;
                }

                const float v95 = (v68 + v94);
                const float v96 = std::floor(v95);
                const double v97 = static_cast<double>(v96);
                const std::int64_t v98 = CodegenInteger::SaturatingFromFloat(v97);
                struct loop_v99_Type
                {
                    struct
                    {
                        float m_real;
                        float m_imag;
                    } m_fst;

                    float m_snd;
                };

                [[maybe_unused]] loop_v99_Type loop_v99;
                loop_v99.m_fst.m_real = 0.0f;
                loop_v99.m_fst.m_imag = 0.0f;
                loop_v99.m_snd = 0.0f;
                for (std::size_t v100 = 0; v100 < 17; ++v100)
                {
                    const bool v101 = (static_cast<std::int64_t>(-8LL) <= v98);
                    bool v102;
                    if (v101)
                    {
                        v102 = true;
                    }
                    else
                    {
                        v102 = false;
                    }

                    bool v117;
                    size_t v118;
                    if (v102)
                    {
                        const bool v103 = (v98 <= static_cast<std::int64_t>(2055LL));
                        bool v104;
                        if (v103)
                        {
                            v104 = true;
                        }
                        else
                        {
                            v104 = false;
                        }

                        bool v115;
                        size_t v116;
                        if (v104)
                        {
                            const std::int64_t v105 = static_cast<std::int64_t>(v100);
                            const std::int64_t v106 = (static_cast<std::int64_t>(v98) + static_cast<std::int64_t>(v105));
                            const std::int64_t v107 = (static_cast<std::int64_t>(v106) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                            const bool v108 = (static_cast<std::int64_t>(0LL) < v107);
                            bool v113;
                            size_t v114;
                            if (v108)
                            {
                                const bool v109 = (v107 < static_cast<std::int64_t>(2048LL));
                                bool v111;
                                size_t v112;
                                if (v109)
                                {
                                    const size_t v110 = static_cast<size_t>(v107);
                                    v111 = true;
                                    v112 = v110;
                                }
                                else
                                {
                                    v111 = false;
                                    v112 = size_t{};
                                }

                                v113 = v111;
                                v114 = v112;
                            }
                            else
                            {
                                v113 = false;
                                v114 = size_t{};
                            }

                            v115 = v113;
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

                    float v163;
                    float v164;
                    float v165;
                    if (v117)
                    {
                        const float v119 = static_cast<float>(v118);
                        const float v120 = (v95 - v119);
                        const float v121 = (v120 + 0x800000p-20f);
                        const float v122 = (v121 * 0x800000p-11f);
                        const float v123 = (v122 / 0x880000p-19f);
                        const double v124 = static_cast<double>(v123);
                        const std::int64_t v125 = CodegenInteger::SaturatingFromFloat(v124);
                        const bool v126 = (v123 <= 0.0f);
                        float v145;
                        float v146;
                        if (v126)
                        {
                            v145 = input.m_kernel.m_value.m_real[0];
                            v146 = input.m_kernel.m_value.m_imag[0];
                        }
                        else
                        {
                            const bool v127 = (static_cast<std::int64_t>(0LL) <= v125);
                            float v143;
                            float v144;
                            if (v127)
                            {
                                const size_t v128 = static_cast<size_t>(v125);
                                const bool v129 = (v128 < 4096);
                                float v141;
                                float v142;
                                if (v129)
                                {
                                    const size_t v130 = (static_cast<size_t>(v128) + static_cast<size_t>(1));
                                    const float v131 = static_cast<float>(v128);
                                    const float v132 = (v123 - v131);
                                    const float v133 = (1.0f - v132);
                                    const float v134 = (input.m_kernel.m_value.m_real[v128] * v133);
                                    const float v135 = (input.m_kernel.m_value.m_real[v130] * v132);
                                    const float v136 = (v134 + v135);
                                    const float v137 = (1.0f - v132);
                                    const float v138 = (input.m_kernel.m_value.m_imag[v128] * v137);
                                    const float v139 = (input.m_kernel.m_value.m_imag[v130] * v132);
                                    const float v140 = (v138 + v139);
                                    v141 = v136;
                                    v142 = v140;
                                }
                                else
                                {
                                    v141 = input.m_kernel.m_value.m_real[4096];
                                    v142 = input.m_kernel.m_value.m_imag[4096];
                                }

                                v143 = v141;
                                v144 = v142;
                            }
                            else
                            {
                                v143 = input.m_kernel.m_value.m_real[0];
                                v144 = input.m_kernel.m_value.m_imag[0];
                            }

                            v145 = v143;
                            v146 = v144;
                        }

                        const float v147 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v118].m_real[0];
                        const float v148 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v118].m_imag[0];
                        const float v149 = (v145 * v147);
                        const float v150 = (-v146);
                        const float v151 = (v150 * v148);
                        const float v152 = (v149 - v151);
                        const float v153 = (v145 * v148);
                        const float v154 = (-v146);
                        const float v155 = (v154 * v147);
                        const float v156 = (v153 + v155);
                        const float v157 = (loop_v99.m_fst.m_real + v152);
                        const float v158 = (loop_v99.m_fst.m_imag + v156);
                        const float v159 = (v145 * v145);
                        const float v160 = (v146 * v146);
                        const float v161 = (v159 + v160);
                        const float v162 = (loop_v99.m_snd + v161);
                        v163 = v157;
                        v164 = v158;
                        v165 = v162;
                    }
                    else
                    {
                        v163 = loop_v99.m_fst.m_real;
                        v164 = loop_v99.m_fst.m_imag;
                        v165 = loop_v99.m_snd;
                    }

                    loop_v99.m_fst.m_real = v163;
                    loop_v99.m_fst.m_imag = v164;
                    loop_v99.m_snd = v165;
                }

                const bool v166 = (0.0f < loop_v99.m_snd);
                if (v166)
                {
                    const float v167 = (loop_v99.m_fst.m_real / loop_v99.m_snd);
                    const float v168 = (loop_v99.m_fst.m_imag / loop_v99.m_snd);
                    const float v169 = (v95 / 0x800000p-11f);
                    const float v170 = (v167 * v167);
                    const float v171 = (v168 * v168);
                    const float v172 = (v170 + v171);
                    const float v173 = std::sqrt(v172);
                    const float v174 = (0x800000p-24f * v173);
                    const float v175 = (Math::ATan2(v168, v167) / 0xC90FDBp-21f);
                    const float v176 = std::floor(v95);
                    const double v177 = static_cast<double>(v176);
                    const std::int64_t v178 = CodegenInteger::SaturatingFromFloat(v177);
                    const float v179 = (0x800000p-22f * v174);
                    const float v180 = (v175 + 0x800000p-24f);
                    const float v181 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v180))[0];
                    const float v182 = (v179 * v181);
                    const float v183 = (0x800000p-22f * v174);
                    const float v184 = (v175 + 0x800000p-24f);
                    const float v185 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v184))[0];
                    const float v186 = (v183 * v185);
                    struct loop_v187_Type
                    {
                    };

                    [[maybe_unused]] loop_v187_Type loop_v187;
                    for (std::size_t v188 = 0; v188 < 17; ++v188)
                    {
                        const bool v189 = (static_cast<std::int64_t>(-8LL) <= v178);
                        bool v190;
                        if (v189)
                        {
                            v190 = true;
                        }
                        else
                        {
                            v190 = false;
                        }

                        bool v205;
                        size_t v206;
                        if (v190)
                        {
                            const bool v191 = (v178 <= static_cast<std::int64_t>(2055LL));
                            bool v192;
                            if (v191)
                            {
                                v192 = true;
                            }
                            else
                            {
                                v192 = false;
                            }

                            bool v203;
                            size_t v204;
                            if (v192)
                            {
                                const std::int64_t v193 = static_cast<std::int64_t>(v188);
                                const std::int64_t v194 = (static_cast<std::int64_t>(v178) + static_cast<std::int64_t>(v193));
                                const std::int64_t v195 = (static_cast<std::int64_t>(v194) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v196 = (static_cast<std::int64_t>(0LL) < v195);
                                bool v201;
                                size_t v202;
                                if (v196)
                                {
                                    const bool v197 = (v195 < static_cast<std::int64_t>(2048LL));
                                    bool v199;
                                    size_t v200;
                                    if (v197)
                                    {
                                        const size_t v198 = static_cast<size_t>(v195);
                                        v199 = true;
                                        v200 = v198;
                                    }
                                    else
                                    {
                                        v199 = false;
                                        v200 = size_t{};
                                    }

                                    v201 = v199;
                                    v202 = v200;
                                }
                                else
                                {
                                    v201 = false;
                                    v202 = size_t{};
                                }

                                v203 = v201;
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

                        if (v205)
                        {
                            const float v207 = static_cast<float>(v206);
                            const float v208 = (v95 - v207);
                            const float v209 = (v208 + 0x800000p-20f);
                            const float v210 = (v209 * 0x800000p-11f);
                            const float v211 = (v210 / 0x880000p-19f);
                            const double v212 = static_cast<double>(v211);
                            const std::int64_t v213 = CodegenInteger::SaturatingFromFloat(v212);
                            const bool v214 = (v211 <= 0.0f);
                            float v233;
                            float v234;
                            if (v214)
                            {
                                v233 = input.m_kernel.m_value.m_real[0];
                                v234 = input.m_kernel.m_value.m_imag[0];
                            }
                            else
                            {
                                const bool v215 = (static_cast<std::int64_t>(0LL) <= v213);
                                float v231;
                                float v232;
                                if (v215)
                                {
                                    const size_t v216 = static_cast<size_t>(v213);
                                    const bool v217 = (v216 < 4096);
                                    float v229;
                                    float v230;
                                    if (v217)
                                    {
                                        const size_t v218 = (static_cast<size_t>(v216) + static_cast<size_t>(1));
                                        const float v219 = static_cast<float>(v216);
                                        const float v220 = (v211 - v219);
                                        const float v221 = (1.0f - v220);
                                        const float v222 = (input.m_kernel.m_value.m_real[v216] * v221);
                                        const float v223 = (input.m_kernel.m_value.m_real[v218] * v220);
                                        const float v224 = (v222 + v223);
                                        const float v225 = (1.0f - v220);
                                        const float v226 = (input.m_kernel.m_value.m_imag[v216] * v225);
                                        const float v227 = (input.m_kernel.m_value.m_imag[v218] * v220);
                                        const float v228 = (v226 + v227);
                                        v229 = v224;
                                        v230 = v228;
                                    }
                                    else
                                    {
                                        v229 = input.m_kernel.m_value.m_real[4096];
                                        v230 = input.m_kernel.m_value.m_imag[4096];
                                    }

                                    v231 = v229;
                                    v232 = v230;
                                }
                                else
                                {
                                    v231 = input.m_kernel.m_value.m_real[0];
                                    v232 = input.m_kernel.m_value.m_imag[0];
                                }

                                v233 = v231;
                                v234 = v232;
                            }

                            const float v235 = (v182 * v233);
                            const float v236 = (v186 * v234);
                            const float v237 = (v235 - v236);
                            const float v238 = (v182 * v234);
                            const float v239 = (v186 * v233);
                            const float v240 = (v238 + v239);
                            const float v241 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v206].m_real[0];
                            const float v242 = (v241 + v237);
                            state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v206].m_real[0] = v242;
                            const float v243 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v206].m_imag[0];
                            const float v244 = (v243 + v240);
                            state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_components[v206].m_imag[0] = v244;
                        }
                        else
                        {
                        }

                    }

                    const size_t v245 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_count;
                    const bool v246 = (v245 < 1023);
                    if (v246)
                    {
                        std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v245]) = v169;
                        std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v245]) = v174;
                        std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v245]) = v175;
                        const size_t v247 = (static_cast<size_t>(v245) + static_cast<size_t>(1));
                        state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_count = v247;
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

        const size_t v248 = state.m_stream.m_vocoder.m_tracker.m_model.m_count;
        struct loop_v249_Type
        {
        };

        [[maybe_unused]] loop_v249_Type loop_v249;
        for (std::size_t v250 = 0; v250 < v248; ++v250)
        {
            const float v251 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]);
            const float v252 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]);
            const float v253 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]);
            const float v254 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]);
            const float v255 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]));
            const size_t v256 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]));
            const float v257 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]);
            const float v258 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]);
            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]) = v251;
            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]) = v252;
            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]) = v253;
            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]) = v254;
            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250])) = v255;
            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250])) = v256;
            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]) = v257;
            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]) = v258;
            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v250]) = v250;
        }

        const size_t v260 = state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_count;
        const bool v261 = (v260 < v3);
        size_t v262;
        if (v261)
        {
            v262 = v260;
        }
        else
        {
            v262 = v3;
        }

        const size_t v263 = state.m_stream.m_vocoder.m_tracker.m_model.m_count;
        const bool v264 = (v3 < v260);
        size_t v265;
        if (v264)
        {
            v265 = v260;
        }
        else
        {
            v265 = 0;
        }

        const size_t v266 = (static_cast<size_t>(v265) / static_cast<size_t>(2));
        struct loop_v267_Type
        {
        };

        [[maybe_unused]] loop_v267_Type loop_v267;
        for (std::size_t v268 = 0; v268 < v266; ++v268)
        {
            const size_t v269 = (static_cast<size_t>(v268) + static_cast<size_t>(1));
            const size_t v270 = (static_cast<size_t>(v266) - static_cast<size_t>(v269));
            [[maybe_unused]] size_t loop_v271;
            loop_v271 = v270;
            for (std::size_t v272 = 0; v272 < 12; ++v272)
            {
                const size_t v273 = (static_cast<size_t>(loop_v271) * static_cast<size_t>(2));
                const size_t v274 = (static_cast<size_t>(v273) + static_cast<size_t>(1));
                const bool v275 = (v274 < v265);
                bool v336;
                size_t v337;
                if (v275)
                {
                    const size_t v276 = (static_cast<size_t>(v274) + static_cast<size_t>(1));
                    const bool v277 = (v276 < v265);
                    bool v334;
                    size_t v335;
                    if (v277)
                    {
                        const float v280 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]);
                        const float v284 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v276]);
                        const bool v286 = (v284 < v280);
                        bool v287;
                        if (v286)
                        {
                            v287 = true;
                        }
                        else
                        {
                            v287 = false;
                        }

                        const bool v288 = (v287 == true);
                        size_t v289;
                        if (v288)
                        {
                            v289 = v276;
                        }
                        else
                        {
                            v289 = v274;
                        }

                        const float v292 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v271]);
                        const float v296 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v289]);
                        const bool v298 = (v296 < v292);
                        bool v299;
                        if (v298)
                        {
                            v299 = true;
                        }
                        else
                        {
                            v299 = false;
                        }

                        const bool v300 = (v299 == true);
                        bool v310;
                        size_t v311;
                        if (v300)
                        {
                            const float v302 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v271]);
                            const float v303 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v271]);
                            const float v304 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v271]);
                            const float v306 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v289]);
                            const float v307 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v289]);
                            const float v308 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v289]);
                            const size_t v309 = loop_v271;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v309]) = v306;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v309]) = v307;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v309]) = v308;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v289]) = v302;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v289]) = v303;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v289]) = v304;
                            v310 = false;
                            v311 = v289;
                        }
                        else
                        {
                            v310 = true;
                            v311 = loop_v271;
                        }

                        v334 = v310;
                        v335 = v311;
                    }
                    else
                    {
                        const float v314 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v271]);
                        const float v318 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]);
                        const bool v320 = (v318 < v314);
                        bool v321;
                        if (v320)
                        {
                            v321 = true;
                        }
                        else
                        {
                            v321 = false;
                        }

                        const bool v322 = (v321 == true);
                        bool v332;
                        size_t v333;
                        if (v322)
                        {
                            const float v324 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v271]);
                            const float v325 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v271]);
                            const float v326 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v271]);
                            const float v328 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]);
                            const float v329 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]);
                            const float v330 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]);
                            const size_t v331 = loop_v271;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v331]) = v328;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v331]) = v329;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v331]) = v330;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]) = v324;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]) = v325;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v274]) = v326;
                            v332 = false;
                            v333 = v274;
                        }
                        else
                        {
                            v332 = true;
                            v333 = loop_v271;
                        }

                        v334 = v332;
                        v335 = v333;
                    }

                    v336 = v334;
                    v337 = v335;
                }
                else
                {
                    v336 = true;
                    v337 = loop_v271;
                }

                loop_v271 = v337;
                if (v336)
                {
                    break;
                }
            }

        }

        struct loop_v338_Type
        {
        };

        [[maybe_unused]] loop_v338_Type loop_v338;
        for (std::size_t v339 = 0; v339 < v265; ++v339)
        {
            const size_t v340 = (static_cast<size_t>(v339) + static_cast<size_t>(1));
            const size_t v341 = (static_cast<size_t>(v265) - static_cast<size_t>(v340));
            const bool v342 = (0 < v341);
            if (v342)
            {
                const float v344 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v345 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v346 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v348 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v341]);
                const float v349 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v341]);
                const float v350 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v341]);
                const size_t v351 = 0;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v351]) = v348;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v351]) = v349;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v351]) = v350;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v341]) = v344;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v341]) = v345;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v341]) = v346;
                [[maybe_unused]] size_t loop_v352;
                loop_v352 = 0;
                for (std::size_t v353 = 0; v353 < 12; ++v353)
                {
                    const size_t v354 = (static_cast<size_t>(loop_v352) * static_cast<size_t>(2));
                    const size_t v355 = (static_cast<size_t>(v354) + static_cast<size_t>(1));
                    const bool v356 = (v355 < v341);
                    bool v417;
                    size_t v418;
                    if (v356)
                    {
                        const size_t v357 = (static_cast<size_t>(v355) + static_cast<size_t>(1));
                        const bool v358 = (v357 < v341);
                        bool v415;
                        size_t v416;
                        if (v358)
                        {
                            const float v361 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]);
                            const float v365 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v357]);
                            const bool v367 = (v365 < v361);
                            bool v368;
                            if (v367)
                            {
                                v368 = true;
                            }
                            else
                            {
                                v368 = false;
                            }

                            const bool v369 = (v368 == true);
                            size_t v370;
                            if (v369)
                            {
                                v370 = v357;
                            }
                            else
                            {
                                v370 = v355;
                            }

                            const float v373 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v352]);
                            const float v377 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v370]);
                            const bool v379 = (v377 < v373);
                            bool v380;
                            if (v379)
                            {
                                v380 = true;
                            }
                            else
                            {
                                v380 = false;
                            }

                            const bool v381 = (v380 == true);
                            bool v391;
                            size_t v392;
                            if (v381)
                            {
                                const float v383 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v352]);
                                const float v384 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v352]);
                                const float v385 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v352]);
                                const float v387 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v370]);
                                const float v388 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v370]);
                                const float v389 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v370]);
                                const size_t v390 = loop_v352;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v390]) = v387;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v390]) = v388;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v390]) = v389;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v370]) = v383;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v370]) = v384;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v370]) = v385;
                                v391 = false;
                                v392 = v370;
                            }
                            else
                            {
                                v391 = true;
                                v392 = loop_v352;
                            }

                            v415 = v391;
                            v416 = v392;
                        }
                        else
                        {
                            const float v395 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v352]);
                            const float v399 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]);
                            const bool v401 = (v399 < v395);
                            bool v402;
                            if (v401)
                            {
                                v402 = true;
                            }
                            else
                            {
                                v402 = false;
                            }

                            const bool v403 = (v402 == true);
                            bool v413;
                            size_t v414;
                            if (v403)
                            {
                                const float v405 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v352]);
                                const float v406 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v352]);
                                const float v407 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v352]);
                                const float v409 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]);
                                const float v410 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]);
                                const float v411 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]);
                                const size_t v412 = loop_v352;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v412]) = v409;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v412]) = v410;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v412]) = v411;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]) = v405;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]) = v406;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]) = v407;
                                v413 = false;
                                v414 = v355;
                            }
                            else
                            {
                                v413 = true;
                                v414 = loop_v352;
                            }

                            v415 = v413;
                            v416 = v414;
                        }

                        v417 = v415;
                        v418 = v416;
                    }
                    else
                    {
                        v417 = true;
                        v418 = loop_v352;
                    }

                    loop_v352 = v418;
                    if (v417)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v419 = (static_cast<size_t>(v262) / static_cast<size_t>(2));
        struct loop_v420_Type
        {
        };

        [[maybe_unused]] loop_v420_Type loop_v420;
        for (std::size_t v421 = 0; v421 < v419; ++v421)
        {
            const size_t v422 = (static_cast<size_t>(v421) + static_cast<size_t>(1));
            const size_t v423 = (static_cast<size_t>(v419) - static_cast<size_t>(v422));
            [[maybe_unused]] size_t loop_v424;
            loop_v424 = v423;
            for (std::size_t v425 = 0; v425 < 12; ++v425)
            {
                const size_t v426 = (static_cast<size_t>(loop_v424) * static_cast<size_t>(2));
                const size_t v427 = (static_cast<size_t>(v426) + static_cast<size_t>(1));
                const bool v428 = (v427 < v262);
                bool v489;
                size_t v490;
                if (v428)
                {
                    const size_t v429 = (static_cast<size_t>(v427) + static_cast<size_t>(1));
                    const bool v430 = (v429 < v262);
                    bool v487;
                    size_t v488;
                    if (v430)
                    {
                        const float v432 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v427]);
                        const float v436 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v429]);
                        const bool v439 = (v432 < v436);
                        bool v440;
                        if (v439)
                        {
                            v440 = true;
                        }
                        else
                        {
                            v440 = false;
                        }

                        const bool v441 = (v440 == true);
                        size_t v442;
                        if (v441)
                        {
                            v442 = v429;
                        }
                        else
                        {
                            v442 = v427;
                        }

                        const float v444 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v424]);
                        const float v448 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v442]);
                        const bool v451 = (v444 < v448);
                        bool v452;
                        if (v451)
                        {
                            v452 = true;
                        }
                        else
                        {
                            v452 = false;
                        }

                        const bool v453 = (v452 == true);
                        bool v463;
                        size_t v464;
                        if (v453)
                        {
                            const float v455 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v424]);
                            const float v456 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v424]);
                            const float v457 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v424]);
                            const float v459 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v442]);
                            const float v460 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v442]);
                            const float v461 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v442]);
                            const size_t v462 = loop_v424;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v462]) = v459;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v462]) = v460;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v462]) = v461;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v442]) = v455;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v442]) = v456;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v442]) = v457;
                            v463 = false;
                            v464 = v442;
                        }
                        else
                        {
                            v463 = true;
                            v464 = loop_v424;
                        }

                        v487 = v463;
                        v488 = v464;
                    }
                    else
                    {
                        const float v466 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v424]);
                        const float v470 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v427]);
                        const bool v473 = (v466 < v470);
                        bool v474;
                        if (v473)
                        {
                            v474 = true;
                        }
                        else
                        {
                            v474 = false;
                        }

                        const bool v475 = (v474 == true);
                        bool v485;
                        size_t v486;
                        if (v475)
                        {
                            const float v477 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v424]);
                            const float v478 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v424]);
                            const float v479 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v424]);
                            const float v481 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v427]);
                            const float v482 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v427]);
                            const float v483 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v427]);
                            const size_t v484 = loop_v424;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v484]) = v481;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v484]) = v482;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v484]) = v483;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v427]) = v477;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v427]) = v478;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v427]) = v479;
                            v485 = false;
                            v486 = v427;
                        }
                        else
                        {
                            v485 = true;
                            v486 = loop_v424;
                        }

                        v487 = v485;
                        v488 = v486;
                    }

                    v489 = v487;
                    v490 = v488;
                }
                else
                {
                    v489 = true;
                    v490 = loop_v424;
                }

                loop_v424 = v490;
                if (v489)
                {
                    break;
                }
            }

        }

        struct loop_v491_Type
        {
        };

        [[maybe_unused]] loop_v491_Type loop_v491;
        for (std::size_t v492 = 0; v492 < v262; ++v492)
        {
            const size_t v493 = (static_cast<size_t>(v492) + static_cast<size_t>(1));
            const size_t v494 = (static_cast<size_t>(v262) - static_cast<size_t>(v493));
            const bool v495 = (0 < v494);
            if (v495)
            {
                const float v497 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v498 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v499 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v501 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v494]);
                const float v502 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v494]);
                const float v503 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v494]);
                const size_t v504 = 0;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v504]) = v501;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v504]) = v502;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v504]) = v503;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v494]) = v497;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v494]) = v498;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v494]) = v499;
                [[maybe_unused]] size_t loop_v505;
                loop_v505 = 0;
                for (std::size_t v506 = 0; v506 < 12; ++v506)
                {
                    const size_t v507 = (static_cast<size_t>(loop_v505) * static_cast<size_t>(2));
                    const size_t v508 = (static_cast<size_t>(v507) + static_cast<size_t>(1));
                    const bool v509 = (v508 < v494);
                    bool v570;
                    size_t v571;
                    if (v509)
                    {
                        const size_t v510 = (static_cast<size_t>(v508) + static_cast<size_t>(1));
                        const bool v511 = (v510 < v494);
                        bool v568;
                        size_t v569;
                        if (v511)
                        {
                            const float v513 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]);
                            const float v517 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v510]);
                            const bool v520 = (v513 < v517);
                            bool v521;
                            if (v520)
                            {
                                v521 = true;
                            }
                            else
                            {
                                v521 = false;
                            }

                            const bool v522 = (v521 == true);
                            size_t v523;
                            if (v522)
                            {
                                v523 = v510;
                            }
                            else
                            {
                                v523 = v508;
                            }

                            const float v525 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v505]);
                            const float v529 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v523]);
                            const bool v532 = (v525 < v529);
                            bool v533;
                            if (v532)
                            {
                                v533 = true;
                            }
                            else
                            {
                                v533 = false;
                            }

                            const bool v534 = (v533 == true);
                            bool v544;
                            size_t v545;
                            if (v534)
                            {
                                const float v536 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v505]);
                                const float v537 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v505]);
                                const float v538 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v505]);
                                const float v540 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v523]);
                                const float v541 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v523]);
                                const float v542 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v523]);
                                const size_t v543 = loop_v505;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v543]) = v540;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v543]) = v541;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v543]) = v542;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v523]) = v536;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v523]) = v537;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v523]) = v538;
                                v544 = false;
                                v545 = v523;
                            }
                            else
                            {
                                v544 = true;
                                v545 = loop_v505;
                            }

                            v568 = v544;
                            v569 = v545;
                        }
                        else
                        {
                            const float v547 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v505]);
                            const float v551 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]);
                            const bool v554 = (v547 < v551);
                            bool v555;
                            if (v554)
                            {
                                v555 = true;
                            }
                            else
                            {
                                v555 = false;
                            }

                            const bool v556 = (v555 == true);
                            bool v566;
                            size_t v567;
                            if (v556)
                            {
                                const float v558 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v505]);
                                const float v559 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v505]);
                                const float v560 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v505]);
                                const float v562 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]);
                                const float v563 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]);
                                const float v564 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]);
                                const size_t v565 = loop_v505;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v565]) = v562;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v565]) = v563;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v565]) = v564;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]) = v558;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]) = v559;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]) = v560;
                                v566 = false;
                                v567 = v508;
                            }
                            else
                            {
                                v566 = true;
                                v567 = loop_v505;
                            }

                            v568 = v566;
                            v569 = v567;
                        }

                        v570 = v568;
                        v571 = v569;
                    }
                    else
                    {
                        v570 = true;
                        v571 = loop_v505;
                    }

                    loop_v505 = v571;
                    if (v570)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v572 = (static_cast<size_t>(v263) / static_cast<size_t>(2));
        struct loop_v573_Type
        {
        };

        [[maybe_unused]] loop_v573_Type loop_v573;
        for (std::size_t v574 = 0; v574 < v572; ++v574)
        {
            const size_t v575 = (static_cast<size_t>(v574) + static_cast<size_t>(1));
            const size_t v576 = (static_cast<size_t>(v572) - static_cast<size_t>(v575));
            [[maybe_unused]] size_t loop_v577;
            loop_v577 = v576;
            for (std::size_t v578 = 0; v578 < 12; ++v578)
            {
                const size_t v579 = (static_cast<size_t>(loop_v577) * static_cast<size_t>(2));
                const size_t v580 = (static_cast<size_t>(v579) + static_cast<size_t>(1));
                const bool v581 = (v580 < v263);
                bool v702;
                size_t v703;
                if (v581)
                {
                    const size_t v582 = (static_cast<size_t>(v580) + static_cast<size_t>(1));
                    const bool v583 = (v582 < v263);
                    bool v700;
                    size_t v701;
                    if (v583)
                    {
                        const float v586 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]);
                        const float v596 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v582]);
                        const bool v604 = (v586 < v596);
                        bool v605;
                        if (v604)
                        {
                            v605 = true;
                        }
                        else
                        {
                            v605 = false;
                        }

                        const bool v606 = (v605 == true);
                        size_t v607;
                        if (v606)
                        {
                            v607 = v582;
                        }
                        else
                        {
                            v607 = v580;
                        }

                        const float v610 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                        const float v620 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]);
                        const bool v628 = (v610 < v620);
                        bool v629;
                        if (v628)
                        {
                            v629 = true;
                        }
                        else
                        {
                            v629 = false;
                        }

                        const bool v630 = (v629 == true);
                        bool v652;
                        size_t v653;
                        if (v630)
                        {
                            const float v632 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const float v633 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const float v634 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const float v635 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const float v636 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]));
                            const size_t v637 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]));
                            const float v638 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const float v639 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const size_t v640 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const float v642 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]);
                            const float v643 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]);
                            const float v644 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]);
                            const float v645 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]);
                            const float v646 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]));
                            const size_t v647 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]));
                            const float v648 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]);
                            const float v649 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]);
                            const size_t v650 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]);
                            const size_t v651 = loop_v577;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v651]) = v642;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v651]) = v643;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v651]) = v644;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v651]) = v645;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v651])) = v646;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v651])) = v647;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v651]) = v648;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v651]) = v649;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v651]) = v650;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]) = v632;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]) = v633;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]) = v634;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]) = v635;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607])) = v636;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607])) = v637;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]) = v638;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]) = v639;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v607]) = v640;
                            v652 = false;
                            v653 = v607;
                        }
                        else
                        {
                            v652 = true;
                            v653 = loop_v577;
                        }

                        v700 = v652;
                        v701 = v653;
                    }
                    else
                    {
                        const float v656 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                        const float v666 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]);
                        const bool v674 = (v656 < v666);
                        bool v675;
                        if (v674)
                        {
                            v675 = true;
                        }
                        else
                        {
                            v675 = false;
                        }

                        const bool v676 = (v675 == true);
                        bool v698;
                        size_t v699;
                        if (v676)
                        {
                            const float v678 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const float v679 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const float v680 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const float v681 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const float v682 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]));
                            const size_t v683 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]));
                            const float v684 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const float v685 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const size_t v686 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v577]);
                            const float v688 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]);
                            const float v689 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]);
                            const float v690 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]);
                            const float v691 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]);
                            const float v692 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]));
                            const size_t v693 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]));
                            const float v694 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]);
                            const float v695 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]);
                            const size_t v696 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]);
                            const size_t v697 = loop_v577;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v697]) = v688;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v697]) = v689;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v697]) = v690;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v697]) = v691;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v697])) = v692;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v697])) = v693;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v697]) = v694;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v697]) = v695;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v697]) = v696;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]) = v678;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]) = v679;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]) = v680;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]) = v681;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580])) = v682;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580])) = v683;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]) = v684;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]) = v685;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v580]) = v686;
                            v698 = false;
                            v699 = v580;
                        }
                        else
                        {
                            v698 = true;
                            v699 = loop_v577;
                        }

                        v700 = v698;
                        v701 = v699;
                    }

                    v702 = v700;
                    v703 = v701;
                }
                else
                {
                    v702 = true;
                    v703 = loop_v577;
                }

                loop_v577 = v703;
                if (v702)
                {
                    break;
                }
            }

        }

        struct loop_v704_Type
        {
        };

        [[maybe_unused]] loop_v704_Type loop_v704;
        for (std::size_t v705 = 0; v705 < v263; ++v705)
        {
            const size_t v706 = (static_cast<size_t>(v705) + static_cast<size_t>(1));
            const size_t v707 = (static_cast<size_t>(v263) - static_cast<size_t>(v706));
            const bool v708 = (0 < v707);
            if (v708)
            {
                const float v710 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v711 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v712 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v713 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v714 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v715 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v716 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v717 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v718 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v720 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]);
                const float v721 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]);
                const float v722 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]);
                const float v723 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]);
                const float v724 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]));
                const size_t v725 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]));
                const float v726 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]);
                const float v727 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]);
                const size_t v728 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]);
                const size_t v729 = 0;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v729]) = v720;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v729]) = v721;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v729]) = v722;
                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v729]) = v723;
                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v729])) = v724;
                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v729])) = v725;
                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v729]) = v726;
                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v729]) = v727;
                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v729]) = v728;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]) = v710;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]) = v711;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]) = v712;
                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]) = v713;
                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707])) = v714;
                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707])) = v715;
                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]) = v716;
                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]) = v717;
                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v707]) = v718;
                [[maybe_unused]] size_t loop_v730;
                loop_v730 = 0;
                for (std::size_t v731 = 0; v731 < 12; ++v731)
                {
                    const size_t v732 = (static_cast<size_t>(loop_v730) * static_cast<size_t>(2));
                    const size_t v733 = (static_cast<size_t>(v732) + static_cast<size_t>(1));
                    const bool v734 = (v733 < v707);
                    bool v855;
                    size_t v856;
                    if (v734)
                    {
                        const size_t v735 = (static_cast<size_t>(v733) + static_cast<size_t>(1));
                        const bool v736 = (v735 < v707);
                        bool v853;
                        size_t v854;
                        if (v736)
                        {
                            const float v739 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]);
                            const float v749 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v735]);
                            const bool v757 = (v739 < v749);
                            bool v758;
                            if (v757)
                            {
                                v758 = true;
                            }
                            else
                            {
                                v758 = false;
                            }

                            const bool v759 = (v758 == true);
                            size_t v760;
                            if (v759)
                            {
                                v760 = v735;
                            }
                            else
                            {
                                v760 = v733;
                            }

                            const float v763 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                            const float v773 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]);
                            const bool v781 = (v763 < v773);
                            bool v782;
                            if (v781)
                            {
                                v782 = true;
                            }
                            else
                            {
                                v782 = false;
                            }

                            const bool v783 = (v782 == true);
                            bool v805;
                            size_t v806;
                            if (v783)
                            {
                                const float v785 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const float v786 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const float v787 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const float v788 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const float v789 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]));
                                const size_t v790 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]));
                                const float v791 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const float v792 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const size_t v793 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const float v795 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]);
                                const float v796 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]);
                                const float v797 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]);
                                const float v798 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]);
                                const float v799 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]));
                                const size_t v800 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]));
                                const float v801 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]);
                                const float v802 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]);
                                const size_t v803 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]);
                                const size_t v804 = loop_v730;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v795;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v796;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v797;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v798;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804])) = v799;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804])) = v800;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v801;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v802;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v803;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]) = v785;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]) = v786;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]) = v787;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]) = v788;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760])) = v789;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760])) = v790;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]) = v791;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]) = v792;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v760]) = v793;
                                v805 = false;
                                v806 = v760;
                            }
                            else
                            {
                                v805 = true;
                                v806 = loop_v730;
                            }

                            v853 = v805;
                            v854 = v806;
                        }
                        else
                        {
                            const float v809 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                            const float v819 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]);
                            const bool v827 = (v809 < v819);
                            bool v828;
                            if (v827)
                            {
                                v828 = true;
                            }
                            else
                            {
                                v828 = false;
                            }

                            const bool v829 = (v828 == true);
                            bool v851;
                            size_t v852;
                            if (v829)
                            {
                                const float v831 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const float v832 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const float v833 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const float v834 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const float v835 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]));
                                const size_t v836 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]));
                                const float v837 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const float v838 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const size_t v839 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v730]);
                                const float v841 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]);
                                const float v842 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]);
                                const float v843 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]);
                                const float v844 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]);
                                const float v845 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]));
                                const size_t v846 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]));
                                const float v847 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]);
                                const float v848 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]);
                                const size_t v849 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]);
                                const size_t v850 = loop_v730;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v850]) = v841;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v850]) = v842;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v850]) = v843;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v850]) = v844;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v850])) = v845;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v850])) = v846;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v850]) = v847;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v850]) = v848;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v850]) = v849;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v831;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v832;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v833;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v834;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733])) = v835;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733])) = v836;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v837;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v838;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v733]) = v839;
                                v851 = false;
                                v852 = v733;
                            }
                            else
                            {
                                v851 = true;
                                v852 = loop_v730;
                            }

                            v853 = v851;
                            v854 = v852;
                        }

                        v855 = v853;
                        v856 = v854;
                    }
                    else
                    {
                        v855 = true;
                        v856 = loop_v730;
                    }

                    loop_v730 = v856;
                    if (v855)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v857_Type
        {
        };

        [[maybe_unused]] loop_v857_Type loop_v857;
        for (std::size_t v858 = 0; v858 < v263; ++v858)
        {
            const float v860 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v858]);
            const float v866 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v858]);
            const float v868 = (1.0f / 0xc00000p-20f);
            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v858]) = v860;
            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v858]) = v866;
            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v858]) = v868;
        }

        struct loop_v869_Type
        {
        };

        [[maybe_unused]] loop_v869_Type loop_v869;
        for (std::size_t v870 = 0; v870 < v262; ++v870)
        {
            const float v871 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v870]);
            const float v872 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v870]);
            const double v874 = static_cast<double>(v871);
            const double v875 = std::log2(v874);
            const float v876 = static_cast<float>(v875);
            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v870]) = v876;
            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v870]) = v872;
            const bool v877 = false;
            state.m_stream.m_vocoder.m_tracker.m_model.m_claimed[v870] = v877;
        }

        SpectralMatcher32::Input v878;
        v878.m_atoms = v263;
        v878.m_peaks = v262;
        SpectralMatcher32::Process(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher, v878);
        struct loop_v879_Type
        {
        };

        [[maybe_unused]] loop_v879_Type loop_v879;
        for (std::size_t v880 = 0; v880 < v263; ++v880)
        {
            const float v881 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]);
            const float v882 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]);
            const float v884 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]);
            const float v885 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]));
            const size_t v886 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]));
            const float v887 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]);
            const float v888 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]);
            const size_t v889 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]);
            const size_t v890 = state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_assignment[v880];
            const bool v891 = (v890 < v262);
            if (v891)
            {
                const float v892 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v890]);
                const float v893 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v890]);
                const float v894 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v890]);
                const float v895 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v890]);
                const bool v896 = true;
                state.m_stream.m_vocoder.m_tracker.m_model.m_claimed[v890] = v896;
                const bool v897 = (v888 <= v893);
                float v898;
                float v899;
                float v900;
                float v901;
                size_t v902;
                if (v897)
                {
                    v898 = v892;
                    v899 = v895;
                    v900 = v894;
                    v901 = 0.0f;
                    v902 = 0;
                }
                else
                {
                    v898 = v881;
                    v899 = v882;
                    v900 = v884;
                    v901 = v885;
                    v902 = v886;
                }

                const float v903 = (v898 - v887);
                const float v904 = (1.0f * v903);
                const float v905 = (v887 + v904);
                const bool v906 = (v888 < v893);
                float v907;
                if (v906)
                {
                    v907 = v19;
                }
                else
                {
                    v907 = v33;
                }

                const float v908 = (v893 - v888);
                const float v909 = (v907 * v908);
                const float v910 = (v888 + v909);
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v898;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v899;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v893;
                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v900;
                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880])) = v901;
                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880])) = v902;
                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v905;
                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v910;
                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v889;
            }
            else
            {
                const float v911 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v880]);
                const float v912 = (v882 + v911);
                struct loop_v913_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v913_Type loop_v913;
                loop_v913.m_fst = false;
                loop_v913.m_snd = 0;
                for (std::size_t v914 = 0; v914 < v262; ++v914)
                {
                    const bool v915 = (loop_v913.m_snd < 256);
                    bool v945;
                    bool v946;
                    size_t v947;
                    if (v915)
                    {
                        const float v916 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[loop_v913.m_snd]);
                        const float v917 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[loop_v913.m_snd]);
                        const bool v918 = (v912 < v916);
                        bool v942;
                        bool v943;
                        size_t v944;
                        if (v918)
                        {
                            v942 = true;
                            v943 = false;
                            v944 = loop_v913.m_snd;
                        }
                        else
                        {
                            const float v919 = (v916 - v882);
                            const bool v920 = (v919 < 0.0f);
                            float v922;
                            if (v920)
                            {
                                const float v921 = (-v919);
                                v922 = v921;
                            }
                            else
                            {
                                v922 = v919;
                            }

                            const bool v923 = (v911 < v922);
                            bool v924;
                            if (v923)
                            {
                                v924 = true;
                            }
                            else
                            {
                                v924 = false;
                            }

                            bool v928;
                            if (v924)
                            {
                                v928 = true;
                            }
                            else
                            {
                                const float v925 = (v917 / v888);
                                const bool v926 = (v925 < 0x83126fp-33f);
                                bool v927;
                                if (v926)
                                {
                                    v927 = true;
                                }
                                else
                                {
                                    v927 = false;
                                }

                                v928 = v927;
                            }

                            const bool v929 = (v928 == true);
                            float v936;
                            if (v929)
                            {
                                const float v930 = (-1.0f);
                                v936 = v930;
                            }
                            else
                            {
                                const bool v931 = (v911 <= 0.0f);
                                float v935;
                                if (v931)
                                {
                                    v935 = v917;
                                }
                                else
                                {
                                    const float v932 = (v922 / v911);
                                    const float v933 = (1.0f - v932);
                                    const float v934 = (v917 * v933);
                                    v935 = v934;
                                }

                                v936 = v935;
                            }

                            const bool v937 = (v888 < v936);
                            bool v939;
                            bool v940;
                            size_t v941;
                            if (v937)
                            {
                                v939 = true;
                                v940 = true;
                                v941 = loop_v913.m_snd;
                            }
                            else
                            {
                                const size_t v938 = (static_cast<size_t>(loop_v913.m_snd) + static_cast<size_t>(1));
                                v939 = false;
                                v940 = false;
                                v941 = v938;
                            }

                            v942 = v939;
                            v943 = v940;
                            v944 = v941;
                        }

                        v945 = v942;
                        v946 = v943;
                        v947 = v944;
                    }
                    else
                    {
                        v945 = true;
                        v946 = false;
                        v947 = loop_v913.m_snd;
                    }

                    loop_v913.m_fst = v946;
                    loop_v913.m_snd = v947;
                    if (v945)
                    {
                        break;
                    }
                }

                const bool v948 = (loop_v913.m_fst == true);
                float v955;
                float v956;
                if (v948)
                {
                    v955 = v887;
                    v956 = 0.0f;
                }
                else
                {
                    const float v949 = (v881 - v887);
                    const float v950 = (1.0f * v949);
                    const float v951 = (v887 + v950);
                    const float v952 = (0.0f - v888);
                    const float v953 = (v33 * v952);
                    const float v954 = (v888 + v953);
                    v955 = v951;
                    v956 = v954;
                }

                const float v957 = 0.0f;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v881;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v882;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v957;
                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v884;
                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880])) = v885;
                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880])) = v886;
                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v955;
                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v956;
                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v880]) = v889;
            }

        }

        [[maybe_unused]] size_t loop_v958;
        loop_v958 = v263;
        for (std::size_t v959 = 0; v959 < v262; ++v959)
        {
            const float v960 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v959]);
            const float v961 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v959]);
            const float v962 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v959]);
            const bool v963 = state.m_stream.m_vocoder.m_tracker.m_model.m_claimed[v959];
            const bool v964 = !v963;
            bool v967;
            if (v964)
            {
                const bool v965 = (0xa7c5acp-40f <= v961);
                bool v966;
                if (v965)
                {
                    v966 = true;
                }
                else
                {
                    v966 = false;
                }

                v967 = v966;
            }
            else
            {
                v967 = false;
            }

            const bool v968 = (v967 == true);
            size_t v985;
            if (v968)
            {
                const bool v969 = (loop_v958 < 512);
                size_t v984;
                if (v969)
                {
                    const float v970 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v959]);
                    const float v971 = (v961 - 0.0f);
                    const float v972 = (v19 * v971);
                    const float v973 = (0.0f + v972);
                    const bool v974 = (0xa7c5acp-40f <= v973);
                    float v978;
                    if (v974)
                    {
                        const float v975 = (v961 - 0.0f);
                        const float v976 = (v19 * v975);
                        const float v977 = (0.0f + v976);
                        v978 = v977;
                    }
                    else
                    {
                        v978 = 0xa7c5acp-40f;
                    }

                    const size_t v979 = loop_v958;
                    const float v980 = 0.0f;
                    const size_t v981 = 0;
                    const size_t v982 = 256;
                    std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v979]) = v960;
                    std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v979]) = v970;
                    std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v979]) = v961;
                    std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v979]) = v962;
                    std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v979])) = v980;
                    std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v979])) = v981;
                    std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v979]) = v960;
                    std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v979]) = v978;
                    std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v979]) = v982;
                    const size_t v983 = (static_cast<size_t>(loop_v958) + static_cast<size_t>(1));
                    v984 = v983;
                }
                else
                {
                    v984 = loop_v958;
                }

                v985 = v984;
            }
            else
            {
                v985 = loop_v958;
            }

            loop_v958 = v985;
        }

        const size_t v986 = (static_cast<size_t>(loop_v958) / static_cast<size_t>(2));
        struct loop_v987_Type
        {
        };

        [[maybe_unused]] loop_v987_Type loop_v987;
        for (std::size_t v988 = 0; v988 < v986; ++v988)
        {
            const size_t v989 = (static_cast<size_t>(v988) + static_cast<size_t>(1));
            const size_t v990 = (static_cast<size_t>(v986) - static_cast<size_t>(v989));
            [[maybe_unused]] size_t loop_v991;
            loop_v991 = v990;
            for (std::size_t v992 = 0; v992 < 12; ++v992)
            {
                const size_t v993 = (static_cast<size_t>(loop_v991) * static_cast<size_t>(2));
                const size_t v994 = (static_cast<size_t>(v993) + static_cast<size_t>(1));
                const bool v995 = (v994 < loop_v958);
                bool v1140;
                size_t v1141;
                if (v995)
                {
                    const size_t v996 = (static_cast<size_t>(v994) + static_cast<size_t>(1));
                    const bool v997 = (v996 < loop_v958);
                    bool v1138;
                    size_t v1139;
                    if (v997)
                    {
                        const float v1006 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]);
                        const float v1016 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v996]);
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

                        const float v1038 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                        const float v1048 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]);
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
                            const float v1062 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1063 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1064 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1065 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1066 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]));
                            const size_t v1067 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]));
                            const float v1068 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1069 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const size_t v1070 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1072 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]);
                            const float v1073 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]);
                            const float v1074 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]);
                            const float v1075 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]);
                            const float v1076 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]));
                            const size_t v1077 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]));
                            const float v1078 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]);
                            const float v1079 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]);
                            const size_t v1080 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]);
                            const size_t v1081 = loop_v991;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1072;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1073;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1074;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1075;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1081])) = v1076;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1081])) = v1077;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1078;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1079;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1081]) = v1080;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1062;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1063;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1064;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1065;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029])) = v1066;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029])) = v1067;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1068;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1069;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1029]) = v1070;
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
                        const float v1092 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                        const float v1102 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]);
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
                            const float v1116 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1117 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1118 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1119 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1120 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]));
                            const size_t v1121 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]));
                            const float v1122 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1123 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const size_t v1124 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v991]);
                            const float v1126 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]);
                            const float v1127 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]);
                            const float v1128 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]);
                            const float v1129 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]);
                            const float v1130 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]));
                            const size_t v1131 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]));
                            const float v1132 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]);
                            const float v1133 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]);
                            const size_t v1134 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]);
                            const size_t v1135 = loop_v991;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1126;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1127;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1128;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1129;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1135])) = v1130;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1135])) = v1131;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1132;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1133;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1135]) = v1134;
                            std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]) = v1116;
                            std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]) = v1117;
                            std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]) = v1118;
                            std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]) = v1119;
                            std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994])) = v1120;
                            std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994])) = v1121;
                            std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]) = v1122;
                            std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]) = v1123;
                            std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v994]) = v1124;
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

        const size_t v1142 = loop_v958;
        struct loop_v1143_Type
        {
        };

        [[maybe_unused]] loop_v1143_Type loop_v1143;
        for (std::size_t v1144 = 0; v1144 < v1142; ++v1144)
        {
            const size_t v1145 = (static_cast<size_t>(v1144) + static_cast<size_t>(1));
            const size_t v1146 = (static_cast<size_t>(loop_v958) - static_cast<size_t>(v1145));
            const bool v1147 = (0 < v1146);
            if (v1147)
            {
                const float v1149 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1150 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1151 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1152 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1153 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v1154 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v1155 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1156 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v1157 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1159 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]);
                const float v1160 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]);
                const float v1161 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]);
                const float v1162 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]);
                const float v1163 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]));
                const size_t v1164 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]));
                const float v1165 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]);
                const float v1166 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]);
                const size_t v1167 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]);
                const size_t v1168 = 0;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1168]) = v1159;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1168]) = v1160;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1168]) = v1161;
                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1168]) = v1162;
                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1168])) = v1163;
                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1168])) = v1164;
                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1168]) = v1165;
                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1168]) = v1166;
                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1168]) = v1167;
                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]) = v1149;
                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]) = v1150;
                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]) = v1151;
                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]) = v1152;
                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146])) = v1153;
                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146])) = v1154;
                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]) = v1155;
                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]) = v1156;
                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1146]) = v1157;
                [[maybe_unused]] size_t loop_v1169;
                loop_v1169 = 0;
                for (std::size_t v1170 = 0; v1170 < 12; ++v1170)
                {
                    const size_t v1171 = (static_cast<size_t>(loop_v1169) * static_cast<size_t>(2));
                    const size_t v1172 = (static_cast<size_t>(v1171) + static_cast<size_t>(1));
                    const bool v1173 = (v1172 < v1146);
                    bool v1318;
                    size_t v1319;
                    if (v1173)
                    {
                        const size_t v1174 = (static_cast<size_t>(v1172) + static_cast<size_t>(1));
                        const bool v1175 = (v1174 < v1146);
                        bool v1316;
                        size_t v1317;
                        if (v1175)
                        {
                            const float v1184 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]);
                            const float v1194 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1174]);
                            const double v1196 = static_cast<double>(v1184);
                            const bool v1197 = std::isfinite(v1196);
                            const bool v1198 = (v1197 == true);
                            bool v1205;
                            if (v1198)
                            {
                                const double v1199 = static_cast<double>(v1194);
                                const bool v1200 = std::isfinite(v1199);
                                const bool v1201 = !v1200;
                                bool v1204;
                                if (v1201)
                                {
                                    v1204 = true;
                                }
                                else
                                {
                                    const bool v1202 = (v1194 < v1184);
                                    bool v1203;
                                    if (v1202)
                                    {
                                        v1203 = true;
                                    }
                                    else
                                    {
                                        v1203 = false;
                                    }

                                    v1204 = v1203;
                                }

                                v1205 = v1204;
                            }
                            else
                            {
                                v1205 = false;
                            }

                            const bool v1206 = (v1205 == true);
                            size_t v1207;
                            if (v1206)
                            {
                                v1207 = v1174;
                            }
                            else
                            {
                                v1207 = v1172;
                            }

                            const float v1216 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                            const float v1226 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]);
                            const double v1228 = static_cast<double>(v1216);
                            const bool v1229 = std::isfinite(v1228);
                            const bool v1230 = (v1229 == true);
                            bool v1237;
                            if (v1230)
                            {
                                const double v1231 = static_cast<double>(v1226);
                                const bool v1232 = std::isfinite(v1231);
                                const bool v1233 = !v1232;
                                bool v1236;
                                if (v1233)
                                {
                                    v1236 = true;
                                }
                                else
                                {
                                    const bool v1234 = (v1226 < v1216);
                                    bool v1235;
                                    if (v1234)
                                    {
                                        v1235 = true;
                                    }
                                    else
                                    {
                                        v1235 = false;
                                    }

                                    v1236 = v1235;
                                }

                                v1237 = v1236;
                            }
                            else
                            {
                                v1237 = false;
                            }

                            const bool v1238 = (v1237 == true);
                            bool v1260;
                            size_t v1261;
                            if (v1238)
                            {
                                const float v1240 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const float v1241 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const float v1242 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const float v1243 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const float v1244 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]));
                                const size_t v1245 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]));
                                const float v1246 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const float v1247 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const size_t v1248 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const float v1250 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]);
                                const float v1251 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]);
                                const float v1252 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]);
                                const float v1253 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]);
                                const float v1254 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]));
                                const size_t v1255 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]));
                                const float v1256 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]);
                                const float v1257 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]);
                                const size_t v1258 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]);
                                const size_t v1259 = loop_v1169;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1259]) = v1250;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1259]) = v1251;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1259]) = v1252;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1259]) = v1253;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1259])) = v1254;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1259])) = v1255;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1259]) = v1256;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1259]) = v1257;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1259]) = v1258;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]) = v1240;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]) = v1241;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]) = v1242;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]) = v1243;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207])) = v1244;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207])) = v1245;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]) = v1246;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]) = v1247;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1207]) = v1248;
                                v1260 = false;
                                v1261 = v1207;
                            }
                            else
                            {
                                v1260 = true;
                                v1261 = loop_v1169;
                            }

                            v1316 = v1260;
                            v1317 = v1261;
                        }
                        else
                        {
                            const float v1270 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                            const float v1280 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]);
                            const double v1282 = static_cast<double>(v1270);
                            const bool v1283 = std::isfinite(v1282);
                            const bool v1284 = (v1283 == true);
                            bool v1291;
                            if (v1284)
                            {
                                const double v1285 = static_cast<double>(v1280);
                                const bool v1286 = std::isfinite(v1285);
                                const bool v1287 = !v1286;
                                bool v1290;
                                if (v1287)
                                {
                                    v1290 = true;
                                }
                                else
                                {
                                    const bool v1288 = (v1280 < v1270);
                                    bool v1289;
                                    if (v1288)
                                    {
                                        v1289 = true;
                                    }
                                    else
                                    {
                                        v1289 = false;
                                    }

                                    v1290 = v1289;
                                }

                                v1291 = v1290;
                            }
                            else
                            {
                                v1291 = false;
                            }

                            const bool v1292 = (v1291 == true);
                            bool v1314;
                            size_t v1315;
                            if (v1292)
                            {
                                const float v1294 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const float v1295 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const float v1296 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const float v1297 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const float v1298 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]));
                                const size_t v1299 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]));
                                const float v1300 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const float v1301 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const size_t v1302 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1169]);
                                const float v1304 = std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]);
                                const float v1305 = std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]);
                                const float v1306 = std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]);
                                const float v1307 = std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]);
                                const float v1308 = std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]));
                                const size_t v1309 = std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]));
                                const float v1310 = std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]);
                                const float v1311 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]);
                                const size_t v1312 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]);
                                const size_t v1313 = loop_v1169;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1313]) = v1304;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1313]) = v1305;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1313]) = v1306;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1313]) = v1307;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1313])) = v1308;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1313])) = v1309;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1313]) = v1310;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1313]) = v1311;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1313]) = v1312;
                                std::get<0>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1294;
                                std::get<1>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1295;
                                std::get<2>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1296;
                                std::get<3>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1297;
                                std::get<0>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172])) = v1298;
                                std::get<1>(std::get<4>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172])) = v1299;
                                std::get<5>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1300;
                                std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1301;
                                std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1172]) = v1302;
                                v1314 = false;
                                v1315 = v1172;
                            }
                            else
                            {
                                v1314 = true;
                                v1315 = loop_v1169;
                            }

                            v1316 = v1314;
                            v1317 = v1315;
                        }

                        v1318 = v1316;
                        v1319 = v1317;
                    }
                    else
                    {
                        v1318 = true;
                        v1319 = loop_v1169;
                    }

                    loop_v1169 = v1319;
                    if (v1318)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1320 = (loop_v958 < v3);
        size_t v1321;
        if (v1320)
        {
            v1321 = loop_v958;
        }
        else
        {
            v1321 = v3;
        }

        [[maybe_unused]] size_t loop_v1322;
        loop_v1322 = 0;
        for (std::size_t v1323 = 0; v1323 < v1321; ++v1323)
        {
            const bool v1324 = (loop_v1322 < 256);
            bool v1343;
            size_t v1344;
            if (v1324)
            {
                const float v1332 = std::get<6>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1322]);
                const double v1334 = static_cast<double>(v1332);
                const bool v1335 = std::isfinite(v1334);
                bool v1338;
                if (v1335)
                {
                    const bool v1336 = (0xa7c5acp-40f <= v1332);
                    bool v1337;
                    if (v1336)
                    {
                        v1337 = true;
                    }
                    else
                    {
                        v1337 = false;
                    }

                    v1338 = v1337;
                }
                else
                {
                    v1338 = false;
                }

                const bool v1339 = (v1338 == true);
                bool v1341;
                size_t v1342;
                if (v1339)
                {
                    const size_t v1340 = (static_cast<size_t>(loop_v1322) + static_cast<size_t>(1));
                    v1341 = false;
                    v1342 = v1340;
                }
                else
                {
                    v1341 = true;
                    v1342 = loop_v1322;
                }

                v1343 = v1341;
                v1344 = v1342;
            }
            else
            {
                v1343 = true;
                v1344 = loop_v1322;
            }

            loop_v1322 = v1344;
            if (v1343)
            {
                break;
            }
        }

        const size_t v1345 = loop_v1322;
        state.m_stream.m_vocoder.m_tracker.m_model.m_count = v1345;
        std::array<size_t, 256> v1346;
        for (std::size_t v1347 = 0; v1347 < 256; ++v1347)
        {
            v1346[v1347] = 256;
        }

        const size_t v1348 = state.m_stream.m_vocoder.m_tracker.m_model.m_count;
        struct loop_v1349_Type
        {
        };

        [[maybe_unused]] loop_v1349_Type loop_v1349;
        for (std::size_t v1350 = 0; v1350 < v1348; ++v1350)
        {
            const size_t v1351 = std::get<7>(state.m_stream.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1350]);
            const bool v1352 = (v1351 < 256);
            if (v1352)
            {
                v1346[v1351] = v1350;
            }
            else
            {
            }

        }

        struct loop_v1353_Type
        {
        };

        [[maybe_unused]] loop_v1353_Type loop_v1353;
        for (std::size_t v1354 = 0; v1354 < 9; ++v1354)
        {
            const size_t v1355 = std::get<1>(state.m_stream.m_vocoder.m_voices[v1354]);
            const bool v1356 = (v1355 < 256);
            if (v1356)
            {
                const size_t v1357 = v1346[v1355];
                const float v1358 = std::get<0>(v0[v1354]);
                const float v1359 = std::get<1>(v0[v1354]);
                const float v1360 = std::get<2>(v0[v1354]);
                const float v1361 = std::get<3>(v0[v1354]);
                const float v1362 = std::get<4>(v0[v1354]);
                const float v1363 = std::get<5>(v0[v1354]);
                std::get<0>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1354])) = v1358;
                std::get<1>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1354])) = v1359;
                std::get<2>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1354])) = v1360;
                std::get<3>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1354])) = v1361;
                std::get<4>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1354])) = v1362;
                std::get<5>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1354])) = v1363;
                std::get<1>(state.m_stream.m_vocoder.m_voices[v1354]) = v1357;
            }
            else
            {
                const float v1364 = std::get<0>(v0[v1354]);
                const float v1365 = std::get<1>(v0[v1354]);
                const float v1366 = std::get<2>(v0[v1354]);
                const float v1367 = std::get<3>(v0[v1354]);
                const float v1368 = std::get<4>(v0[v1354]);
                const float v1369 = std::get<5>(v0[v1354]);
                const size_t v1370 = 256;
                std::get<0>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1354])) = v1364;
                std::get<1>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1354])) = v1365;
                std::get<2>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1354])) = v1366;
                std::get<3>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1354])) = v1367;
                std::get<4>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1354])) = v1368;
                std::get<5>(std::get<0>(state.m_stream.m_vocoder.m_voices[v1354])) = v1369;
                std::get<1>(state.m_stream.m_vocoder.m_voices[v1354]) = v1370;
            }

        }

    }

};
