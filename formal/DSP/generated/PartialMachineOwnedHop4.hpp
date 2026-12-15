#pragma once

// Generated from SmartGridOne.PartialMachine.hop4. Do not edit.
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

#include "FourierStorage.hpp"
#include "SpectralMatcher32.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct PartialMachineOwnedHop4
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        Vector m_sample;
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

        struct
        {
            struct
            {
                std::array<float, 2048> m_values;
            } m_value;

        } m_binLogs;

    };

    template<typename State, typename InputView>
    [[gnu::noinline]] static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const size_t v0 = state.m_core.m_stream.m_capture.m_clock.m_hostIndex;
        struct loop_v1_Type
        {
        };

        [[maybe_unused]] loop_v1_Type loop_v1;
        for (std::size_t v2 = 0; v2 < 4096; ++v2)
        {
            const size_t v3 = (static_cast<size_t>(v0) + static_cast<size_t>(v2));
            const bool v4 = (v3 < 4096);
            size_t v6;
            if (v4)
            {
                v6 = v3;
            }
            else
            {
                const size_t v5 = (static_cast<size_t>(v3) - static_cast<size_t>(4096));
                v6 = v5;
            }

            const float v7 = (state.m_core.m_stream.m_capture.m_history[v6] * input.m_window.m_value[v2]);
            state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_input.m_table[v2][0] = v7;
        }

        state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.Transform(state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_input, state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_workspace);
        const size_t v8 = 0;
        state.m_core.m_stream.m_machine.m_model.m_extraction.m_count = v8;
        const size_t v9 = 2048;
        std::array<float, 2048> v10;
        for (std::size_t v11 = 0; v11 < v9; ++v11)
        {
            const float v12 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v11].m_real[0];
            const float v13 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v11].m_real[0];
            const float v14 = (v12 * v13);
            const float v15 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v11].m_imag[0];
            const float v16 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v11].m_imag[0];
            const float v17 = (v15 * v16);
            const float v18 = (v14 + v17);
            const float v19 = std::sqrt(v18);
            v10[v11] = v19;
        }

        struct loop_v20_Type
        {
        };

        [[maybe_unused]] loop_v20_Type loop_v20;
        for (std::size_t v21 = 0; v21 < 2045; ++v21)
        {
            const size_t v22 = (static_cast<size_t>(2046) - static_cast<size_t>(v21));
            const size_t v23 = (static_cast<size_t>(v22) - static_cast<size_t>(1));
            const size_t v24 = (static_cast<size_t>(v22) + static_cast<size_t>(1));
            const bool v25 = (v10[v23] < v10[v22]);
            bool v26;
            if (v25)
            {
                v26 = true;
            }
            else
            {
                v26 = false;
            }

            bool v29;
            if (v26)
            {
                const bool v27 = (v10[v24] <= v10[v22]);
                bool v28;
                if (v27)
                {
                    v28 = true;
                }
                else
                {
                    v28 = false;
                }

                v29 = v28;
            }
            else
            {
                v29 = false;
            }

            bool v32;
            if (v29)
            {
                const bool v30 = (state.m_spec.m_model.m_extraction.m_threshold <= v10[v22]);
                bool v31;
                if (v30)
                {
                    v31 = true;
                }
                else
                {
                    v31 = false;
                }

                v32 = v31;
            }
            else
            {
                v32 = false;
            }

            const bool v33 = (v32 == true);
            if (v33)
            {
                const float v34 = static_cast<float>(v22);
                const bool v35 = (v10[v23] <= 0xbce508p-90f);
                float v36;
                if (v35)
                {
                    v36 = 0xbce508p-90f;
                }
                else
                {
                    v36 = v10[v23];
                }

                const double v37 = static_cast<double>(v36);
                const double v38 = std::log(v37);
                const float v39 = static_cast<float>(v38);
                const bool v40 = (v10[v22] <= 0xbce508p-90f);
                float v41;
                if (v40)
                {
                    v41 = 0xbce508p-90f;
                }
                else
                {
                    v41 = v10[v22];
                }

                const double v42 = static_cast<double>(v41);
                const double v43 = std::log(v42);
                const float v44 = static_cast<float>(v43);
                const bool v45 = (v10[v24] <= 0xbce508p-90f);
                float v46;
                if (v45)
                {
                    v46 = 0xbce508p-90f;
                }
                else
                {
                    v46 = v10[v24];
                }

                const double v47 = static_cast<double>(v46);
                const double v48 = std::log(v47);
                const float v49 = static_cast<float>(v48);
                const float v50 = (0x800000p-22f * v44);
                const float v51 = (v39 - v50);
                const float v52 = (v51 + v49);
                const bool v53 = (v52 < 0.0f);
                float v55;
                if (v53)
                {
                    const float v54 = (-v52);
                    v55 = v54;
                }
                else
                {
                    v55 = v52;
                }

                const bool v56 = (0xdbe6ffp-57f < v55);
                float v60;
                if (v56)
                {
                    const float v57 = (v39 - v49);
                    const float v58 = (0x800000p-24f * v57);
                    const float v59 = (v58 / v52);
                    v60 = v59;
                }
                else
                {
                    v60 = 0.0f;
                }

                const float v61 = (v34 + v60);
                const float v62 = std::floor(v61);
                const double v63 = static_cast<double>(v62);
                const std::int64_t v64 = CodegenInteger::SaturatingFromFloat(v63);
                struct loop_v65_Type
                {
                    struct
                    {
                        float m_real;
                        float m_imag;
                    } m_fst;

                    float m_snd;
                };

                [[maybe_unused]] loop_v65_Type loop_v65;
                loop_v65.m_fst.m_real = 0.0f;
                loop_v65.m_fst.m_imag = 0.0f;
                loop_v65.m_snd = 0.0f;
                for (std::size_t v66 = 0; v66 < 17; ++v66)
                {
                    const bool v67 = (static_cast<std::int64_t>(-8LL) <= v64);
                    bool v68;
                    if (v67)
                    {
                        v68 = true;
                    }
                    else
                    {
                        v68 = false;
                    }

                    bool v83;
                    size_t v84;
                    if (v68)
                    {
                        const bool v69 = (v64 <= static_cast<std::int64_t>(2055LL));
                        bool v70;
                        if (v69)
                        {
                            v70 = true;
                        }
                        else
                        {
                            v70 = false;
                        }

                        bool v81;
                        size_t v82;
                        if (v70)
                        {
                            const std::int64_t v71 = static_cast<std::int64_t>(v66);
                            const std::int64_t v72 = (static_cast<std::int64_t>(v64) + static_cast<std::int64_t>(v71));
                            const std::int64_t v73 = (static_cast<std::int64_t>(v72) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                            const bool v74 = (static_cast<std::int64_t>(0LL) < v73);
                            bool v79;
                            size_t v80;
                            if (v74)
                            {
                                const bool v75 = (v73 < static_cast<std::int64_t>(2048LL));
                                bool v77;
                                size_t v78;
                                if (v75)
                                {
                                    const size_t v76 = static_cast<size_t>(v73);
                                    v77 = true;
                                    v78 = v76;
                                }
                                else
                                {
                                    v77 = false;
                                    v78 = size_t{};
                                }

                                v79 = v77;
                                v80 = v78;
                            }
                            else
                            {
                                v79 = false;
                                v80 = size_t{};
                            }

                            v81 = v79;
                            v82 = v80;
                        }
                        else
                        {
                            v81 = false;
                            v82 = size_t{};
                        }

                        v83 = v81;
                        v84 = v82;
                    }
                    else
                    {
                        v83 = false;
                        v84 = size_t{};
                    }

                    float v129;
                    float v130;
                    float v131;
                    if (v83)
                    {
                        const float v85 = static_cast<float>(v84);
                        const float v86 = (v61 - v85);
                        const float v87 = (v86 + 0x800000p-20f);
                        const float v88 = (v87 * 0x800000p-11f);
                        const float v89 = (v88 / 0x880000p-19f);
                        const double v90 = static_cast<double>(v89);
                        const std::int64_t v91 = CodegenInteger::SaturatingFromFloat(v90);
                        const bool v92 = (v89 <= 0.0f);
                        float v111;
                        float v112;
                        if (v92)
                        {
                            v111 = input.m_kernel.m_value.m_real[0];
                            v112 = input.m_kernel.m_value.m_imag[0];
                        }
                        else
                        {
                            const bool v93 = (static_cast<std::int64_t>(0LL) <= v91);
                            float v109;
                            float v110;
                            if (v93)
                            {
                                const size_t v94 = static_cast<size_t>(v91);
                                const bool v95 = (v94 < 4096);
                                float v107;
                                float v108;
                                if (v95)
                                {
                                    const size_t v96 = (static_cast<size_t>(v94) + static_cast<size_t>(1));
                                    const float v97 = static_cast<float>(v94);
                                    const float v98 = (v89 - v97);
                                    const float v99 = (1.0f - v98);
                                    const float v100 = (input.m_kernel.m_value.m_real[v94] * v99);
                                    const float v101 = (input.m_kernel.m_value.m_real[v96] * v98);
                                    const float v102 = (v100 + v101);
                                    const float v103 = (1.0f - v98);
                                    const float v104 = (input.m_kernel.m_value.m_imag[v94] * v103);
                                    const float v105 = (input.m_kernel.m_value.m_imag[v96] * v98);
                                    const float v106 = (v104 + v105);
                                    v107 = v102;
                                    v108 = v106;
                                }
                                else
                                {
                                    v107 = input.m_kernel.m_value.m_real[4096];
                                    v108 = input.m_kernel.m_value.m_imag[4096];
                                }

                                v109 = v107;
                                v110 = v108;
                            }
                            else
                            {
                                v109 = input.m_kernel.m_value.m_real[0];
                                v110 = input.m_kernel.m_value.m_imag[0];
                            }

                            v111 = v109;
                            v112 = v110;
                        }

                        const float v113 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v84].m_real[0];
                        const float v114 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v84].m_imag[0];
                        const float v115 = (v111 * v113);
                        const float v116 = (-v112);
                        const float v117 = (v116 * v114);
                        const float v118 = (v115 - v117);
                        const float v119 = (v111 * v114);
                        const float v120 = (-v112);
                        const float v121 = (v120 * v113);
                        const float v122 = (v119 + v121);
                        const float v123 = (loop_v65.m_fst.m_real + v118);
                        const float v124 = (loop_v65.m_fst.m_imag + v122);
                        const float v125 = (v111 * v111);
                        const float v126 = (v112 * v112);
                        const float v127 = (v125 + v126);
                        const float v128 = (loop_v65.m_snd + v127);
                        v129 = v123;
                        v130 = v124;
                        v131 = v128;
                    }
                    else
                    {
                        v129 = loop_v65.m_fst.m_real;
                        v130 = loop_v65.m_fst.m_imag;
                        v131 = loop_v65.m_snd;
                    }

                    loop_v65.m_fst.m_real = v129;
                    loop_v65.m_fst.m_imag = v130;
                    loop_v65.m_snd = v131;
                }

                const bool v132 = (0.0f < loop_v65.m_snd);
                if (v132)
                {
                    const float v133 = (loop_v65.m_fst.m_real / loop_v65.m_snd);
                    const float v134 = (loop_v65.m_fst.m_imag / loop_v65.m_snd);
                    const float v135 = (v61 / 0x800000p-11f);
                    const float v136 = (v133 * v133);
                    const float v137 = (v134 * v134);
                    const float v138 = (v136 + v137);
                    const float v139 = std::sqrt(v138);
                    const float v140 = (0x800000p-24f * v139);
                    const float v141 = (Math::ATan2(v134, v133) / 0xC90FDBp-21f);
                    const float v142 = std::floor(v61);
                    const double v143 = static_cast<double>(v142);
                    const std::int64_t v144 = CodegenInteger::SaturatingFromFloat(v143);
                    const float v145 = (0x800000p-22f * v140);
                    const float v146 = (v141 + 0x800000p-24f);
                    const float v147 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v146))[0];
                    const float v148 = (v145 * v147);
                    const float v149 = (0x800000p-22f * v140);
                    const float v150 = (v141 + 0x800000p-24f);
                    const float v151 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v150))[0];
                    const float v152 = (v149 * v151);
                    struct loop_v153_Type
                    {
                    };

                    [[maybe_unused]] loop_v153_Type loop_v153;
                    for (std::size_t v154 = 0; v154 < 17; ++v154)
                    {
                        const bool v155 = (static_cast<std::int64_t>(-8LL) <= v144);
                        bool v156;
                        if (v155)
                        {
                            v156 = true;
                        }
                        else
                        {
                            v156 = false;
                        }

                        bool v171;
                        size_t v172;
                        if (v156)
                        {
                            const bool v157 = (v144 <= static_cast<std::int64_t>(2055LL));
                            bool v158;
                            if (v157)
                            {
                                v158 = true;
                            }
                            else
                            {
                                v158 = false;
                            }

                            bool v169;
                            size_t v170;
                            if (v158)
                            {
                                const std::int64_t v159 = static_cast<std::int64_t>(v154);
                                const std::int64_t v160 = (static_cast<std::int64_t>(v144) + static_cast<std::int64_t>(v159));
                                const std::int64_t v161 = (static_cast<std::int64_t>(v160) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v162 = (static_cast<std::int64_t>(0LL) < v161);
                                bool v167;
                                size_t v168;
                                if (v162)
                                {
                                    const bool v163 = (v161 < static_cast<std::int64_t>(2048LL));
                                    bool v165;
                                    size_t v166;
                                    if (v163)
                                    {
                                        const size_t v164 = static_cast<size_t>(v161);
                                        v165 = true;
                                        v166 = v164;
                                    }
                                    else
                                    {
                                        v165 = false;
                                        v166 = size_t{};
                                    }

                                    v167 = v165;
                                    v168 = v166;
                                }
                                else
                                {
                                    v167 = false;
                                    v168 = size_t{};
                                }

                                v169 = v167;
                                v170 = v168;
                            }
                            else
                            {
                                v169 = false;
                                v170 = size_t{};
                            }

                            v171 = v169;
                            v172 = v170;
                        }
                        else
                        {
                            v171 = false;
                            v172 = size_t{};
                        }

                        if (v171)
                        {
                            const float v173 = static_cast<float>(v172);
                            const float v174 = (v61 - v173);
                            const float v175 = (v174 + 0x800000p-20f);
                            const float v176 = (v175 * 0x800000p-11f);
                            const float v177 = (v176 / 0x880000p-19f);
                            const double v178 = static_cast<double>(v177);
                            const std::int64_t v179 = CodegenInteger::SaturatingFromFloat(v178);
                            const bool v180 = (v177 <= 0.0f);
                            float v199;
                            float v200;
                            if (v180)
                            {
                                v199 = input.m_kernel.m_value.m_real[0];
                                v200 = input.m_kernel.m_value.m_imag[0];
                            }
                            else
                            {
                                const bool v181 = (static_cast<std::int64_t>(0LL) <= v179);
                                float v197;
                                float v198;
                                if (v181)
                                {
                                    const size_t v182 = static_cast<size_t>(v179);
                                    const bool v183 = (v182 < 4096);
                                    float v195;
                                    float v196;
                                    if (v183)
                                    {
                                        const size_t v184 = (static_cast<size_t>(v182) + static_cast<size_t>(1));
                                        const float v185 = static_cast<float>(v182);
                                        const float v186 = (v177 - v185);
                                        const float v187 = (1.0f - v186);
                                        const float v188 = (input.m_kernel.m_value.m_real[v182] * v187);
                                        const float v189 = (input.m_kernel.m_value.m_real[v184] * v186);
                                        const float v190 = (v188 + v189);
                                        const float v191 = (1.0f - v186);
                                        const float v192 = (input.m_kernel.m_value.m_imag[v182] * v191);
                                        const float v193 = (input.m_kernel.m_value.m_imag[v184] * v186);
                                        const float v194 = (v192 + v193);
                                        v195 = v190;
                                        v196 = v194;
                                    }
                                    else
                                    {
                                        v195 = input.m_kernel.m_value.m_real[4096];
                                        v196 = input.m_kernel.m_value.m_imag[4096];
                                    }

                                    v197 = v195;
                                    v198 = v196;
                                }
                                else
                                {
                                    v197 = input.m_kernel.m_value.m_real[0];
                                    v198 = input.m_kernel.m_value.m_imag[0];
                                }

                                v199 = v197;
                                v200 = v198;
                            }

                            const float v201 = (v148 * v199);
                            const float v202 = (v152 * v200);
                            const float v203 = (v201 - v202);
                            const float v204 = (v148 * v200);
                            const float v205 = (v152 * v199);
                            const float v206 = (v204 + v205);
                            const float v207 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v172].m_real[0];
                            const float v208 = (v207 + v203);
                            state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v172].m_real[0] = v208;
                            const float v209 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v172].m_imag[0];
                            const float v210 = (v209 + v206);
                            state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v172].m_imag[0] = v210;
                        }
                        else
                        {
                        }

                    }

                    const size_t v211 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_count;
                    const bool v212 = (v211 < 1023);
                    if (v212)
                    {
                        std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v211]) = v135;
                        std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v211]) = v140;
                        std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v211]) = v141;
                        const size_t v213 = (static_cast<size_t>(v211) + static_cast<size_t>(1));
                        state.m_core.m_stream.m_machine.m_model.m_extraction.m_count = v213;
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

        struct loop_v214_Type
        {
        };

        [[maybe_unused]] loop_v214_Type loop_v214;
        for (std::size_t v215 = 0; v215 < 2048; ++v215)
        {
            const float v216 = input.m_binLogs.m_value.m_values[v215];
            const bool v217 = (v216 <= 0.0f);
            float v266;
            if (v217)
            {
                const double v218 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[0]);
                const bool v219 = (0x119799812dea11p-92 <= v218);
                double v221;
                if (v219)
                {
                    const double v220 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[0]);
                    v221 = v220;
                }
                else
                {
                    v221 = 0x119799812dea11p-92;
                }

                const float v222 = static_cast<float>(v221);
                v266 = v222;
            }
            else
            {
                const bool v223 = (0xc00000p-21f < v216);
                float v265;
                if (v223)
                {
                    const double v224 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[3]);
                    const bool v225 = (0x119799812dea11p-92 <= v224);
                    double v227;
                    if (v225)
                    {
                        const double v226 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[3]);
                        v227 = v226;
                    }
                    else
                    {
                        v227 = 0x119799812dea11p-92;
                    }

                    const float v228 = static_cast<float>(v227);
                    v265 = v228;
                }
                else
                {
                    const bool v229 = (v216 <= 0x800000p-22f);
                    float v238;
                    size_t v239;
                    if (v229)
                    {
                        const float v230 = (v216 / 0x800000p-22f);
                        v238 = v230;
                        v239 = 0;
                    }
                    else
                    {
                        const bool v231 = (v216 <= 0x800000p-21f);
                        float v236;
                        size_t v237;
                        if (v231)
                        {
                            const float v232 = (v216 - 0x800000p-22f);
                            const float v233 = (v232 / 0x800000p-22f);
                            v236 = v233;
                            v237 = 1;
                        }
                        else
                        {
                            const float v234 = (v216 - 0x800000p-21f);
                            const float v235 = (v234 / 0x800000p-22f);
                            v236 = v235;
                            v237 = 2;
                        }

                        v238 = v236;
                        v239 = v237;
                    }

                    const double v240 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[v239]);
                    const bool v241 = (0x119799812dea11p-92 <= v240);
                    double v243;
                    if (v241)
                    {
                        const double v242 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[v239]);
                        v243 = v242;
                    }
                    else
                    {
                        v243 = 0x119799812dea11p-92;
                    }

                    const bool v244 = (v239 < 3);
                    size_t v246;
                    if (v244)
                    {
                        const size_t v245 = (static_cast<size_t>(v239) + static_cast<size_t>(1));
                        v246 = v245;
                    }
                    else
                    {
                        v246 = 0;
                    }

                    const double v247 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[v246]);
                    const bool v248 = (0x119799812dea11p-92 <= v247);
                    double v253;
                    if (v248)
                    {
                        const bool v249 = (v239 < 3);
                        size_t v251;
                        if (v249)
                        {
                            const size_t v250 = (static_cast<size_t>(v239) + static_cast<size_t>(1));
                            v251 = v250;
                        }
                        else
                        {
                            v251 = 0;
                        }

                        const double v252 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[v251]);
                        v253 = v252;
                    }
                    else
                    {
                        v253 = 0x119799812dea11p-92;
                    }

                    const bool v254 = (v243 == v253);
                    const bool v255 = (v254 == true);
                    float v264;
                    if (v255)
                    {
                        const float v256 = static_cast<float>(v243);
                        v264 = v256;
                    }
                    else
                    {
                        const double v257 = static_cast<double>(v238);
                        const double v258 = (v253 / v243);
                        const double v259 = std::log(v258);
                        const double v260 = (v257 * v259);
                        const double v261 = std::exp(v260);
                        const double v262 = (v243 * v261);
                        const float v263 = static_cast<float>(v262);
                        v264 = v263;
                    }

                    v265 = v264;
                }

                v266 = v265;
            }

            const float v267 = (v216 * v266);
            const float v268 = (v267 * 0x800000p-21f);
            const float v269 = std::floor(v268);
            const double v270 = static_cast<double>(v269);
            const std::int64_t v271 = CodegenInteger::SaturatingFromFloat(v270);
            const std::int64_t v272 = CodegenInteger::FloorMod(v271, static_cast<std::int64_t>(4LL));
            const float v273 = (v268 - v269);
            const size_t v274 = static_cast<size_t>(v272);
            const float v275 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v215].m_real[0];
            const float v276 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v215].m_real[0];
            const float v277 = (v275 * v276);
            const float v278 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v215].m_imag[0];
            const float v279 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_transform.m_analysis.m_components[v215].m_imag[0];
            const float v280 = (v278 * v279);
            const float v281 = (v277 + v280);
            const float v282 = std::sqrt(v281);
            const float v283 = state.m_core.m_stream.m_machine.m_model.m_residual[v215];
            const bool v284 = (v283 < v282);
            float v335;
            if (v284)
            {
                const double v285 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v274]);
                const bool v286 = (0x119799812dea11p-92 <= v285);
                double v288;
                if (v286)
                {
                    const double v287 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v274]);
                    v288 = v287;
                }
                else
                {
                    v288 = 0x119799812dea11p-92;
                }

                const bool v289 = (v274 < 3);
                size_t v291;
                if (v289)
                {
                    const size_t v290 = (static_cast<size_t>(v274) + static_cast<size_t>(1));
                    v291 = v290;
                }
                else
                {
                    v291 = 0;
                }

                const double v292 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v291]);
                const bool v293 = (0x119799812dea11p-92 <= v292);
                double v298;
                if (v293)
                {
                    const bool v294 = (v274 < 3);
                    size_t v296;
                    if (v294)
                    {
                        const size_t v295 = (static_cast<size_t>(v274) + static_cast<size_t>(1));
                        v296 = v295;
                    }
                    else
                    {
                        v296 = 0;
                    }

                    const double v297 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v296]);
                    v298 = v297;
                }
                else
                {
                    v298 = 0x119799812dea11p-92;
                }

                const bool v299 = (v288 == v298);
                const bool v300 = (v299 == true);
                float v309;
                if (v300)
                {
                    const float v301 = static_cast<float>(v288);
                    v309 = v301;
                }
                else
                {
                    const double v302 = static_cast<double>(v273);
                    const double v303 = (v298 / v288);
                    const double v304 = std::log(v303);
                    const double v305 = (v302 * v304);
                    const double v306 = std::exp(v305);
                    const double v307 = (v288 * v306);
                    const float v308 = static_cast<float>(v307);
                    v309 = v308;
                }

                v335 = v309;
            }
            else
            {
                const double v310 = static_cast<double>(state.m_spec.m_model.m_tracking.m_decay[v274]);
                const bool v311 = (0x119799812dea11p-92 <= v310);
                double v313;
                if (v311)
                {
                    const double v312 = static_cast<double>(state.m_spec.m_model.m_tracking.m_decay[v274]);
                    v313 = v312;
                }
                else
                {
                    v313 = 0x119799812dea11p-92;
                }

                const bool v314 = (v274 < 3);
                size_t v316;
                if (v314)
                {
                    const size_t v315 = (static_cast<size_t>(v274) + static_cast<size_t>(1));
                    v316 = v315;
                }
                else
                {
                    v316 = 0;
                }

                const double v317 = static_cast<double>(state.m_spec.m_model.m_tracking.m_decay[v316]);
                const bool v318 = (0x119799812dea11p-92 <= v317);
                double v323;
                if (v318)
                {
                    const bool v319 = (v274 < 3);
                    size_t v321;
                    if (v319)
                    {
                        const size_t v320 = (static_cast<size_t>(v274) + static_cast<size_t>(1));
                        v321 = v320;
                    }
                    else
                    {
                        v321 = 0;
                    }

                    const double v322 = static_cast<double>(state.m_spec.m_model.m_tracking.m_decay[v321]);
                    v323 = v322;
                }
                else
                {
                    v323 = 0x119799812dea11p-92;
                }

                const bool v324 = (v313 == v323);
                const bool v325 = (v324 == true);
                float v334;
                if (v325)
                {
                    const float v326 = static_cast<float>(v313);
                    v334 = v326;
                }
                else
                {
                    const double v327 = static_cast<double>(v273);
                    const double v328 = (v323 / v313);
                    const double v329 = std::log(v328);
                    const double v330 = (v327 * v329);
                    const double v331 = std::exp(v330);
                    const double v332 = (v313 * v331);
                    const float v333 = static_cast<float>(v332);
                    v334 = v333;
                }

                v335 = v334;
            }

            const float v336 = (v282 - v283);
            const float v337 = (v335 * v336);
            const float v338 = (v283 + v337);
            state.m_core.m_stream.m_machine.m_model.m_residual[v215] = v338;
        }

        const size_t v339 = state.m_core.m_stream.m_machine.m_model.m_extraction.m_count;
        const bool v340 = (v339 < state.m_spec.m_model.m_tracking.m_budget);
        size_t v341;
        if (v340)
        {
            v341 = v339;
        }
        else
        {
            v341 = state.m_spec.m_model.m_tracking.m_budget;
        }

        const size_t v342 = state.m_core.m_stream.m_machine.m_model.m_count;
        const bool v343 = (state.m_spec.m_model.m_tracking.m_budget < v339);
        size_t v344;
        if (v343)
        {
            v344 = v339;
        }
        else
        {
            v344 = 0;
        }

        const size_t v345 = (static_cast<size_t>(v344) / static_cast<size_t>(2));
        struct loop_v346_Type
        {
        };

        [[maybe_unused]] loop_v346_Type loop_v346;
        for (std::size_t v347 = 0; v347 < v345; ++v347)
        {
            const size_t v348 = (static_cast<size_t>(v347) + static_cast<size_t>(1));
            const size_t v349 = (static_cast<size_t>(v345) - static_cast<size_t>(v348));
            [[maybe_unused]] size_t loop_v350;
            loop_v350 = v349;
            for (std::size_t v351 = 0; v351 < 12; ++v351)
            {
                const size_t v352 = (static_cast<size_t>(loop_v350) * static_cast<size_t>(2));
                const size_t v353 = (static_cast<size_t>(v352) + static_cast<size_t>(1));
                const bool v354 = (v353 < v344);
                bool v415;
                size_t v416;
                if (v354)
                {
                    const size_t v355 = (static_cast<size_t>(v353) + static_cast<size_t>(1));
                    const bool v356 = (v355 < v344);
                    bool v413;
                    size_t v414;
                    if (v356)
                    {
                        const float v359 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v353]);
                        const float v363 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v355]);
                        const bool v365 = (v363 < v359);
                        bool v366;
                        if (v365)
                        {
                            v366 = true;
                        }
                        else
                        {
                            v366 = false;
                        }

                        const bool v367 = (v366 == true);
                        size_t v368;
                        if (v367)
                        {
                            v368 = v355;
                        }
                        else
                        {
                            v368 = v353;
                        }

                        const float v371 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v350]);
                        const float v375 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v368]);
                        const bool v377 = (v375 < v371);
                        bool v378;
                        if (v377)
                        {
                            v378 = true;
                        }
                        else
                        {
                            v378 = false;
                        }

                        const bool v379 = (v378 == true);
                        bool v389;
                        size_t v390;
                        if (v379)
                        {
                            const float v381 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v350]);
                            const float v382 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v350]);
                            const float v383 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v350]);
                            const float v385 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v368]);
                            const float v386 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v368]);
                            const float v387 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v368]);
                            const size_t v388 = loop_v350;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v388]) = v385;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v388]) = v386;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v388]) = v387;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v368]) = v381;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v368]) = v382;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v368]) = v383;
                            v389 = false;
                            v390 = v368;
                        }
                        else
                        {
                            v389 = true;
                            v390 = loop_v350;
                        }

                        v413 = v389;
                        v414 = v390;
                    }
                    else
                    {
                        const float v393 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v350]);
                        const float v397 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v353]);
                        const bool v399 = (v397 < v393);
                        bool v400;
                        if (v399)
                        {
                            v400 = true;
                        }
                        else
                        {
                            v400 = false;
                        }

                        const bool v401 = (v400 == true);
                        bool v411;
                        size_t v412;
                        if (v401)
                        {
                            const float v403 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v350]);
                            const float v404 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v350]);
                            const float v405 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v350]);
                            const float v407 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v353]);
                            const float v408 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v353]);
                            const float v409 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v353]);
                            const size_t v410 = loop_v350;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v410]) = v407;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v410]) = v408;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v410]) = v409;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v353]) = v403;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v353]) = v404;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v353]) = v405;
                            v411 = false;
                            v412 = v353;
                        }
                        else
                        {
                            v411 = true;
                            v412 = loop_v350;
                        }

                        v413 = v411;
                        v414 = v412;
                    }

                    v415 = v413;
                    v416 = v414;
                }
                else
                {
                    v415 = true;
                    v416 = loop_v350;
                }

                loop_v350 = v416;
                if (v415)
                {
                    break;
                }
            }

        }

        struct loop_v417_Type
        {
        };

        [[maybe_unused]] loop_v417_Type loop_v417;
        for (std::size_t v418 = 0; v418 < v344; ++v418)
        {
            const size_t v419 = (static_cast<size_t>(v418) + static_cast<size_t>(1));
            const size_t v420 = (static_cast<size_t>(v344) - static_cast<size_t>(v419));
            const bool v421 = (0 < v420);
            if (v421)
            {
                const float v423 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v424 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v425 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v427 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v420]);
                const float v428 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v420]);
                const float v429 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v420]);
                const size_t v430 = 0;
                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v430]) = v427;
                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v430]) = v428;
                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v430]) = v429;
                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v420]) = v423;
                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v420]) = v424;
                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v420]) = v425;
                [[maybe_unused]] size_t loop_v431;
                loop_v431 = 0;
                for (std::size_t v432 = 0; v432 < 12; ++v432)
                {
                    const size_t v433 = (static_cast<size_t>(loop_v431) * static_cast<size_t>(2));
                    const size_t v434 = (static_cast<size_t>(v433) + static_cast<size_t>(1));
                    const bool v435 = (v434 < v420);
                    bool v496;
                    size_t v497;
                    if (v435)
                    {
                        const size_t v436 = (static_cast<size_t>(v434) + static_cast<size_t>(1));
                        const bool v437 = (v436 < v420);
                        bool v494;
                        size_t v495;
                        if (v437)
                        {
                            const float v440 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v434]);
                            const float v444 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v436]);
                            const bool v446 = (v444 < v440);
                            bool v447;
                            if (v446)
                            {
                                v447 = true;
                            }
                            else
                            {
                                v447 = false;
                            }

                            const bool v448 = (v447 == true);
                            size_t v449;
                            if (v448)
                            {
                                v449 = v436;
                            }
                            else
                            {
                                v449 = v434;
                            }

                            const float v452 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v431]);
                            const float v456 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v449]);
                            const bool v458 = (v456 < v452);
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
                            bool v470;
                            size_t v471;
                            if (v460)
                            {
                                const float v462 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v431]);
                                const float v463 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v431]);
                                const float v464 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v431]);
                                const float v466 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v449]);
                                const float v467 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v449]);
                                const float v468 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v449]);
                                const size_t v469 = loop_v431;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v469]) = v466;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v469]) = v467;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v469]) = v468;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v449]) = v462;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v449]) = v463;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v449]) = v464;
                                v470 = false;
                                v471 = v449;
                            }
                            else
                            {
                                v470 = true;
                                v471 = loop_v431;
                            }

                            v494 = v470;
                            v495 = v471;
                        }
                        else
                        {
                            const float v474 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v431]);
                            const float v478 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v434]);
                            const bool v480 = (v478 < v474);
                            bool v481;
                            if (v480)
                            {
                                v481 = true;
                            }
                            else
                            {
                                v481 = false;
                            }

                            const bool v482 = (v481 == true);
                            bool v492;
                            size_t v493;
                            if (v482)
                            {
                                const float v484 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v431]);
                                const float v485 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v431]);
                                const float v486 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v431]);
                                const float v488 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v434]);
                                const float v489 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v434]);
                                const float v490 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v434]);
                                const size_t v491 = loop_v431;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v491]) = v488;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v491]) = v489;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v491]) = v490;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v434]) = v484;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v434]) = v485;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v434]) = v486;
                                v492 = false;
                                v493 = v434;
                            }
                            else
                            {
                                v492 = true;
                                v493 = loop_v431;
                            }

                            v494 = v492;
                            v495 = v493;
                        }

                        v496 = v494;
                        v497 = v495;
                    }
                    else
                    {
                        v496 = true;
                        v497 = loop_v431;
                    }

                    loop_v431 = v497;
                    if (v496)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v498 = (static_cast<size_t>(v341) / static_cast<size_t>(2));
        struct loop_v499_Type
        {
        };

        [[maybe_unused]] loop_v499_Type loop_v499;
        for (std::size_t v500 = 0; v500 < v498; ++v500)
        {
            const size_t v501 = (static_cast<size_t>(v500) + static_cast<size_t>(1));
            const size_t v502 = (static_cast<size_t>(v498) - static_cast<size_t>(v501));
            [[maybe_unused]] size_t loop_v503;
            loop_v503 = v502;
            for (std::size_t v504 = 0; v504 < 12; ++v504)
            {
                const size_t v505 = (static_cast<size_t>(loop_v503) * static_cast<size_t>(2));
                const size_t v506 = (static_cast<size_t>(v505) + static_cast<size_t>(1));
                const bool v507 = (v506 < v341);
                bool v568;
                size_t v569;
                if (v507)
                {
                    const size_t v508 = (static_cast<size_t>(v506) + static_cast<size_t>(1));
                    const bool v509 = (v508 < v341);
                    bool v566;
                    size_t v567;
                    if (v509)
                    {
                        const float v511 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v506]);
                        const float v515 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v508]);
                        const bool v518 = (v511 < v515);
                        bool v519;
                        if (v518)
                        {
                            v519 = true;
                        }
                        else
                        {
                            v519 = false;
                        }

                        const bool v520 = (v519 == true);
                        size_t v521;
                        if (v520)
                        {
                            v521 = v508;
                        }
                        else
                        {
                            v521 = v506;
                        }

                        const float v523 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v503]);
                        const float v527 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v521]);
                        const bool v530 = (v523 < v527);
                        bool v531;
                        if (v530)
                        {
                            v531 = true;
                        }
                        else
                        {
                            v531 = false;
                        }

                        const bool v532 = (v531 == true);
                        bool v542;
                        size_t v543;
                        if (v532)
                        {
                            const float v534 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v503]);
                            const float v535 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v503]);
                            const float v536 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v503]);
                            const float v538 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v521]);
                            const float v539 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v521]);
                            const float v540 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v521]);
                            const size_t v541 = loop_v503;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v541]) = v538;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v541]) = v539;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v541]) = v540;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v521]) = v534;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v521]) = v535;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v521]) = v536;
                            v542 = false;
                            v543 = v521;
                        }
                        else
                        {
                            v542 = true;
                            v543 = loop_v503;
                        }

                        v566 = v542;
                        v567 = v543;
                    }
                    else
                    {
                        const float v545 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v503]);
                        const float v549 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v506]);
                        const bool v552 = (v545 < v549);
                        bool v553;
                        if (v552)
                        {
                            v553 = true;
                        }
                        else
                        {
                            v553 = false;
                        }

                        const bool v554 = (v553 == true);
                        bool v564;
                        size_t v565;
                        if (v554)
                        {
                            const float v556 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v503]);
                            const float v557 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v503]);
                            const float v558 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v503]);
                            const float v560 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v506]);
                            const float v561 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v506]);
                            const float v562 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v506]);
                            const size_t v563 = loop_v503;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v563]) = v560;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v563]) = v561;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v563]) = v562;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v506]) = v556;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v506]) = v557;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v506]) = v558;
                            v564 = false;
                            v565 = v506;
                        }
                        else
                        {
                            v564 = true;
                            v565 = loop_v503;
                        }

                        v566 = v564;
                        v567 = v565;
                    }

                    v568 = v566;
                    v569 = v567;
                }
                else
                {
                    v568 = true;
                    v569 = loop_v503;
                }

                loop_v503 = v569;
                if (v568)
                {
                    break;
                }
            }

        }

        struct loop_v570_Type
        {
        };

        [[maybe_unused]] loop_v570_Type loop_v570;
        for (std::size_t v571 = 0; v571 < v341; ++v571)
        {
            const size_t v572 = (static_cast<size_t>(v571) + static_cast<size_t>(1));
            const size_t v573 = (static_cast<size_t>(v341) - static_cast<size_t>(v572));
            const bool v574 = (0 < v573);
            if (v574)
            {
                const float v576 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v577 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v578 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v580 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v573]);
                const float v581 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v573]);
                const float v582 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v573]);
                const size_t v583 = 0;
                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v583]) = v580;
                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v583]) = v581;
                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v583]) = v582;
                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v573]) = v576;
                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v573]) = v577;
                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v573]) = v578;
                [[maybe_unused]] size_t loop_v584;
                loop_v584 = 0;
                for (std::size_t v585 = 0; v585 < 12; ++v585)
                {
                    const size_t v586 = (static_cast<size_t>(loop_v584) * static_cast<size_t>(2));
                    const size_t v587 = (static_cast<size_t>(v586) + static_cast<size_t>(1));
                    const bool v588 = (v587 < v573);
                    bool v649;
                    size_t v650;
                    if (v588)
                    {
                        const size_t v589 = (static_cast<size_t>(v587) + static_cast<size_t>(1));
                        const bool v590 = (v589 < v573);
                        bool v647;
                        size_t v648;
                        if (v590)
                        {
                            const float v592 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v587]);
                            const float v596 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v589]);
                            const bool v599 = (v592 < v596);
                            bool v600;
                            if (v599)
                            {
                                v600 = true;
                            }
                            else
                            {
                                v600 = false;
                            }

                            const bool v601 = (v600 == true);
                            size_t v602;
                            if (v601)
                            {
                                v602 = v589;
                            }
                            else
                            {
                                v602 = v587;
                            }

                            const float v604 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v584]);
                            const float v608 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v602]);
                            const bool v611 = (v604 < v608);
                            bool v612;
                            if (v611)
                            {
                                v612 = true;
                            }
                            else
                            {
                                v612 = false;
                            }

                            const bool v613 = (v612 == true);
                            bool v623;
                            size_t v624;
                            if (v613)
                            {
                                const float v615 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v584]);
                                const float v616 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v584]);
                                const float v617 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v584]);
                                const float v619 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v602]);
                                const float v620 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v602]);
                                const float v621 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v602]);
                                const size_t v622 = loop_v584;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v622]) = v619;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v622]) = v620;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v622]) = v621;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v602]) = v615;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v602]) = v616;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v602]) = v617;
                                v623 = false;
                                v624 = v602;
                            }
                            else
                            {
                                v623 = true;
                                v624 = loop_v584;
                            }

                            v647 = v623;
                            v648 = v624;
                        }
                        else
                        {
                            const float v626 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v584]);
                            const float v630 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v587]);
                            const bool v633 = (v626 < v630);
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
                            bool v645;
                            size_t v646;
                            if (v635)
                            {
                                const float v637 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v584]);
                                const float v638 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v584]);
                                const float v639 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[loop_v584]);
                                const float v641 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v587]);
                                const float v642 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v587]);
                                const float v643 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v587]);
                                const size_t v644 = loop_v584;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v644]) = v641;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v644]) = v642;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v644]) = v643;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v587]) = v637;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v587]) = v638;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v587]) = v639;
                                v645 = false;
                                v646 = v587;
                            }
                            else
                            {
                                v645 = true;
                                v646 = loop_v584;
                            }

                            v647 = v645;
                            v648 = v646;
                        }

                        v649 = v647;
                        v650 = v648;
                    }
                    else
                    {
                        v649 = true;
                        v650 = loop_v584;
                    }

                    loop_v584 = v650;
                    if (v649)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v651 = (static_cast<size_t>(v342) / static_cast<size_t>(2));
        struct loop_v652_Type
        {
        };

        [[maybe_unused]] loop_v652_Type loop_v652;
        for (std::size_t v653 = 0; v653 < v651; ++v653)
        {
            const size_t v654 = (static_cast<size_t>(v653) + static_cast<size_t>(1));
            const size_t v655 = (static_cast<size_t>(v651) - static_cast<size_t>(v654));
            [[maybe_unused]] size_t loop_v656;
            loop_v656 = v655;
            for (std::size_t v657 = 0; v657 < 12; ++v657)
            {
                const size_t v658 = (static_cast<size_t>(loop_v656) * static_cast<size_t>(2));
                const size_t v659 = (static_cast<size_t>(v658) + static_cast<size_t>(1));
                const bool v660 = (v659 < v342);
                bool v781;
                size_t v782;
                if (v660)
                {
                    const size_t v661 = (static_cast<size_t>(v659) + static_cast<size_t>(1));
                    const bool v662 = (v661 < v342);
                    bool v779;
                    size_t v780;
                    if (v662)
                    {
                        const float v665 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]);
                        const float v675 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v661]);
                        const bool v683 = (v665 < v675);
                        bool v684;
                        if (v683)
                        {
                            v684 = true;
                        }
                        else
                        {
                            v684 = false;
                        }

                        const bool v685 = (v684 == true);
                        size_t v686;
                        if (v685)
                        {
                            v686 = v661;
                        }
                        else
                        {
                            v686 = v659;
                        }

                        const float v689 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                        const float v699 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]);
                        const bool v707 = (v689 < v699);
                        bool v708;
                        if (v707)
                        {
                            v708 = true;
                        }
                        else
                        {
                            v708 = false;
                        }

                        const bool v709 = (v708 == true);
                        bool v731;
                        size_t v732;
                        if (v709)
                        {
                            const float v711 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const float v712 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const float v713 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const float v714 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const float v715 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]));
                            const size_t v716 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]));
                            const float v717 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const float v718 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const double v719 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const float v721 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]);
                            const float v722 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]);
                            const float v723 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]);
                            const float v724 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]);
                            const float v725 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]));
                            const size_t v726 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]));
                            const float v727 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]);
                            const float v728 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]);
                            const double v729 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]);
                            const size_t v730 = loop_v656;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v730]) = v721;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v730]) = v722;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v730]) = v723;
                            std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v730]) = v724;
                            std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v730])) = v725;
                            std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v730])) = v726;
                            std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v730]) = v727;
                            std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v730]) = v728;
                            std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v730]) = v729;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]) = v711;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]) = v712;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]) = v713;
                            std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]) = v714;
                            std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686])) = v715;
                            std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686])) = v716;
                            std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]) = v717;
                            std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]) = v718;
                            std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v686]) = v719;
                            v731 = false;
                            v732 = v686;
                        }
                        else
                        {
                            v731 = true;
                            v732 = loop_v656;
                        }

                        v779 = v731;
                        v780 = v732;
                    }
                    else
                    {
                        const float v735 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                        const float v745 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]);
                        const bool v753 = (v735 < v745);
                        bool v754;
                        if (v753)
                        {
                            v754 = true;
                        }
                        else
                        {
                            v754 = false;
                        }

                        const bool v755 = (v754 == true);
                        bool v777;
                        size_t v778;
                        if (v755)
                        {
                            const float v757 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const float v758 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const float v759 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const float v760 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const float v761 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]));
                            const size_t v762 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]));
                            const float v763 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const float v764 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const double v765 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v656]);
                            const float v767 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]);
                            const float v768 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]);
                            const float v769 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]);
                            const float v770 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]);
                            const float v771 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]));
                            const size_t v772 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]));
                            const float v773 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]);
                            const float v774 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]);
                            const double v775 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]);
                            const size_t v776 = loop_v656;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v776]) = v767;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v776]) = v768;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v776]) = v769;
                            std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v776]) = v770;
                            std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v776])) = v771;
                            std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v776])) = v772;
                            std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v776]) = v773;
                            std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v776]) = v774;
                            std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v776]) = v775;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]) = v757;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]) = v758;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]) = v759;
                            std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]) = v760;
                            std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659])) = v761;
                            std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659])) = v762;
                            std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]) = v763;
                            std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]) = v764;
                            std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v659]) = v765;
                            v777 = false;
                            v778 = v659;
                        }
                        else
                        {
                            v777 = true;
                            v778 = loop_v656;
                        }

                        v779 = v777;
                        v780 = v778;
                    }

                    v781 = v779;
                    v782 = v780;
                }
                else
                {
                    v781 = true;
                    v782 = loop_v656;
                }

                loop_v656 = v782;
                if (v781)
                {
                    break;
                }
            }

        }

        struct loop_v783_Type
        {
        };

        [[maybe_unused]] loop_v783_Type loop_v783;
        for (std::size_t v784 = 0; v784 < v342; ++v784)
        {
            const size_t v785 = (static_cast<size_t>(v784) + static_cast<size_t>(1));
            const size_t v786 = (static_cast<size_t>(v342) - static_cast<size_t>(v785));
            const bool v787 = (0 < v786);
            if (v787)
            {
                const float v789 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const float v790 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const float v791 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const float v792 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const float v793 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]));
                const size_t v794 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]));
                const float v795 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const float v796 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const double v797 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const float v799 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]);
                const float v800 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]);
                const float v801 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]);
                const float v802 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]);
                const float v803 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]));
                const size_t v804 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]));
                const float v805 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]);
                const float v806 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]);
                const double v807 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]);
                const size_t v808 = 0;
                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v808]) = v799;
                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v808]) = v800;
                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v808]) = v801;
                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v808]) = v802;
                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v808])) = v803;
                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v808])) = v804;
                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v808]) = v805;
                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v808]) = v806;
                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v808]) = v807;
                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]) = v789;
                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]) = v790;
                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]) = v791;
                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]) = v792;
                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786])) = v793;
                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786])) = v794;
                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]) = v795;
                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]) = v796;
                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v786]) = v797;
                [[maybe_unused]] size_t loop_v809;
                loop_v809 = 0;
                for (std::size_t v810 = 0; v810 < 12; ++v810)
                {
                    const size_t v811 = (static_cast<size_t>(loop_v809) * static_cast<size_t>(2));
                    const size_t v812 = (static_cast<size_t>(v811) + static_cast<size_t>(1));
                    const bool v813 = (v812 < v786);
                    bool v934;
                    size_t v935;
                    if (v813)
                    {
                        const size_t v814 = (static_cast<size_t>(v812) + static_cast<size_t>(1));
                        const bool v815 = (v814 < v786);
                        bool v932;
                        size_t v933;
                        if (v815)
                        {
                            const float v818 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]);
                            const float v828 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v814]);
                            const bool v836 = (v818 < v828);
                            bool v837;
                            if (v836)
                            {
                                v837 = true;
                            }
                            else
                            {
                                v837 = false;
                            }

                            const bool v838 = (v837 == true);
                            size_t v839;
                            if (v838)
                            {
                                v839 = v814;
                            }
                            else
                            {
                                v839 = v812;
                            }

                            const float v842 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                            const float v852 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]);
                            const bool v860 = (v842 < v852);
                            bool v861;
                            if (v860)
                            {
                                v861 = true;
                            }
                            else
                            {
                                v861 = false;
                            }

                            const bool v862 = (v861 == true);
                            bool v884;
                            size_t v885;
                            if (v862)
                            {
                                const float v864 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const float v865 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const float v866 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const float v867 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const float v868 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]));
                                const size_t v869 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]));
                                const float v870 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const float v871 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const double v872 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const float v874 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]);
                                const float v875 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]);
                                const float v876 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]);
                                const float v877 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]);
                                const float v878 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]));
                                const size_t v879 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]));
                                const float v880 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]);
                                const float v881 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]);
                                const double v882 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]);
                                const size_t v883 = loop_v809;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v883]) = v874;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v883]) = v875;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v883]) = v876;
                                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v883]) = v877;
                                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v883])) = v878;
                                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v883])) = v879;
                                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v883]) = v880;
                                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v883]) = v881;
                                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v883]) = v882;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]) = v864;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]) = v865;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]) = v866;
                                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]) = v867;
                                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839])) = v868;
                                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839])) = v869;
                                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]) = v870;
                                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]) = v871;
                                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v839]) = v872;
                                v884 = false;
                                v885 = v839;
                            }
                            else
                            {
                                v884 = true;
                                v885 = loop_v809;
                            }

                            v932 = v884;
                            v933 = v885;
                        }
                        else
                        {
                            const float v888 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                            const float v898 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]);
                            const bool v906 = (v888 < v898);
                            bool v907;
                            if (v906)
                            {
                                v907 = true;
                            }
                            else
                            {
                                v907 = false;
                            }

                            const bool v908 = (v907 == true);
                            bool v930;
                            size_t v931;
                            if (v908)
                            {
                                const float v910 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const float v911 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const float v912 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const float v913 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const float v914 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]));
                                const size_t v915 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]));
                                const float v916 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const float v917 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const double v918 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v809]);
                                const float v920 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]);
                                const float v921 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]);
                                const float v922 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]);
                                const float v923 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]);
                                const float v924 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]));
                                const size_t v925 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]));
                                const float v926 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]);
                                const float v927 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]);
                                const double v928 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]);
                                const size_t v929 = loop_v809;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v929]) = v920;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v929]) = v921;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v929]) = v922;
                                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v929]) = v923;
                                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v929])) = v924;
                                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v929])) = v925;
                                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v929]) = v926;
                                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v929]) = v927;
                                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v929]) = v928;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]) = v910;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]) = v911;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]) = v912;
                                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]) = v913;
                                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812])) = v914;
                                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812])) = v915;
                                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]) = v916;
                                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]) = v917;
                                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v812]) = v918;
                                v930 = false;
                                v931 = v812;
                            }
                            else
                            {
                                v930 = true;
                                v931 = loop_v809;
                            }

                            v932 = v930;
                            v933 = v931;
                        }

                        v934 = v932;
                        v935 = v933;
                    }
                    else
                    {
                        v934 = true;
                        v935 = loop_v809;
                    }

                    loop_v809 = v935;
                    if (v934)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v936_Type
        {
        };

        [[maybe_unused]] loop_v936_Type loop_v936;
        for (std::size_t v937 = 0; v937 < v342; ++v937)
        {
            const float v939 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v937]);
            const float v942 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v937]));
            const size_t v943 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v937]));
            const float v945 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v937]);
            const double v947 = static_cast<double>(state.m_spec.m_model.m_tracking.m_density[v943]);
            const bool v948 = (0x119799812dea11p-92 <= v947);
            double v950;
            if (v948)
            {
                const double v949 = static_cast<double>(state.m_spec.m_model.m_tracking.m_density[v943]);
                v950 = v949;
            }
            else
            {
                v950 = 0x119799812dea11p-92;
            }

            const bool v951 = (v943 < 3);
            size_t v953;
            if (v951)
            {
                const size_t v952 = (static_cast<size_t>(v943) + static_cast<size_t>(1));
                v953 = v952;
            }
            else
            {
                v953 = 0;
            }

            const double v954 = static_cast<double>(state.m_spec.m_model.m_tracking.m_density[v953]);
            const bool v955 = (0x119799812dea11p-92 <= v954);
            double v960;
            if (v955)
            {
                const bool v956 = (v943 < 3);
                size_t v958;
                if (v956)
                {
                    const size_t v957 = (static_cast<size_t>(v943) + static_cast<size_t>(1));
                    v958 = v957;
                }
                else
                {
                    v958 = 0;
                }

                const double v959 = static_cast<double>(state.m_spec.m_model.m_tracking.m_density[v958]);
                v960 = v959;
            }
            else
            {
                v960 = 0x119799812dea11p-92;
            }

            const bool v961 = (v950 == v960);
            const bool v962 = (v961 == true);
            float v971;
            if (v962)
            {
                const float v963 = static_cast<float>(v950);
                v971 = v963;
            }
            else
            {
                const double v964 = static_cast<double>(v942);
                const double v965 = (v960 / v950);
                const double v966 = std::log(v965);
                const double v967 = (v964 * v966);
                const double v968 = std::exp(v967);
                const double v969 = (v950 * v968);
                const float v970 = static_cast<float>(v969);
                v971 = v970;
            }

            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_matcher.m_atoms[v937]) = v939;
            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_matcher.m_atoms[v937]) = v945;
            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_matcher.m_atoms[v937]) = v971;
        }

        struct loop_v972_Type
        {
        };

        [[maybe_unused]] loop_v972_Type loop_v972;
        for (std::size_t v973 = 0; v973 < v341; ++v973)
        {
            const float v974 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v973]);
            const float v975 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v973]);
            const double v977 = static_cast<double>(v974);
            const double v978 = std::log2(v977);
            const float v979 = static_cast<float>(v978);
            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_matcher.m_peaks[v973]) = v979;
            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_matcher.m_peaks[v973]) = v975;
            const bool v980 = false;
            state.m_core.m_stream.m_machine.m_model.m_claimed[v973] = v980;
        }

        SpectralMatcher32::Input v981;
        v981.m_atoms = v342;
        v981.m_peaks = v341;
        SpectralMatcher32::Process(state.m_core.m_stream.m_machine.m_model.m_matcher, v981);
        struct loop_v982_Type
        {
        };

        [[maybe_unused]] loop_v982_Type loop_v982;
        for (std::size_t v983 = 0; v983 < v342; ++v983)
        {
            const float v984 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]);
            const float v985 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]);
            const float v987 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]);
            const float v988 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]));
            const size_t v989 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]));
            const float v990 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]);
            const float v991 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]);
            const double v992 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]);
            const size_t v993 = state.m_core.m_stream.m_machine.m_model.m_matcher.m_assignment[v983];
            const bool v994 = (v993 < v341);
            if (v994)
            {
                const float v995 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v993]);
                const float v996 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v993]);
                const float v997 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v993]);
                const float v998 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_matcher.m_peaks[v993]);
                const bool v999 = true;
                state.m_core.m_stream.m_machine.m_model.m_claimed[v993] = v999;
                const bool v1000 = (v991 <= v996);
                float v1067;
                float v1068;
                float v1069;
                float v1070;
                size_t v1071;
                if (v1000)
                {
                    const float v1001 = (v998 + 0xa00000p-20f);
                    const bool v1002 = (v1001 <= 0.0f);
                    float v1057;
                    if (v1002)
                    {
                        const double v1003 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[0]);
                        const bool v1004 = (0x119799812dea11p-92 <= v1003);
                        double v1006;
                        if (v1004)
                        {
                            const double v1005 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[0]);
                            v1006 = v1005;
                        }
                        else
                        {
                            v1006 = 0x119799812dea11p-92;
                        }

                        const float v1007 = static_cast<float>(v1006);
                        v1057 = v1007;
                    }
                    else
                    {
                        const float v1008 = (v998 + 0xa00000p-20f);
                        const bool v1009 = (0xc00000p-21f < v1008);
                        float v1056;
                        if (v1009)
                        {
                            const double v1010 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[3]);
                            const bool v1011 = (0x119799812dea11p-92 <= v1010);
                            double v1013;
                            if (v1011)
                            {
                                const double v1012 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[3]);
                                v1013 = v1012;
                            }
                            else
                            {
                                v1013 = 0x119799812dea11p-92;
                            }

                            const float v1014 = static_cast<float>(v1013);
                            v1056 = v1014;
                        }
                        else
                        {
                            const float v1015 = (v998 + 0xa00000p-20f);
                            const bool v1016 = (v1015 <= 0x800000p-22f);
                            float v1029;
                            size_t v1030;
                            if (v1016)
                            {
                                const float v1017 = (v998 + 0xa00000p-20f);
                                const float v1018 = (v1017 / 0x800000p-22f);
                                v1029 = v1018;
                                v1030 = 0;
                            }
                            else
                            {
                                const float v1019 = (v998 + 0xa00000p-20f);
                                const bool v1020 = (v1019 <= 0x800000p-21f);
                                float v1027;
                                size_t v1028;
                                if (v1020)
                                {
                                    const float v1021 = (v998 + 0xa00000p-20f);
                                    const float v1022 = (v1021 - 0x800000p-22f);
                                    const float v1023 = (v1022 / 0x800000p-22f);
                                    v1027 = v1023;
                                    v1028 = 1;
                                }
                                else
                                {
                                    const float v1024 = (v998 + 0xa00000p-20f);
                                    const float v1025 = (v1024 - 0x800000p-21f);
                                    const float v1026 = (v1025 / 0x800000p-22f);
                                    v1027 = v1026;
                                    v1028 = 2;
                                }

                                v1029 = v1027;
                                v1030 = v1028;
                            }

                            const double v1031 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[v1030]);
                            const bool v1032 = (0x119799812dea11p-92 <= v1031);
                            double v1034;
                            if (v1032)
                            {
                                const double v1033 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[v1030]);
                                v1034 = v1033;
                            }
                            else
                            {
                                v1034 = 0x119799812dea11p-92;
                            }

                            const bool v1035 = (v1030 < 3);
                            size_t v1037;
                            if (v1035)
                            {
                                const size_t v1036 = (static_cast<size_t>(v1030) + static_cast<size_t>(1));
                                v1037 = v1036;
                            }
                            else
                            {
                                v1037 = 0;
                            }

                            const double v1038 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[v1037]);
                            const bool v1039 = (0x119799812dea11p-92 <= v1038);
                            double v1044;
                            if (v1039)
                            {
                                const bool v1040 = (v1030 < 3);
                                size_t v1042;
                                if (v1040)
                                {
                                    const size_t v1041 = (static_cast<size_t>(v1030) + static_cast<size_t>(1));
                                    v1042 = v1041;
                                }
                                else
                                {
                                    v1042 = 0;
                                }

                                const double v1043 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[v1042]);
                                v1044 = v1043;
                            }
                            else
                            {
                                v1044 = 0x119799812dea11p-92;
                            }

                            const bool v1045 = (v1034 == v1044);
                            const bool v1046 = (v1045 == true);
                            float v1055;
                            if (v1046)
                            {
                                const float v1047 = static_cast<float>(v1034);
                                v1055 = v1047;
                            }
                            else
                            {
                                const double v1048 = static_cast<double>(v1029);
                                const double v1049 = (v1044 / v1034);
                                const double v1050 = std::log(v1049);
                                const double v1051 = (v1048 * v1050);
                                const double v1052 = std::exp(v1051);
                                const double v1053 = (v1034 * v1052);
                                const float v1054 = static_cast<float>(v1053);
                                v1055 = v1054;
                            }

                            v1056 = v1055;
                        }

                        v1057 = v1056;
                    }

                    const float v1058 = (v998 + 0xa00000p-20f);
                    const float v1059 = (v1058 * v1057);
                    const float v1060 = (v1059 * 0x800000p-21f);
                    const float v1061 = std::floor(v1060);
                    const double v1062 = static_cast<double>(v1061);
                    const std::int64_t v1063 = CodegenInteger::SaturatingFromFloat(v1062);
                    const std::int64_t v1064 = CodegenInteger::FloorMod(v1063, static_cast<std::int64_t>(4LL));
                    const float v1065 = (v1060 - v1061);
                    const size_t v1066 = static_cast<size_t>(v1064);
                    v1067 = v995;
                    v1068 = v998;
                    v1069 = v997;
                    v1070 = v1065;
                    v1071 = v1066;
                }
                else
                {
                    v1067 = v984;
                    v1068 = v985;
                    v1069 = v987;
                    v1070 = v988;
                    v1071 = v989;
                }

                const double v1072 = static_cast<double>(state.m_spec.m_model.m_tracking.m_portamento[v1071]);
                const bool v1073 = (0x119799812dea11p-92 <= v1072);
                double v1075;
                if (v1073)
                {
                    const double v1074 = static_cast<double>(state.m_spec.m_model.m_tracking.m_portamento[v1071]);
                    v1075 = v1074;
                }
                else
                {
                    v1075 = 0x119799812dea11p-92;
                }

                const bool v1076 = (v1071 < 3);
                size_t v1078;
                if (v1076)
                {
                    const size_t v1077 = (static_cast<size_t>(v1071) + static_cast<size_t>(1));
                    v1078 = v1077;
                }
                else
                {
                    v1078 = 0;
                }

                const double v1079 = static_cast<double>(state.m_spec.m_model.m_tracking.m_portamento[v1078]);
                const bool v1080 = (0x119799812dea11p-92 <= v1079);
                double v1085;
                if (v1080)
                {
                    const bool v1081 = (v1071 < 3);
                    size_t v1083;
                    if (v1081)
                    {
                        const size_t v1082 = (static_cast<size_t>(v1071) + static_cast<size_t>(1));
                        v1083 = v1082;
                    }
                    else
                    {
                        v1083 = 0;
                    }

                    const double v1084 = static_cast<double>(state.m_spec.m_model.m_tracking.m_portamento[v1083]);
                    v1085 = v1084;
                }
                else
                {
                    v1085 = 0x119799812dea11p-92;
                }

                const bool v1086 = (v1075 == v1085);
                const bool v1087 = (v1086 == true);
                float v1096;
                if (v1087)
                {
                    const float v1088 = static_cast<float>(v1075);
                    v1096 = v1088;
                }
                else
                {
                    const double v1089 = static_cast<double>(v1070);
                    const double v1090 = (v1085 / v1075);
                    const double v1091 = std::log(v1090);
                    const double v1092 = (v1089 * v1091);
                    const double v1093 = std::exp(v1092);
                    const double v1094 = (v1075 * v1093);
                    const float v1095 = static_cast<float>(v1094);
                    v1096 = v1095;
                }

                const float v1097 = (v1067 - v990);
                const float v1098 = (v1096 * v1097);
                const float v1099 = (v990 + v1098);
                const bool v1100 = (v991 < v996);
                float v1151;
                if (v1100)
                {
                    const double v1101 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v1071]);
                    const bool v1102 = (0x119799812dea11p-92 <= v1101);
                    double v1104;
                    if (v1102)
                    {
                        const double v1103 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v1071]);
                        v1104 = v1103;
                    }
                    else
                    {
                        v1104 = 0x119799812dea11p-92;
                    }

                    const bool v1105 = (v1071 < 3);
                    size_t v1107;
                    if (v1105)
                    {
                        const size_t v1106 = (static_cast<size_t>(v1071) + static_cast<size_t>(1));
                        v1107 = v1106;
                    }
                    else
                    {
                        v1107 = 0;
                    }

                    const double v1108 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v1107]);
                    const bool v1109 = (0x119799812dea11p-92 <= v1108);
                    double v1114;
                    if (v1109)
                    {
                        const bool v1110 = (v1071 < 3);
                        size_t v1112;
                        if (v1110)
                        {
                            const size_t v1111 = (static_cast<size_t>(v1071) + static_cast<size_t>(1));
                            v1112 = v1111;
                        }
                        else
                        {
                            v1112 = 0;
                        }

                        const double v1113 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v1112]);
                        v1114 = v1113;
                    }
                    else
                    {
                        v1114 = 0x119799812dea11p-92;
                    }

                    const bool v1115 = (v1104 == v1114);
                    const bool v1116 = (v1115 == true);
                    float v1125;
                    if (v1116)
                    {
                        const float v1117 = static_cast<float>(v1104);
                        v1125 = v1117;
                    }
                    else
                    {
                        const double v1118 = static_cast<double>(v1070);
                        const double v1119 = (v1114 / v1104);
                        const double v1120 = std::log(v1119);
                        const double v1121 = (v1118 * v1120);
                        const double v1122 = std::exp(v1121);
                        const double v1123 = (v1104 * v1122);
                        const float v1124 = static_cast<float>(v1123);
                        v1125 = v1124;
                    }

                    v1151 = v1125;
                }
                else
                {
                    const double v1126 = static_cast<double>(state.m_spec.m_model.m_tracking.m_decay[v1071]);
                    const bool v1127 = (0x119799812dea11p-92 <= v1126);
                    double v1129;
                    if (v1127)
                    {
                        const double v1128 = static_cast<double>(state.m_spec.m_model.m_tracking.m_decay[v1071]);
                        v1129 = v1128;
                    }
                    else
                    {
                        v1129 = 0x119799812dea11p-92;
                    }

                    const bool v1130 = (v1071 < 3);
                    size_t v1132;
                    if (v1130)
                    {
                        const size_t v1131 = (static_cast<size_t>(v1071) + static_cast<size_t>(1));
                        v1132 = v1131;
                    }
                    else
                    {
                        v1132 = 0;
                    }

                    const double v1133 = static_cast<double>(state.m_spec.m_model.m_tracking.m_decay[v1132]);
                    const bool v1134 = (0x119799812dea11p-92 <= v1133);
                    double v1139;
                    if (v1134)
                    {
                        const bool v1135 = (v1071 < 3);
                        size_t v1137;
                        if (v1135)
                        {
                            const size_t v1136 = (static_cast<size_t>(v1071) + static_cast<size_t>(1));
                            v1137 = v1136;
                        }
                        else
                        {
                            v1137 = 0;
                        }

                        const double v1138 = static_cast<double>(state.m_spec.m_model.m_tracking.m_decay[v1137]);
                        v1139 = v1138;
                    }
                    else
                    {
                        v1139 = 0x119799812dea11p-92;
                    }

                    const bool v1140 = (v1129 == v1139);
                    const bool v1141 = (v1140 == true);
                    float v1150;
                    if (v1141)
                    {
                        const float v1142 = static_cast<float>(v1129);
                        v1150 = v1142;
                    }
                    else
                    {
                        const double v1143 = static_cast<double>(v1070);
                        const double v1144 = (v1139 / v1129);
                        const double v1145 = std::log(v1144);
                        const double v1146 = (v1143 * v1145);
                        const double v1147 = std::exp(v1146);
                        const double v1148 = (v1129 * v1147);
                        const float v1149 = static_cast<float>(v1148);
                        v1150 = v1149;
                    }

                    v1151 = v1150;
                }

                const float v1152 = (v996 - v991);
                const float v1153 = (v1151 * v1152);
                const float v1154 = (v991 + v1153);
                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v1067;
                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v1068;
                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v996;
                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v1069;
                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983])) = v1070;
                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983])) = v1071;
                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v1099;
                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v1154;
                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v992;
            }
            else
            {
                const float v1155 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_matcher.m_atoms[v983]);
                const float v1156 = (v985 + v1155);
                struct loop_v1157_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v1157_Type loop_v1157;
                loop_v1157.m_fst = false;
                loop_v1157.m_snd = 0;
                for (std::size_t v1158 = 0; v1158 < v341; ++v1158)
                {
                    const bool v1159 = (loop_v1157.m_snd < 256);
                    bool v1189;
                    bool v1190;
                    size_t v1191;
                    if (v1159)
                    {
                        const float v1160 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_matcher.m_peaks[loop_v1157.m_snd]);
                        const float v1161 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_matcher.m_peaks[loop_v1157.m_snd]);
                        const bool v1162 = (v1156 < v1160);
                        bool v1186;
                        bool v1187;
                        size_t v1188;
                        if (v1162)
                        {
                            v1186 = true;
                            v1187 = false;
                            v1188 = loop_v1157.m_snd;
                        }
                        else
                        {
                            const float v1163 = (v1160 - v985);
                            const bool v1164 = (v1163 < 0.0f);
                            float v1166;
                            if (v1164)
                            {
                                const float v1165 = (-v1163);
                                v1166 = v1165;
                            }
                            else
                            {
                                v1166 = v1163;
                            }

                            const bool v1167 = (v1155 < v1166);
                            bool v1168;
                            if (v1167)
                            {
                                v1168 = true;
                            }
                            else
                            {
                                v1168 = false;
                            }

                            bool v1172;
                            if (v1168)
                            {
                                v1172 = true;
                            }
                            else
                            {
                                const float v1169 = (v1161 / v991);
                                const bool v1170 = (v1169 < 0x83126fp-33f);
                                bool v1171;
                                if (v1170)
                                {
                                    v1171 = true;
                                }
                                else
                                {
                                    v1171 = false;
                                }

                                v1172 = v1171;
                            }

                            const bool v1173 = (v1172 == true);
                            float v1180;
                            if (v1173)
                            {
                                const float v1174 = (-1.0f);
                                v1180 = v1174;
                            }
                            else
                            {
                                const bool v1175 = (v1155 <= 0.0f);
                                float v1179;
                                if (v1175)
                                {
                                    v1179 = v1161;
                                }
                                else
                                {
                                    const float v1176 = (v1166 / v1155);
                                    const float v1177 = (1.0f - v1176);
                                    const float v1178 = (v1161 * v1177);
                                    v1179 = v1178;
                                }

                                v1180 = v1179;
                            }

                            const bool v1181 = (v991 < v1180);
                            bool v1183;
                            bool v1184;
                            size_t v1185;
                            if (v1181)
                            {
                                v1183 = true;
                                v1184 = true;
                                v1185 = loop_v1157.m_snd;
                            }
                            else
                            {
                                const size_t v1182 = (static_cast<size_t>(loop_v1157.m_snd) + static_cast<size_t>(1));
                                v1183 = false;
                                v1184 = false;
                                v1185 = v1182;
                            }

                            v1186 = v1183;
                            v1187 = v1184;
                            v1188 = v1185;
                        }

                        v1189 = v1186;
                        v1190 = v1187;
                        v1191 = v1188;
                    }
                    else
                    {
                        v1189 = true;
                        v1190 = false;
                        v1191 = loop_v1157.m_snd;
                    }

                    loop_v1157.m_fst = v1190;
                    loop_v1157.m_snd = v1191;
                    if (v1189)
                    {
                        break;
                    }
                }

                const bool v1192 = (loop_v1157.m_fst == true);
                float v1249;
                float v1250;
                if (v1192)
                {
                    v1249 = v990;
                    v1250 = 0.0f;
                }
                else
                {
                    const double v1193 = static_cast<double>(state.m_spec.m_model.m_tracking.m_portamento[v989]);
                    const bool v1194 = (0x119799812dea11p-92 <= v1193);
                    double v1196;
                    if (v1194)
                    {
                        const double v1195 = static_cast<double>(state.m_spec.m_model.m_tracking.m_portamento[v989]);
                        v1196 = v1195;
                    }
                    else
                    {
                        v1196 = 0x119799812dea11p-92;
                    }

                    const bool v1197 = (v989 < 3);
                    size_t v1199;
                    if (v1197)
                    {
                        const size_t v1198 = (static_cast<size_t>(v989) + static_cast<size_t>(1));
                        v1199 = v1198;
                    }
                    else
                    {
                        v1199 = 0;
                    }

                    const double v1200 = static_cast<double>(state.m_spec.m_model.m_tracking.m_portamento[v1199]);
                    const bool v1201 = (0x119799812dea11p-92 <= v1200);
                    double v1206;
                    if (v1201)
                    {
                        const bool v1202 = (v989 < 3);
                        size_t v1204;
                        if (v1202)
                        {
                            const size_t v1203 = (static_cast<size_t>(v989) + static_cast<size_t>(1));
                            v1204 = v1203;
                        }
                        else
                        {
                            v1204 = 0;
                        }

                        const double v1205 = static_cast<double>(state.m_spec.m_model.m_tracking.m_portamento[v1204]);
                        v1206 = v1205;
                    }
                    else
                    {
                        v1206 = 0x119799812dea11p-92;
                    }

                    const bool v1207 = (v1196 == v1206);
                    const bool v1208 = (v1207 == true);
                    float v1217;
                    if (v1208)
                    {
                        const float v1209 = static_cast<float>(v1196);
                        v1217 = v1209;
                    }
                    else
                    {
                        const double v1210 = static_cast<double>(v988);
                        const double v1211 = (v1206 / v1196);
                        const double v1212 = std::log(v1211);
                        const double v1213 = (v1210 * v1212);
                        const double v1214 = std::exp(v1213);
                        const double v1215 = (v1196 * v1214);
                        const float v1216 = static_cast<float>(v1215);
                        v1217 = v1216;
                    }

                    const float v1218 = (v984 - v990);
                    const float v1219 = (v1217 * v1218);
                    const float v1220 = (v990 + v1219);
                    const double v1221 = static_cast<double>(state.m_spec.m_model.m_tracking.m_decay[v989]);
                    const bool v1222 = (0x119799812dea11p-92 <= v1221);
                    double v1224;
                    if (v1222)
                    {
                        const double v1223 = static_cast<double>(state.m_spec.m_model.m_tracking.m_decay[v989]);
                        v1224 = v1223;
                    }
                    else
                    {
                        v1224 = 0x119799812dea11p-92;
                    }

                    const bool v1225 = (v989 < 3);
                    size_t v1227;
                    if (v1225)
                    {
                        const size_t v1226 = (static_cast<size_t>(v989) + static_cast<size_t>(1));
                        v1227 = v1226;
                    }
                    else
                    {
                        v1227 = 0;
                    }

                    const double v1228 = static_cast<double>(state.m_spec.m_model.m_tracking.m_decay[v1227]);
                    const bool v1229 = (0x119799812dea11p-92 <= v1228);
                    double v1234;
                    if (v1229)
                    {
                        const bool v1230 = (v989 < 3);
                        size_t v1232;
                        if (v1230)
                        {
                            const size_t v1231 = (static_cast<size_t>(v989) + static_cast<size_t>(1));
                            v1232 = v1231;
                        }
                        else
                        {
                            v1232 = 0;
                        }

                        const double v1233 = static_cast<double>(state.m_spec.m_model.m_tracking.m_decay[v1232]);
                        v1234 = v1233;
                    }
                    else
                    {
                        v1234 = 0x119799812dea11p-92;
                    }

                    const bool v1235 = (v1224 == v1234);
                    const bool v1236 = (v1235 == true);
                    float v1245;
                    if (v1236)
                    {
                        const float v1237 = static_cast<float>(v1224);
                        v1245 = v1237;
                    }
                    else
                    {
                        const double v1238 = static_cast<double>(v988);
                        const double v1239 = (v1234 / v1224);
                        const double v1240 = std::log(v1239);
                        const double v1241 = (v1238 * v1240);
                        const double v1242 = std::exp(v1241);
                        const double v1243 = (v1224 * v1242);
                        const float v1244 = static_cast<float>(v1243);
                        v1245 = v1244;
                    }

                    const float v1246 = (0.0f - v991);
                    const float v1247 = (v1245 * v1246);
                    const float v1248 = (v991 + v1247);
                    v1249 = v1220;
                    v1250 = v1248;
                }

                const float v1251 = 0.0f;
                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v984;
                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v985;
                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v1251;
                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v987;
                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983])) = v988;
                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983])) = v989;
                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v1249;
                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v1250;
                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v983]) = v992;
            }

        }

        [[maybe_unused]] size_t loop_v1252;
        loop_v1252 = v342;
        for (std::size_t v1253 = 0; v1253 < v341; ++v1253)
        {
            const float v1254 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v1253]);
            const float v1255 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v1253]);
            const float v1256 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_extraction.m_peaks.m_entries[v1253]);
            const bool v1257 = state.m_core.m_stream.m_machine.m_model.m_claimed[v1253];
            const bool v1258 = !v1257;
            bool v1261;
            if (v1258)
            {
                const bool v1259 = (0xa7c5acp-40f <= v1255);
                bool v1260;
                if (v1259)
                {
                    v1260 = true;
                }
                else
                {
                    v1260 = false;
                }

                v1261 = v1260;
            }
            else
            {
                v1261 = false;
            }

            const bool v1262 = (v1261 == true);
            size_t v1393;
            if (v1262)
            {
                const bool v1263 = (loop_v1252 < 512);
                size_t v1392;
                if (v1263)
                {
                    const float v1264 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_matcher.m_peaks[v1253]);
                    const float v1265 = (v1264 + 0xa00000p-20f);
                    const bool v1266 = (v1265 <= 0.0f);
                    float v1321;
                    if (v1266)
                    {
                        const double v1267 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[0]);
                        const bool v1268 = (0x119799812dea11p-92 <= v1267);
                        double v1270;
                        if (v1268)
                        {
                            const double v1269 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[0]);
                            v1270 = v1269;
                        }
                        else
                        {
                            v1270 = 0x119799812dea11p-92;
                        }

                        const float v1271 = static_cast<float>(v1270);
                        v1321 = v1271;
                    }
                    else
                    {
                        const float v1272 = (v1264 + 0xa00000p-20f);
                        const bool v1273 = (0xc00000p-21f < v1272);
                        float v1320;
                        if (v1273)
                        {
                            const double v1274 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[3]);
                            const bool v1275 = (0x119799812dea11p-92 <= v1274);
                            double v1277;
                            if (v1275)
                            {
                                const double v1276 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[3]);
                                v1277 = v1276;
                            }
                            else
                            {
                                v1277 = 0x119799812dea11p-92;
                            }

                            const float v1278 = static_cast<float>(v1277);
                            v1320 = v1278;
                        }
                        else
                        {
                            const float v1279 = (v1264 + 0xa00000p-20f);
                            const bool v1280 = (v1279 <= 0x800000p-22f);
                            float v1293;
                            size_t v1294;
                            if (v1280)
                            {
                                const float v1281 = (v1264 + 0xa00000p-20f);
                                const float v1282 = (v1281 / 0x800000p-22f);
                                v1293 = v1282;
                                v1294 = 0;
                            }
                            else
                            {
                                const float v1283 = (v1264 + 0xa00000p-20f);
                                const bool v1284 = (v1283 <= 0x800000p-21f);
                                float v1291;
                                size_t v1292;
                                if (v1284)
                                {
                                    const float v1285 = (v1264 + 0xa00000p-20f);
                                    const float v1286 = (v1285 - 0x800000p-22f);
                                    const float v1287 = (v1286 / 0x800000p-22f);
                                    v1291 = v1287;
                                    v1292 = 1;
                                }
                                else
                                {
                                    const float v1288 = (v1264 + 0xa00000p-20f);
                                    const float v1289 = (v1288 - 0x800000p-21f);
                                    const float v1290 = (v1289 / 0x800000p-22f);
                                    v1291 = v1290;
                                    v1292 = 2;
                                }

                                v1293 = v1291;
                                v1294 = v1292;
                            }

                            const double v1295 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[v1294]);
                            const bool v1296 = (0x119799812dea11p-92 <= v1295);
                            double v1298;
                            if (v1296)
                            {
                                const double v1297 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[v1294]);
                                v1298 = v1297;
                            }
                            else
                            {
                                v1298 = 0x119799812dea11p-92;
                            }

                            const bool v1299 = (v1294 < 3);
                            size_t v1301;
                            if (v1299)
                            {
                                const size_t v1300 = (static_cast<size_t>(v1294) + static_cast<size_t>(1));
                                v1301 = v1300;
                            }
                            else
                            {
                                v1301 = 0;
                            }

                            const double v1302 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[v1301]);
                            const bool v1303 = (0x119799812dea11p-92 <= v1302);
                            double v1308;
                            if (v1303)
                            {
                                const bool v1304 = (v1294 < 3);
                                size_t v1306;
                                if (v1304)
                                {
                                    const size_t v1305 = (static_cast<size_t>(v1294) + static_cast<size_t>(1));
                                    v1306 = v1305;
                                }
                                else
                                {
                                    v1306 = 0;
                                }

                                const double v1307 = static_cast<double>(state.m_spec.m_model.m_tracking.m_linearFrequency[v1306]);
                                v1308 = v1307;
                            }
                            else
                            {
                                v1308 = 0x119799812dea11p-92;
                            }

                            const bool v1309 = (v1298 == v1308);
                            const bool v1310 = (v1309 == true);
                            float v1319;
                            if (v1310)
                            {
                                const float v1311 = static_cast<float>(v1298);
                                v1319 = v1311;
                            }
                            else
                            {
                                const double v1312 = static_cast<double>(v1293);
                                const double v1313 = (v1308 / v1298);
                                const double v1314 = std::log(v1313);
                                const double v1315 = (v1312 * v1314);
                                const double v1316 = std::exp(v1315);
                                const double v1317 = (v1298 * v1316);
                                const float v1318 = static_cast<float>(v1317);
                                v1319 = v1318;
                            }

                            v1320 = v1319;
                        }

                        v1321 = v1320;
                    }

                    const float v1322 = (v1264 + 0xa00000p-20f);
                    const float v1323 = (v1322 * v1321);
                    const float v1324 = (v1323 * 0x800000p-21f);
                    const float v1325 = std::floor(v1324);
                    const double v1326 = static_cast<double>(v1325);
                    const std::int64_t v1327 = CodegenInteger::SaturatingFromFloat(v1326);
                    const std::int64_t v1328 = CodegenInteger::FloorMod(v1327, static_cast<std::int64_t>(4LL));
                    const float v1329 = (v1324 - v1325);
                    const size_t v1330 = static_cast<size_t>(v1328);
                    const double v1331 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v1330]);
                    const bool v1332 = (0x119799812dea11p-92 <= v1331);
                    double v1334;
                    if (v1332)
                    {
                        const double v1333 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v1330]);
                        v1334 = v1333;
                    }
                    else
                    {
                        v1334 = 0x119799812dea11p-92;
                    }

                    const bool v1335 = (v1330 < 3);
                    size_t v1337;
                    if (v1335)
                    {
                        const size_t v1336 = (static_cast<size_t>(v1330) + static_cast<size_t>(1));
                        v1337 = v1336;
                    }
                    else
                    {
                        v1337 = 0;
                    }

                    const double v1338 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v1337]);
                    const bool v1339 = (0x119799812dea11p-92 <= v1338);
                    double v1344;
                    if (v1339)
                    {
                        const bool v1340 = (v1330 < 3);
                        size_t v1342;
                        if (v1340)
                        {
                            const size_t v1341 = (static_cast<size_t>(v1330) + static_cast<size_t>(1));
                            v1342 = v1341;
                        }
                        else
                        {
                            v1342 = 0;
                        }

                        const double v1343 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v1342]);
                        v1344 = v1343;
                    }
                    else
                    {
                        v1344 = 0x119799812dea11p-92;
                    }

                    const bool v1345 = (v1334 == v1344);
                    const bool v1346 = (v1345 == true);
                    float v1355;
                    if (v1346)
                    {
                        const float v1347 = static_cast<float>(v1334);
                        v1355 = v1347;
                    }
                    else
                    {
                        const double v1348 = static_cast<double>(v1329);
                        const double v1349 = (v1344 / v1334);
                        const double v1350 = std::log(v1349);
                        const double v1351 = (v1348 * v1350);
                        const double v1352 = std::exp(v1351);
                        const double v1353 = (v1334 * v1352);
                        const float v1354 = static_cast<float>(v1353);
                        v1355 = v1354;
                    }

                    const float v1356 = (v1255 - 0.0f);
                    const float v1357 = (v1355 * v1356);
                    const float v1358 = (0.0f + v1357);
                    const bool v1359 = (0xa7c5acp-40f <= v1358);
                    float v1388;
                    if (v1359)
                    {
                        const double v1360 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v1330]);
                        const bool v1361 = (0x119799812dea11p-92 <= v1360);
                        double v1363;
                        if (v1361)
                        {
                            const double v1362 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v1330]);
                            v1363 = v1362;
                        }
                        else
                        {
                            v1363 = 0x119799812dea11p-92;
                        }

                        const bool v1364 = (v1330 < 3);
                        size_t v1366;
                        if (v1364)
                        {
                            const size_t v1365 = (static_cast<size_t>(v1330) + static_cast<size_t>(1));
                            v1366 = v1365;
                        }
                        else
                        {
                            v1366 = 0;
                        }

                        const double v1367 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v1366]);
                        const bool v1368 = (0x119799812dea11p-92 <= v1367);
                        double v1373;
                        if (v1368)
                        {
                            const bool v1369 = (v1330 < 3);
                            size_t v1371;
                            if (v1369)
                            {
                                const size_t v1370 = (static_cast<size_t>(v1330) + static_cast<size_t>(1));
                                v1371 = v1370;
                            }
                            else
                            {
                                v1371 = 0;
                            }

                            const double v1372 = static_cast<double>(state.m_spec.m_model.m_tracking.m_attack[v1371]);
                            v1373 = v1372;
                        }
                        else
                        {
                            v1373 = 0x119799812dea11p-92;
                        }

                        const bool v1374 = (v1363 == v1373);
                        const bool v1375 = (v1374 == true);
                        float v1384;
                        if (v1375)
                        {
                            const float v1376 = static_cast<float>(v1363);
                            v1384 = v1376;
                        }
                        else
                        {
                            const double v1377 = static_cast<double>(v1329);
                            const double v1378 = (v1373 / v1363);
                            const double v1379 = std::log(v1378);
                            const double v1380 = (v1377 * v1379);
                            const double v1381 = std::exp(v1380);
                            const double v1382 = (v1363 * v1381);
                            const float v1383 = static_cast<float>(v1382);
                            v1384 = v1383;
                        }

                        const float v1385 = (v1255 - 0.0f);
                        const float v1386 = (v1384 * v1385);
                        const float v1387 = (0.0f + v1386);
                        v1388 = v1387;
                    }
                    else
                    {
                        v1388 = 0xa7c5acp-40f;
                    }

                    const size_t v1389 = loop_v1252;
                    const double v1390 = 0.0;
                    std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1389]) = v1254;
                    std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1389]) = v1264;
                    std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1389]) = v1255;
                    std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1389]) = v1256;
                    std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1389])) = v1329;
                    std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1389])) = v1330;
                    std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1389]) = v1254;
                    std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1389]) = v1388;
                    std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1389]) = v1390;
                    const size_t v1391 = (static_cast<size_t>(loop_v1252) + static_cast<size_t>(1));
                    v1392 = v1391;
                }
                else
                {
                    v1392 = loop_v1252;
                }

                v1393 = v1392;
            }
            else
            {
                v1393 = loop_v1252;
            }

            loop_v1252 = v1393;
        }

        const size_t v1394 = (static_cast<size_t>(loop_v1252) / static_cast<size_t>(2));
        struct loop_v1395_Type
        {
        };

        [[maybe_unused]] loop_v1395_Type loop_v1395;
        for (std::size_t v1396 = 0; v1396 < v1394; ++v1396)
        {
            const size_t v1397 = (static_cast<size_t>(v1396) + static_cast<size_t>(1));
            const size_t v1398 = (static_cast<size_t>(v1394) - static_cast<size_t>(v1397));
            [[maybe_unused]] size_t loop_v1399;
            loop_v1399 = v1398;
            for (std::size_t v1400 = 0; v1400 < 12; ++v1400)
            {
                const size_t v1401 = (static_cast<size_t>(loop_v1399) * static_cast<size_t>(2));
                const size_t v1402 = (static_cast<size_t>(v1401) + static_cast<size_t>(1));
                const bool v1403 = (v1402 < loop_v1252);
                bool v1548;
                size_t v1549;
                if (v1403)
                {
                    const size_t v1404 = (static_cast<size_t>(v1402) + static_cast<size_t>(1));
                    const bool v1405 = (v1404 < loop_v1252);
                    bool v1546;
                    size_t v1547;
                    if (v1405)
                    {
                        const float v1414 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]);
                        const float v1424 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1404]);
                        const double v1426 = static_cast<double>(v1414);
                        const bool v1427 = std::isfinite(v1426);
                        const bool v1428 = (v1427 == true);
                        bool v1435;
                        if (v1428)
                        {
                            const double v1429 = static_cast<double>(v1424);
                            const bool v1430 = std::isfinite(v1429);
                            const bool v1431 = !v1430;
                            bool v1434;
                            if (v1431)
                            {
                                v1434 = true;
                            }
                            else
                            {
                                const bool v1432 = (v1424 < v1414);
                                bool v1433;
                                if (v1432)
                                {
                                    v1433 = true;
                                }
                                else
                                {
                                    v1433 = false;
                                }

                                v1434 = v1433;
                            }

                            v1435 = v1434;
                        }
                        else
                        {
                            v1435 = false;
                        }

                        const bool v1436 = (v1435 == true);
                        size_t v1437;
                        if (v1436)
                        {
                            v1437 = v1404;
                        }
                        else
                        {
                            v1437 = v1402;
                        }

                        const float v1446 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                        const float v1456 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]);
                        const double v1458 = static_cast<double>(v1446);
                        const bool v1459 = std::isfinite(v1458);
                        const bool v1460 = (v1459 == true);
                        bool v1467;
                        if (v1460)
                        {
                            const double v1461 = static_cast<double>(v1456);
                            const bool v1462 = std::isfinite(v1461);
                            const bool v1463 = !v1462;
                            bool v1466;
                            if (v1463)
                            {
                                v1466 = true;
                            }
                            else
                            {
                                const bool v1464 = (v1456 < v1446);
                                bool v1465;
                                if (v1464)
                                {
                                    v1465 = true;
                                }
                                else
                                {
                                    v1465 = false;
                                }

                                v1466 = v1465;
                            }

                            v1467 = v1466;
                        }
                        else
                        {
                            v1467 = false;
                        }

                        const bool v1468 = (v1467 == true);
                        bool v1490;
                        size_t v1491;
                        if (v1468)
                        {
                            const float v1470 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const float v1471 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const float v1472 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const float v1473 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const float v1474 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]));
                            const size_t v1475 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]));
                            const float v1476 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const float v1477 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const double v1478 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const float v1480 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]);
                            const float v1481 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]);
                            const float v1482 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]);
                            const float v1483 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]);
                            const float v1484 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]));
                            const size_t v1485 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]));
                            const float v1486 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]);
                            const float v1487 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]);
                            const double v1488 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]);
                            const size_t v1489 = loop_v1399;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1489]) = v1480;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1489]) = v1481;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1489]) = v1482;
                            std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1489]) = v1483;
                            std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1489])) = v1484;
                            std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1489])) = v1485;
                            std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1489]) = v1486;
                            std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1489]) = v1487;
                            std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1489]) = v1488;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]) = v1470;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]) = v1471;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]) = v1472;
                            std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]) = v1473;
                            std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437])) = v1474;
                            std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437])) = v1475;
                            std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]) = v1476;
                            std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]) = v1477;
                            std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1437]) = v1478;
                            v1490 = false;
                            v1491 = v1437;
                        }
                        else
                        {
                            v1490 = true;
                            v1491 = loop_v1399;
                        }

                        v1546 = v1490;
                        v1547 = v1491;
                    }
                    else
                    {
                        const float v1500 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                        const float v1510 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]);
                        const double v1512 = static_cast<double>(v1500);
                        const bool v1513 = std::isfinite(v1512);
                        const bool v1514 = (v1513 == true);
                        bool v1521;
                        if (v1514)
                        {
                            const double v1515 = static_cast<double>(v1510);
                            const bool v1516 = std::isfinite(v1515);
                            const bool v1517 = !v1516;
                            bool v1520;
                            if (v1517)
                            {
                                v1520 = true;
                            }
                            else
                            {
                                const bool v1518 = (v1510 < v1500);
                                bool v1519;
                                if (v1518)
                                {
                                    v1519 = true;
                                }
                                else
                                {
                                    v1519 = false;
                                }

                                v1520 = v1519;
                            }

                            v1521 = v1520;
                        }
                        else
                        {
                            v1521 = false;
                        }

                        const bool v1522 = (v1521 == true);
                        bool v1544;
                        size_t v1545;
                        if (v1522)
                        {
                            const float v1524 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const float v1525 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const float v1526 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const float v1527 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const float v1528 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]));
                            const size_t v1529 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]));
                            const float v1530 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const float v1531 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const double v1532 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1399]);
                            const float v1534 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]);
                            const float v1535 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]);
                            const float v1536 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]);
                            const float v1537 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]);
                            const float v1538 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]));
                            const size_t v1539 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]));
                            const float v1540 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]);
                            const float v1541 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]);
                            const double v1542 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]);
                            const size_t v1543 = loop_v1399;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1543]) = v1534;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1543]) = v1535;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1543]) = v1536;
                            std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1543]) = v1537;
                            std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1543])) = v1538;
                            std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1543])) = v1539;
                            std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1543]) = v1540;
                            std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1543]) = v1541;
                            std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1543]) = v1542;
                            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]) = v1524;
                            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]) = v1525;
                            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]) = v1526;
                            std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]) = v1527;
                            std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402])) = v1528;
                            std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402])) = v1529;
                            std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]) = v1530;
                            std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]) = v1531;
                            std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1402]) = v1532;
                            v1544 = false;
                            v1545 = v1402;
                        }
                        else
                        {
                            v1544 = true;
                            v1545 = loop_v1399;
                        }

                        v1546 = v1544;
                        v1547 = v1545;
                    }

                    v1548 = v1546;
                    v1549 = v1547;
                }
                else
                {
                    v1548 = true;
                    v1549 = loop_v1399;
                }

                loop_v1399 = v1549;
                if (v1548)
                {
                    break;
                }
            }

        }

        const size_t v1550 = loop_v1252;
        struct loop_v1551_Type
        {
        };

        [[maybe_unused]] loop_v1551_Type loop_v1551;
        for (std::size_t v1552 = 0; v1552 < v1550; ++v1552)
        {
            const size_t v1553 = (static_cast<size_t>(v1552) + static_cast<size_t>(1));
            const size_t v1554 = (static_cast<size_t>(loop_v1252) - static_cast<size_t>(v1553));
            const bool v1555 = (0 < v1554);
            if (v1555)
            {
                const float v1557 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const float v1558 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const float v1559 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const float v1560 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const float v1561 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]));
                const size_t v1562 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]));
                const float v1563 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const float v1564 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const double v1565 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[0]);
                const float v1567 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]);
                const float v1568 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]);
                const float v1569 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]);
                const float v1570 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]);
                const float v1571 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]));
                const size_t v1572 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]));
                const float v1573 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]);
                const float v1574 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]);
                const double v1575 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]);
                const size_t v1576 = 0;
                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1576]) = v1567;
                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1576]) = v1568;
                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1576]) = v1569;
                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1576]) = v1570;
                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1576])) = v1571;
                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1576])) = v1572;
                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1576]) = v1573;
                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1576]) = v1574;
                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1576]) = v1575;
                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]) = v1557;
                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]) = v1558;
                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]) = v1559;
                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]) = v1560;
                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554])) = v1561;
                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554])) = v1562;
                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]) = v1563;
                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]) = v1564;
                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1554]) = v1565;
                [[maybe_unused]] size_t loop_v1577;
                loop_v1577 = 0;
                for (std::size_t v1578 = 0; v1578 < 12; ++v1578)
                {
                    const size_t v1579 = (static_cast<size_t>(loop_v1577) * static_cast<size_t>(2));
                    const size_t v1580 = (static_cast<size_t>(v1579) + static_cast<size_t>(1));
                    const bool v1581 = (v1580 < v1554);
                    bool v1726;
                    size_t v1727;
                    if (v1581)
                    {
                        const size_t v1582 = (static_cast<size_t>(v1580) + static_cast<size_t>(1));
                        const bool v1583 = (v1582 < v1554);
                        bool v1724;
                        size_t v1725;
                        if (v1583)
                        {
                            const float v1592 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]);
                            const float v1602 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1582]);
                            const double v1604 = static_cast<double>(v1592);
                            const bool v1605 = std::isfinite(v1604);
                            const bool v1606 = (v1605 == true);
                            bool v1613;
                            if (v1606)
                            {
                                const double v1607 = static_cast<double>(v1602);
                                const bool v1608 = std::isfinite(v1607);
                                const bool v1609 = !v1608;
                                bool v1612;
                                if (v1609)
                                {
                                    v1612 = true;
                                }
                                else
                                {
                                    const bool v1610 = (v1602 < v1592);
                                    bool v1611;
                                    if (v1610)
                                    {
                                        v1611 = true;
                                    }
                                    else
                                    {
                                        v1611 = false;
                                    }

                                    v1612 = v1611;
                                }

                                v1613 = v1612;
                            }
                            else
                            {
                                v1613 = false;
                            }

                            const bool v1614 = (v1613 == true);
                            size_t v1615;
                            if (v1614)
                            {
                                v1615 = v1582;
                            }
                            else
                            {
                                v1615 = v1580;
                            }

                            const float v1624 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                            const float v1634 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]);
                            const double v1636 = static_cast<double>(v1624);
                            const bool v1637 = std::isfinite(v1636);
                            const bool v1638 = (v1637 == true);
                            bool v1645;
                            if (v1638)
                            {
                                const double v1639 = static_cast<double>(v1634);
                                const bool v1640 = std::isfinite(v1639);
                                const bool v1641 = !v1640;
                                bool v1644;
                                if (v1641)
                                {
                                    v1644 = true;
                                }
                                else
                                {
                                    const bool v1642 = (v1634 < v1624);
                                    bool v1643;
                                    if (v1642)
                                    {
                                        v1643 = true;
                                    }
                                    else
                                    {
                                        v1643 = false;
                                    }

                                    v1644 = v1643;
                                }

                                v1645 = v1644;
                            }
                            else
                            {
                                v1645 = false;
                            }

                            const bool v1646 = (v1645 == true);
                            bool v1668;
                            size_t v1669;
                            if (v1646)
                            {
                                const float v1648 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const float v1649 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const float v1650 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const float v1651 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const float v1652 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]));
                                const size_t v1653 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]));
                                const float v1654 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const float v1655 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const double v1656 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const float v1658 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]);
                                const float v1659 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]);
                                const float v1660 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]);
                                const float v1661 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]);
                                const float v1662 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]));
                                const size_t v1663 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]));
                                const float v1664 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]);
                                const float v1665 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]);
                                const double v1666 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]);
                                const size_t v1667 = loop_v1577;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1667]) = v1658;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1667]) = v1659;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1667]) = v1660;
                                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1667]) = v1661;
                                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1667])) = v1662;
                                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1667])) = v1663;
                                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1667]) = v1664;
                                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1667]) = v1665;
                                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1667]) = v1666;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]) = v1648;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]) = v1649;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]) = v1650;
                                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]) = v1651;
                                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615])) = v1652;
                                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615])) = v1653;
                                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]) = v1654;
                                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]) = v1655;
                                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1615]) = v1656;
                                v1668 = false;
                                v1669 = v1615;
                            }
                            else
                            {
                                v1668 = true;
                                v1669 = loop_v1577;
                            }

                            v1724 = v1668;
                            v1725 = v1669;
                        }
                        else
                        {
                            const float v1678 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                            const float v1688 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]);
                            const double v1690 = static_cast<double>(v1678);
                            const bool v1691 = std::isfinite(v1690);
                            const bool v1692 = (v1691 == true);
                            bool v1699;
                            if (v1692)
                            {
                                const double v1693 = static_cast<double>(v1688);
                                const bool v1694 = std::isfinite(v1693);
                                const bool v1695 = !v1694;
                                bool v1698;
                                if (v1695)
                                {
                                    v1698 = true;
                                }
                                else
                                {
                                    const bool v1696 = (v1688 < v1678);
                                    bool v1697;
                                    if (v1696)
                                    {
                                        v1697 = true;
                                    }
                                    else
                                    {
                                        v1697 = false;
                                    }

                                    v1698 = v1697;
                                }

                                v1699 = v1698;
                            }
                            else
                            {
                                v1699 = false;
                            }

                            const bool v1700 = (v1699 == true);
                            bool v1722;
                            size_t v1723;
                            if (v1700)
                            {
                                const float v1702 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const float v1703 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const float v1704 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const float v1705 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const float v1706 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]));
                                const size_t v1707 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]));
                                const float v1708 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const float v1709 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const double v1710 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1577]);
                                const float v1712 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]);
                                const float v1713 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]);
                                const float v1714 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]);
                                const float v1715 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]);
                                const float v1716 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]));
                                const size_t v1717 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]));
                                const float v1718 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]);
                                const float v1719 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]);
                                const double v1720 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]);
                                const size_t v1721 = loop_v1577;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1721]) = v1712;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1721]) = v1713;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1721]) = v1714;
                                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1721]) = v1715;
                                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1721])) = v1716;
                                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1721])) = v1717;
                                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1721]) = v1718;
                                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1721]) = v1719;
                                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1721]) = v1720;
                                std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]) = v1702;
                                std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]) = v1703;
                                std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]) = v1704;
                                std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]) = v1705;
                                std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580])) = v1706;
                                std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580])) = v1707;
                                std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]) = v1708;
                                std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]) = v1709;
                                std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1580]) = v1710;
                                v1722 = false;
                                v1723 = v1580;
                            }
                            else
                            {
                                v1722 = true;
                                v1723 = loop_v1577;
                            }

                            v1724 = v1722;
                            v1725 = v1723;
                        }

                        v1726 = v1724;
                        v1727 = v1725;
                    }
                    else
                    {
                        v1726 = true;
                        v1727 = loop_v1577;
                    }

                    loop_v1577 = v1727;
                    if (v1726)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1728 = (loop_v1252 < state.m_spec.m_model.m_tracking.m_budget);
        size_t v1729;
        if (v1728)
        {
            v1729 = loop_v1252;
        }
        else
        {
            v1729 = state.m_spec.m_model.m_tracking.m_budget;
        }

        [[maybe_unused]] size_t loop_v1730;
        loop_v1730 = 0;
        for (std::size_t v1731 = 0; v1731 < v1729; ++v1731)
        {
            const bool v1732 = (loop_v1730 < 256);
            bool v1751;
            size_t v1752;
            if (v1732)
            {
                const float v1740 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[loop_v1730]);
                const double v1742 = static_cast<double>(v1740);
                const bool v1743 = std::isfinite(v1742);
                bool v1746;
                if (v1743)
                {
                    const bool v1744 = (0xa7c5acp-40f <= v1740);
                    bool v1745;
                    if (v1744)
                    {
                        v1745 = true;
                    }
                    else
                    {
                        v1745 = false;
                    }

                    v1746 = v1745;
                }
                else
                {
                    v1746 = false;
                }

                const bool v1747 = (v1746 == true);
                bool v1749;
                size_t v1750;
                if (v1747)
                {
                    const size_t v1748 = (static_cast<size_t>(loop_v1730) + static_cast<size_t>(1));
                    v1749 = false;
                    v1750 = v1748;
                }
                else
                {
                    v1749 = true;
                    v1750 = loop_v1730;
                }

                v1751 = v1749;
                v1752 = v1750;
            }
            else
            {
                v1751 = true;
                v1752 = loop_v1730;
            }

            loop_v1730 = v1752;
            if (v1751)
            {
                break;
            }
        }

        const size_t v1753 = loop_v1730;
        state.m_core.m_stream.m_machine.m_model.m_count = v1753;
        struct loop_v1754_Type
        {
        };

        [[maybe_unused]] loop_v1754_Type loop_v1754;
        for (std::size_t v1755 = 0; v1755 < 2048; ++v1755)
        {
            state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v1755].m_real = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v1755].m_imag = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }

        const size_t v1756 = state.m_core.m_stream.m_machine.m_model.m_count;
        struct loop_v1757_Type
        {
        };

        [[maybe_unused]] loop_v1757_Type loop_v1757;
        for (std::size_t v1758 = 0; v1758 < v1756; ++v1758)
        {
            const float v1759 = std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]);
            const float v1760 = std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]);
            const float v1761 = std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]);
            const float v1762 = std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]);
            const float v1763 = std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]));
            const size_t v1764 = std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]));
            const float v1765 = std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]);
            const float v1766 = std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]);
            const double v1767 = std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]);
            const double v1768 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_pitchDepth[v1764]);
            const bool v1769 = (0x119799812dea11p-92 <= v1768);
            double v1771;
            if (v1769)
            {
                const double v1770 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_pitchDepth[v1764]);
                v1771 = v1770;
            }
            else
            {
                v1771 = 0x119799812dea11p-92;
            }

            const bool v1772 = (v1764 < 3);
            size_t v1774;
            if (v1772)
            {
                const size_t v1773 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                v1774 = v1773;
            }
            else
            {
                v1774 = 0;
            }

            const double v1775 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_pitchDepth[v1774]);
            const bool v1776 = (0x119799812dea11p-92 <= v1775);
            double v1781;
            if (v1776)
            {
                const bool v1777 = (v1764 < 3);
                size_t v1779;
                if (v1777)
                {
                    const size_t v1778 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                    v1779 = v1778;
                }
                else
                {
                    v1779 = 0;
                }

                const double v1780 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_pitchDepth[v1779]);
                v1781 = v1780;
            }
            else
            {
                v1781 = 0x119799812dea11p-92;
            }

            const bool v1782 = (v1771 == v1781);
            const bool v1783 = (v1782 == true);
            float v1792;
            if (v1783)
            {
                const float v1784 = static_cast<float>(v1771);
                v1792 = v1784;
            }
            else
            {
                const double v1785 = static_cast<double>(v1763);
                const double v1786 = (v1781 / v1771);
                const double v1787 = std::log(v1786);
                const double v1788 = (v1785 * v1787);
                const double v1789 = std::exp(v1788);
                const double v1790 = (v1771 * v1789);
                const float v1791 = static_cast<float>(v1790);
                v1792 = v1791;
            }

            const double v1793 = static_cast<double>(v1792);
            const double v1794 = std::log(v1793);
            const bool v1795 = (v1764 < 3);
            size_t v1797;
            if (v1795)
            {
                const size_t v1796 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                v1797 = v1796;
            }
            else
            {
                v1797 = 0;
            }

            const float v1798 = (state.m_spec.m_synthesis.m_controls.m_pitch[v1797] - state.m_spec.m_synthesis.m_controls.m_pitch[v1764]);
            const float v1799 = (v1798 * v1763);
            const float v1800 = (state.m_spec.m_synthesis.m_controls.m_pitch[v1764] + v1799);
            const double v1801 = static_cast<double>(v1800);
            const double v1802 = (v1794 * v1801);
            const double v1803 = std::exp(v1802);
            const float v1804 = static_cast<float>(v1803);
            const float v1805 = (v1765 * v1804);
            const double v1806 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_base[v1764]);
            const bool v1807 = (0x119799812dea11p-92 <= v1806);
            double v1809;
            if (v1807)
            {
                const double v1808 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_base[v1764]);
                v1809 = v1808;
            }
            else
            {
                v1809 = 0x119799812dea11p-92;
            }

            const bool v1810 = (v1764 < 3);
            size_t v1812;
            if (v1810)
            {
                const size_t v1811 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                v1812 = v1811;
            }
            else
            {
                v1812 = 0;
            }

            const double v1813 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_base[v1812]);
            const bool v1814 = (0x119799812dea11p-92 <= v1813);
            double v1819;
            if (v1814)
            {
                const bool v1815 = (v1764 < 3);
                size_t v1817;
                if (v1815)
                {
                    const size_t v1816 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                    v1817 = v1816;
                }
                else
                {
                    v1817 = 0;
                }

                const double v1818 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_base[v1817]);
                v1819 = v1818;
            }
            else
            {
                v1819 = 0x119799812dea11p-92;
            }

            const bool v1820 = (v1809 == v1819);
            const bool v1821 = (v1820 == true);
            float v1830;
            if (v1821)
            {
                const float v1822 = static_cast<float>(v1809);
                v1830 = v1822;
            }
            else
            {
                const double v1823 = static_cast<double>(v1763);
                const double v1824 = (v1819 / v1809);
                const double v1825 = std::log(v1824);
                const double v1826 = (v1823 * v1825);
                const double v1827 = std::exp(v1826);
                const double v1828 = (v1809 * v1827);
                const float v1829 = static_cast<float>(v1828);
                v1830 = v1829;
            }

            const double v1831 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_width[v1764]);
            const bool v1832 = (0x119799812dea11p-92 <= v1831);
            double v1834;
            if (v1832)
            {
                const double v1833 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_width[v1764]);
                v1834 = v1833;
            }
            else
            {
                v1834 = 0x119799812dea11p-92;
            }

            const bool v1835 = (v1764 < 3);
            size_t v1837;
            if (v1835)
            {
                const size_t v1836 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                v1837 = v1836;
            }
            else
            {
                v1837 = 0;
            }

            const double v1838 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_width[v1837]);
            const bool v1839 = (0x119799812dea11p-92 <= v1838);
            double v1844;
            if (v1839)
            {
                const bool v1840 = (v1764 < 3);
                size_t v1842;
                if (v1840)
                {
                    const size_t v1841 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                    v1842 = v1841;
                }
                else
                {
                    v1842 = 0;
                }

                const double v1843 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_width[v1842]);
                v1844 = v1843;
            }
            else
            {
                v1844 = 0x119799812dea11p-92;
            }

            const bool v1845 = (v1834 == v1844);
            const bool v1846 = (v1845 == true);
            float v1855;
            if (v1846)
            {
                const float v1847 = static_cast<float>(v1834);
                v1855 = v1847;
            }
            else
            {
                const double v1848 = static_cast<double>(v1763);
                const double v1849 = (v1844 / v1834);
                const double v1850 = std::log(v1849);
                const double v1851 = (v1848 * v1850);
                const double v1852 = std::exp(v1851);
                const double v1853 = (v1834 * v1852);
                const float v1854 = static_cast<float>(v1853);
                v1855 = v1854;
            }

            const float v1856 = (v1830 * v1855);
            const bool v1857 = (v1765 < v1830);
            float v1871;
            if (v1857)
            {
                const double v1858 = static_cast<double>(0xa00000p-20f);
                const double v1859 = std::log(v1858);
                const float v1860 = (-0xc00000p-20f);
                const float v1861 = (v1830 / v1765);
                const double v1862 = static_cast<double>(v1861);
                const double v1863 = std::log2(v1862);
                const float v1864 = static_cast<float>(v1863);
                const float v1865 = (v1860 * v1864);
                const float v1866 = (v1865 / 0xa00000p-19f);
                const double v1867 = static_cast<double>(v1866);
                const double v1868 = (v1859 * v1867);
                const double v1869 = std::exp(v1868);
                const float v1870 = static_cast<float>(v1869);
                v1871 = v1870;
            }
            else
            {
                v1871 = 1.0f;
            }

            const bool v1872 = (v1856 < v1765);
            float v1886;
            if (v1872)
            {
                const double v1873 = static_cast<double>(0xa00000p-20f);
                const double v1874 = std::log(v1873);
                const float v1875 = (-0xc00000p-20f);
                const float v1876 = (v1765 / v1856);
                const double v1877 = static_cast<double>(v1876);
                const double v1878 = std::log2(v1877);
                const float v1879 = static_cast<float>(v1878);
                const float v1880 = (v1875 * v1879);
                const float v1881 = (v1880 / 0xa00000p-19f);
                const double v1882 = static_cast<double>(v1881);
                const double v1883 = (v1874 * v1882);
                const double v1884 = std::exp(v1883);
                const float v1885 = static_cast<float>(v1884);
                v1886 = v1885;
            }
            else
            {
                v1886 = 1.0f;
            }

            const float v1887 = (v1871 * v1886);
            const double v1888 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_volume[v1764]);
            const bool v1889 = (0x119799812dea11p-92 <= v1888);
            double v1891;
            if (v1889)
            {
                const double v1890 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_volume[v1764]);
                v1891 = v1890;
            }
            else
            {
                v1891 = 0x119799812dea11p-92;
            }

            const bool v1892 = (v1764 < 3);
            size_t v1894;
            if (v1892)
            {
                const size_t v1893 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                v1894 = v1893;
            }
            else
            {
                v1894 = 0;
            }

            const double v1895 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_volume[v1894]);
            const bool v1896 = (0x119799812dea11p-92 <= v1895);
            double v1901;
            if (v1896)
            {
                const bool v1897 = (v1764 < 3);
                size_t v1899;
                if (v1897)
                {
                    const size_t v1898 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                    v1899 = v1898;
                }
                else
                {
                    v1899 = 0;
                }

                const double v1900 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_volume[v1899]);
                v1901 = v1900;
            }
            else
            {
                v1901 = 0x119799812dea11p-92;
            }

            const bool v1902 = (v1891 == v1901);
            const bool v1903 = (v1902 == true);
            float v1912;
            if (v1903)
            {
                const float v1904 = static_cast<float>(v1891);
                v1912 = v1904;
            }
            else
            {
                const double v1905 = static_cast<double>(v1763);
                const double v1906 = (v1901 / v1891);
                const double v1907 = std::log(v1906);
                const double v1908 = (v1905 * v1907);
                const double v1909 = std::exp(v1908);
                const double v1910 = (v1891 * v1909);
                const float v1911 = static_cast<float>(v1910);
                v1912 = v1911;
            }

            const float v1913 = (v1887 * v1912);
            const float v1914 = (v1766 * v1913);
            const double v1915 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_bassCutoff[v1764]);
            const bool v1916 = (0x119799812dea11p-92 <= v1915);
            double v1918;
            if (v1916)
            {
                const double v1917 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_bassCutoff[v1764]);
                v1918 = v1917;
            }
            else
            {
                v1918 = 0x119799812dea11p-92;
            }

            const bool v1919 = (v1764 < 3);
            size_t v1921;
            if (v1919)
            {
                const size_t v1920 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                v1921 = v1920;
            }
            else
            {
                v1921 = 0;
            }

            const double v1922 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_bassCutoff[v1921]);
            const bool v1923 = (0x119799812dea11p-92 <= v1922);
            double v1928;
            if (v1923)
            {
                const bool v1924 = (v1764 < 3);
                size_t v1926;
                if (v1924)
                {
                    const size_t v1925 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                    v1926 = v1925;
                }
                else
                {
                    v1926 = 0;
                }

                const double v1927 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_bassCutoff[v1926]);
                v1928 = v1927;
            }
            else
            {
                v1928 = 0x119799812dea11p-92;
            }

            const bool v1929 = (v1918 == v1928);
            const bool v1930 = (v1929 == true);
            float v1939;
            if (v1930)
            {
                const float v1931 = static_cast<float>(v1918);
                v1939 = v1931;
            }
            else
            {
                const double v1932 = static_cast<double>(v1763);
                const double v1933 = (v1928 / v1918);
                const double v1934 = std::log(v1933);
                const double v1935 = (v1932 * v1934);
                const double v1936 = std::exp(v1935);
                const double v1937 = (v1918 * v1936);
                const float v1938 = static_cast<float>(v1937);
                v1939 = v1938;
            }

            const bool v1940 = (v1765 < v1939);
            float v1949;
            if (v1940)
            {
                v1949 = 0.0f;
            }
            else
            {
                const float v1941 = (v1939 * 0x800000p-20f);
                const bool v1942 = (v1941 < v1765);
                float v1948;
                if (v1942)
                {
                    v1948 = 1.0f;
                }
                else
                {
                    const float v1943 = (v1765 / v1939);
                    const double v1944 = static_cast<double>(v1943);
                    const double v1945 = std::log2(v1944);
                    const float v1946 = static_cast<float>(v1945);
                    const float v1947 = (v1946 / 0xc00000p-22f);
                    v1948 = v1947;
                }

                v1949 = v1948;
            }

            const double v1950 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_azimuthFactor[v1764]);
            const bool v1951 = (0x119799812dea11p-92 <= v1950);
            double v1953;
            if (v1951)
            {
                const double v1952 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_azimuthFactor[v1764]);
                v1953 = v1952;
            }
            else
            {
                v1953 = 0x119799812dea11p-92;
            }

            const bool v1954 = (v1764 < 3);
            size_t v1956;
            if (v1954)
            {
                const size_t v1955 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                v1956 = v1955;
            }
            else
            {
                v1956 = 0;
            }

            const double v1957 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_azimuthFactor[v1956]);
            const bool v1958 = (0x119799812dea11p-92 <= v1957);
            double v1963;
            if (v1958)
            {
                const bool v1959 = (v1764 < 3);
                size_t v1961;
                if (v1959)
                {
                    const size_t v1960 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                    v1961 = v1960;
                }
                else
                {
                    v1961 = 0;
                }

                const double v1962 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_azimuthFactor[v1961]);
                v1963 = v1962;
            }
            else
            {
                v1963 = 0x119799812dea11p-92;
            }

            const bool v1964 = (v1953 == v1963);
            const bool v1965 = (v1964 == true);
            float v1974;
            if (v1965)
            {
                const float v1966 = static_cast<float>(v1953);
                v1974 = v1966;
            }
            else
            {
                const double v1967 = static_cast<double>(v1763);
                const double v1968 = (v1963 / v1953);
                const double v1969 = std::log(v1968);
                const double v1970 = (v1967 * v1969);
                const double v1971 = std::exp(v1970);
                const double v1972 = (v1953 * v1971);
                const float v1973 = static_cast<float>(v1972);
                v1974 = v1973;
            }

            const double v1975 = static_cast<double>(v1974);
            const double v1976 = static_cast<double>(v1765);
            const double v1977 = std::log2(v1976);
            const float v1978 = static_cast<float>(v1977);
            const float v1979 = (v1978 + 0xa00000p-20f);
            const double v1980 = static_cast<double>(v1979);
            const double v1981 = (v1975 * v1980);
            const double v1982 = (v1981 + state.m_spec.m_synthesis.m_controls.m_azimuthOffset);
            const double v1983 = std::floor(v1982);
            const double v1984 = (v1982 - v1983);
            const float v1985 = static_cast<float>(v1984);
            const bool v1986 = (v1764 < 3);
            size_t v1988;
            if (v1986)
            {
                const size_t v1987 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                v1988 = v1987;
            }
            else
            {
                v1988 = 0;
            }

            const float v1989 = (state.m_spec.m_synthesis.m_controls.m_unison[v1988] - state.m_spec.m_synthesis.m_controls.m_unison[v1764]);
            const float v1990 = (v1989 * v1763);
            const float v1991 = (state.m_spec.m_synthesis.m_controls.m_unison[v1764] + v1990);
            const float v1992 = (0x800000p-22f * v1991);
            const bool v1993 = (1.0f <= v1992);
            float v1995;
            if (v1993)
            {
                v1995 = 1.0f;
            }
            else
            {
                const float v1994 = (0x800000p-22f * v1991);
                v1995 = v1994;
            }

            const bool v1996 = (1.0f <= v1991);
            float v1997;
            if (v1996)
            {
                v1997 = 1.0f;
            }
            else
            {
                v1997 = v1991;
            }

            const float v1998 = (v1995 * 0x800000p-22f);
            const float v1999 = MultiChannelNumber<float, 1>::Splat(v1998).Exp2()[0];
            const float v2000 = (v1999 - 1.0f);
            const float v2001 = (v2000 / 0xc00000p-22f);
            const float v2002 = (v1997 * 0x800000p-22f);
            const float v2003 = MultiChannelNumber<float, 1>::Splat(v2002).Exp2()[0];
            const float v2004 = (v2003 - 1.0f);
            const float v2005 = (v2004 / 0xc00000p-22f);
            const float v2006 = (v2001 * v2001);
            const float v2007 = (1.0f + v2006);
            const float v2008 = (v2001 * v2001);
            const float v2009 = (v2007 + v2008);
            const float v2010 = (v2005 * v2005);
            const float v2011 = (v2009 + v2010);
            const float v2012 = (v2005 * v2005);
            const float v2013 = (v2011 + v2012);
            const float v2014 = std::sqrt(v2013);
            struct loop_v2015_Type
            {
            };

            [[maybe_unused]] loop_v2015_Type loop_v2015;
            for (std::size_t v2016 = 0; v2016 < 5; ++v2016)
            {
                const bool v2017 = (v2016 == 0);
                bool v2018;
                if (v2017)
                {
                    v2018 = true;
                }
                else
                {
                    v2018 = false;
                }

                const bool v2019 = (v2018 == true);
                float v2022;
                if (v2019)
                {
                    v2022 = 1.0f;
                }
                else
                {
                    const bool v2020 = (v2016 <= 2);
                    float v2021;
                    if (v2020)
                    {
                        v2021 = v2001;
                    }
                    else
                    {
                        v2021 = v2005;
                    }

                    v2022 = v2021;
                }

                const bool v2023 = (v2022 == 0.0f);
                const bool v2024 = !v2023;
                const bool v2025 = (v2024 == true);
                if (v2025)
                {
                    const bool v2026 = (v2016 == 0);
                    bool v2027;
                    if (v2026)
                    {
                        v2027 = true;
                    }
                    else
                    {
                        v2027 = false;
                    }

                    const bool v2028 = (v2027 == true);
                    float v2031;
                    if (v2028)
                    {
                        v2031 = 0.0f;
                    }
                    else
                    {
                        const bool v2029 = (v2016 <= 2);
                        float v2030;
                        if (v2029)
                        {
                            v2030 = v1995;
                        }
                        else
                        {
                            v2030 = v1997;
                        }

                        v2031 = v2030;
                    }

                    const bool v2032 = (v2016 == 1);
                    bool v2033;
                    if (v2032)
                    {
                        v2033 = true;
                    }
                    else
                    {
                        v2033 = false;
                    }

                    bool v2036;
                    if (v2033)
                    {
                        v2036 = true;
                    }
                    else
                    {
                        const bool v2034 = (v2016 == 3);
                        bool v2035;
                        if (v2034)
                        {
                            v2035 = true;
                        }
                        else
                        {
                            v2035 = false;
                        }

                        v2036 = v2035;
                    }

                    const bool v2037 = (v2036 == true);
                    float v2039;
                    if (v2037)
                    {
                        const float v2038 = (-v2031);
                        v2039 = v2038;
                    }
                    else
                    {
                        v2039 = v2031;
                    }

                    const bool v2040 = (v2016 <= 2);
                    float v2041;
                    if (v2040)
                    {
                        v2041 = 0x800000p-20f;
                    }
                    else
                    {
                        v2041 = 0x800000p-21f;
                    }

                    const float v2042 = (v2039 / v2041);
                    const double v2043 = static_cast<double>(0x87ae14p-23f);
                    const double v2044 = std::log(v2043);
                    const double v2045 = static_cast<double>(v2039);
                    const double v2046 = (v2044 * v2045);
                    const double v2047 = std::exp(v2046);
                    const float v2048 = static_cast<float>(v2047);
                    const double v2049 = static_cast<double>(v2048);
                    const double v2050 = (v1767 * v2049);
                    const double v2051 = static_cast<double>(v1804);
                    const double v2052 = (v2050 * v2051);
                    const float v2053 = static_cast<float>(v2052);
                    const float v2054 = (v1985 + v2042);
                    const float v2055 = (v1985 + v2042);
                    const float v2056 = std::floor(v2055);
                    const float v2057 = (v2054 - v2056);
                    const float v2058 = (0x800000p-22f * v1949);
                    const float v2059 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v2057))[0];
                    const float v2060 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v2057))[0];
                    const float v2061 = (v2058 * v2059);
                    const float v2062 = (v2058 * v2060);
                    const float v2063 = (v2061 * v2061);
                    const float v2064 = (v2063 + 0xd80000p-19f);
                    const float v2065 = (v2061 * v2064);
                    const float v2066 = (v2061 * 0x900000p-20f);
                    const float v2067 = std::fma(v2066, v2061, 0xd80000p-19f);
                    const float v2068 = (v2065 / v2067);
                    const float v2069 = (-1.0f);
                    const bool v2070 = (v2069 < v2068);
                    float v2072;
                    if (v2070)
                    {
                        v2072 = v2068;
                    }
                    else
                    {
                        const float v2071 = (-1.0f);
                        v2072 = v2071;
                    }

                    const bool v2073 = (v2072 < 1.0f);
                    float v2078;
                    if (v2073)
                    {
                        const float v2074 = (-1.0f);
                        const bool v2075 = (v2074 < v2068);
                        float v2077;
                        if (v2075)
                        {
                            v2077 = v2068;
                        }
                        else
                        {
                            const float v2076 = (-1.0f);
                            v2077 = v2076;
                        }

                        v2078 = v2077;
                    }
                    else
                    {
                        v2078 = 1.0f;
                    }

                    const float v2079 = (0x800000p-24f * v2078);
                    const float v2080 = (0x800000p-24f + v2079);
                    const float v2081 = (v2062 * v2062);
                    const float v2082 = (v2081 + 0xd80000p-19f);
                    const float v2083 = (v2062 * v2082);
                    const float v2084 = (v2062 * 0x900000p-20f);
                    const float v2085 = std::fma(v2084, v2062, 0xd80000p-19f);
                    const float v2086 = (v2083 / v2085);
                    const float v2087 = (-1.0f);
                    const bool v2088 = (v2087 < v2086);
                    float v2090;
                    if (v2088)
                    {
                        v2090 = v2086;
                    }
                    else
                    {
                        const float v2089 = (-1.0f);
                        v2090 = v2089;
                    }

                    const bool v2091 = (v2090 < 1.0f);
                    float v2096;
                    if (v2091)
                    {
                        const float v2092 = (-1.0f);
                        const bool v2093 = (v2092 < v2086);
                        float v2095;
                        if (v2093)
                        {
                            v2095 = v2086;
                        }
                        else
                        {
                            const float v2094 = (-1.0f);
                            v2095 = v2094;
                        }

                        v2096 = v2095;
                    }
                    else
                    {
                        v2096 = 1.0f;
                    }

                    const float v2097 = (0x800000p-24f * v2096);
                    const float v2098 = (0x800000p-24f + v2097);
                    const float v2099 = (1.0f - v2080);
                    const float v2100 = (1.0f - v2098);
                    const float v2101 = (v2099 * v2098);
                    const float v2102 = (v2101 / 0x800000p-21f);
                    const float v2103 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v2102))[0];
                    const float v2104 = (v2080 * v2098);
                    const float v2105 = (v2104 / 0x800000p-21f);
                    const float v2106 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v2105))[0];
                    const float v2107 = (v2080 * v2100);
                    const float v2108 = (v2107 / 0x800000p-21f);
                    const float v2109 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v2108))[0];
                    const float v2110 = (v2099 * v2100);
                    const float v2111 = (v2110 / 0x800000p-21f);
                    const float v2112 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v2111))[0];
                    static_assert(Size == 4);
                    Vector v2113{};
                    for (std::size_t v2114 = 0; v2114 < 4; ++v2114)
                    {
                        const bool v2115 = (v2114 == 0);
                        bool v2116;
                        if (v2115)
                        {
                            v2116 = true;
                        }
                        else
                        {
                            v2116 = false;
                        }

                        const bool v2117 = (v2116 == true);
                        float v2126;
                        if (v2117)
                        {
                            v2126 = v2103;
                        }
                        else
                        {
                            const bool v2118 = (v2114 == 1);
                            bool v2119;
                            if (v2118)
                            {
                                v2119 = true;
                            }
                            else
                            {
                                v2119 = false;
                            }

                            const bool v2120 = (v2119 == true);
                            float v2125;
                            if (v2120)
                            {
                                v2125 = v2106;
                            }
                            else
                            {
                                const bool v2121 = (v2114 == 2);
                                bool v2122;
                                if (v2121)
                                {
                                    v2122 = true;
                                }
                                else
                                {
                                    v2122 = false;
                                }

                                const bool v2123 = (v2122 == true);
                                float v2124;
                                if (v2123)
                                {
                                    v2124 = v2109;
                                }
                                else
                                {
                                    v2124 = v2112;
                                }

                                v2125 = v2124;
                            }

                            v2126 = v2125;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v2113[v2114] = v2126;
                    }

                    const float v2127 = (v1805 * v2048);
                    const float v2128 = (v2127 * 0x800000p-11f);
                    const float v2129 = std::floor(v2128);
                    const double v2130 = static_cast<double>(v2129);
                    const std::int64_t v2131 = CodegenInteger::SaturatingFromFloat(v2130);
                    const float v2132 = (v2022 / v2014);
                    const float v2133 = (v1914 * v2132);
                    const float v2134 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v2053))[0];
                    const float v2135 = (v2133 * v2134);
                    const float v2136 = (v2022 / v2014);
                    const float v2137 = (v1914 * v2136);
                    const float v2138 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v2053))[0];
                    const float v2139 = (v2137 * v2138);
                    struct loop_v2140_Type
                    {
                    };

                    [[maybe_unused]] loop_v2140_Type loop_v2140;
                    for (std::size_t v2141 = 0; v2141 < 17; ++v2141)
                    {
                        const bool v2142 = (static_cast<std::int64_t>(-8LL) <= v2131);
                        bool v2143;
                        if (v2142)
                        {
                            v2143 = true;
                        }
                        else
                        {
                            v2143 = false;
                        }

                        bool v2158;
                        size_t v2159;
                        if (v2143)
                        {
                            const bool v2144 = (v2131 <= static_cast<std::int64_t>(2055LL));
                            bool v2145;
                            if (v2144)
                            {
                                v2145 = true;
                            }
                            else
                            {
                                v2145 = false;
                            }

                            bool v2156;
                            size_t v2157;
                            if (v2145)
                            {
                                const std::int64_t v2146 = static_cast<std::int64_t>(v2141);
                                const std::int64_t v2147 = (static_cast<std::int64_t>(v2131) + static_cast<std::int64_t>(v2146));
                                const std::int64_t v2148 = (static_cast<std::int64_t>(v2147) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v2149 = (static_cast<std::int64_t>(0LL) < v2148);
                                bool v2154;
                                size_t v2155;
                                if (v2149)
                                {
                                    const bool v2150 = (v2148 < static_cast<std::int64_t>(2048LL));
                                    bool v2152;
                                    size_t v2153;
                                    if (v2150)
                                    {
                                        const size_t v2151 = static_cast<size_t>(v2148);
                                        v2152 = true;
                                        v2153 = v2151;
                                    }
                                    else
                                    {
                                        v2152 = false;
                                        v2153 = size_t{};
                                    }

                                    v2154 = v2152;
                                    v2155 = v2153;
                                }
                                else
                                {
                                    v2154 = false;
                                    v2155 = size_t{};
                                }

                                v2156 = v2154;
                                v2157 = v2155;
                            }
                            else
                            {
                                v2156 = false;
                                v2157 = size_t{};
                            }

                            v2158 = v2156;
                            v2159 = v2157;
                        }
                        else
                        {
                            v2158 = false;
                            v2159 = size_t{};
                        }

                        if (v2158)
                        {
                            const float v2160 = static_cast<float>(v2159);
                            const float v2161 = (v2128 - v2160);
                            const float v2162 = (v2161 + 0x800000p-20f);
                            const float v2163 = (v2162 * 0x800000p-11f);
                            const float v2164 = (v2163 / 0x880000p-19f);
                            const double v2165 = static_cast<double>(v2164);
                            const std::int64_t v2166 = CodegenInteger::SaturatingFromFloat(v2165);
                            const bool v2167 = (v2164 <= 0.0f);
                            float v2186;
                            float v2187;
                            if (v2167)
                            {
                                v2186 = input.m_kernel.m_value.m_real[0];
                                v2187 = input.m_kernel.m_value.m_imag[0];
                            }
                            else
                            {
                                const bool v2168 = (static_cast<std::int64_t>(0LL) <= v2166);
                                float v2184;
                                float v2185;
                                if (v2168)
                                {
                                    const size_t v2169 = static_cast<size_t>(v2166);
                                    const bool v2170 = (v2169 < 4096);
                                    float v2182;
                                    float v2183;
                                    if (v2170)
                                    {
                                        const size_t v2171 = (static_cast<size_t>(v2169) + static_cast<size_t>(1));
                                        const float v2172 = static_cast<float>(v2169);
                                        const float v2173 = (v2164 - v2172);
                                        const float v2174 = (1.0f - v2173);
                                        const float v2175 = (input.m_kernel.m_value.m_real[v2169] * v2174);
                                        const float v2176 = (input.m_kernel.m_value.m_real[v2171] * v2173);
                                        const float v2177 = (v2175 + v2176);
                                        const float v2178 = (1.0f - v2173);
                                        const float v2179 = (input.m_kernel.m_value.m_imag[v2169] * v2178);
                                        const float v2180 = (input.m_kernel.m_value.m_imag[v2171] * v2173);
                                        const float v2181 = (v2179 + v2180);
                                        v2182 = v2177;
                                        v2183 = v2181;
                                    }
                                    else
                                    {
                                        v2182 = input.m_kernel.m_value.m_real[4096];
                                        v2183 = input.m_kernel.m_value.m_imag[4096];
                                    }

                                    v2184 = v2182;
                                    v2185 = v2183;
                                }
                                else
                                {
                                    v2184 = input.m_kernel.m_value.m_real[0];
                                    v2185 = input.m_kernel.m_value.m_imag[0];
                                }

                                v2186 = v2184;
                                v2187 = v2185;
                            }

                            static_assert(Size == 4);
                            Vector v2188{};
                            for (std::size_t v2189 = 0; v2189 < 4; ++v2189)
                            {
                                const float v2190 = (v2135 * v2186);
                                const float v2191 = (v2139 * v2187);
                                const float v2192 = (v2190 - v2191);
                                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                                v2188[v2189] = v2192;
                            }

                            static_assert(Size == 4);
                            Vector v2193{};
                            for (std::size_t v2194 = 0; v2194 < 4; ++v2194)
                            {
                                const float v2195 = (v2135 * v2187);
                                const float v2196 = (v2139 * v2186);
                                const float v2197 = (v2195 + v2196);
                                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                                v2193[v2194] = v2197;
                            }

                            const Vector v2198 = (v2188 * v2113);
                            const Vector v2199 = (v2193 * v2113);
                            const Vector v2200 = state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2159].m_real;
                            const Vector v2201 = (v2200 + v2198);
                            state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2159].m_real = v2201;
                            const Vector v2202 = state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2159].m_imag;
                            const Vector v2203 = (v2202 + v2199);
                            state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2159].m_imag = v2203;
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

            const bool v2204 = (v1764 < 3);
            size_t v2206;
            if (v2204)
            {
                const size_t v2205 = (static_cast<size_t>(v1764) + static_cast<size_t>(1));
                v2206 = v2205;
            }
            else
            {
                v2206 = 0;
            }

            const float v2207 = (state.m_spec.m_synthesis.m_controls.m_feedback[v2206] - state.m_spec.m_synthesis.m_controls.m_feedback[v1764]);
            const float v2208 = (v2207 * v1763);
            const float v2209 = (state.m_spec.m_synthesis.m_controls.m_feedback[v1764] + v2208);
            const bool v2210 = (0xa7c5acp-40f <= v1914);
            float v2211;
            if (v2210)
            {
                v2211 = v1914;
            }
            else
            {
                v2211 = 0xa7c5acp-40f;
            }

            const float v2212 = (v2211 / v1766);
            const double v2213 = static_cast<double>(v2212);
            const double v2214 = std::log2(v2213);
            const float v2215 = static_cast<float>(v2214);
            const float v2216 = (v2209 * v2215);
            const float v2217 = MultiChannelNumber<float, 1>::Splat(v2216).Exp2()[0];
            const float v2218 = (v1766 * v2217);
            const float v2219 = (0x800000p-13f * v1765);
            const double v2220 = static_cast<double>(v2219);
            const double v2221 = (v1767 + v2220);
            std::get<0>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]) = v1759;
            std::get<1>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]) = v1760;
            std::get<2>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]) = v1761;
            std::get<3>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]) = v1762;
            std::get<0>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758])) = v1763;
            std::get<1>(std::get<4>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758])) = v1764;
            std::get<5>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]) = v1765;
            std::get<6>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]) = v2218;
            std::get<7>(state.m_core.m_stream.m_machine.m_model.m_atoms.m_entries[v1758]) = v2221;
        }

        struct loop_v2222_Type
        {
        };

        [[maybe_unused]] loop_v2222_Type loop_v2222;
        for (std::size_t v2223 = 0; v2223 < 2047; ++v2223)
        {
            const size_t v2224 = (static_cast<size_t>(v2223) + static_cast<size_t>(1));
            const float v2225 = state.m_core.m_stream.m_machine.m_model.m_residual[v2224];
            const bool v2226 = (0.0f < v2225);
            if (v2226)
            {
                const float v2227 = static_cast<float>(v2224);
                const float v2228 = (v2227 / 0x800000p-11f);
                const bool v2229 = (input.m_binLogs.m_value.m_values[v2224] <= 0.0f);
                float v2278;
                if (v2229)
                {
                    const double v2230 = static_cast<double>(state.m_spec.m_synthesis.m_linearFrequency[0]);
                    const bool v2231 = (0x119799812dea11p-92 <= v2230);
                    double v2233;
                    if (v2231)
                    {
                        const double v2232 = static_cast<double>(state.m_spec.m_synthesis.m_linearFrequency[0]);
                        v2233 = v2232;
                    }
                    else
                    {
                        v2233 = 0x119799812dea11p-92;
                    }

                    const float v2234 = static_cast<float>(v2233);
                    v2278 = v2234;
                }
                else
                {
                    const bool v2235 = (0xc00000p-21f < input.m_binLogs.m_value.m_values[v2224]);
                    float v2277;
                    if (v2235)
                    {
                        const double v2236 = static_cast<double>(state.m_spec.m_synthesis.m_linearFrequency[3]);
                        const bool v2237 = (0x119799812dea11p-92 <= v2236);
                        double v2239;
                        if (v2237)
                        {
                            const double v2238 = static_cast<double>(state.m_spec.m_synthesis.m_linearFrequency[3]);
                            v2239 = v2238;
                        }
                        else
                        {
                            v2239 = 0x119799812dea11p-92;
                        }

                        const float v2240 = static_cast<float>(v2239);
                        v2277 = v2240;
                    }
                    else
                    {
                        const bool v2241 = (input.m_binLogs.m_value.m_values[v2224] <= 0x800000p-22f);
                        float v2250;
                        size_t v2251;
                        if (v2241)
                        {
                            const float v2242 = (input.m_binLogs.m_value.m_values[v2224] / 0x800000p-22f);
                            v2250 = v2242;
                            v2251 = 0;
                        }
                        else
                        {
                            const bool v2243 = (input.m_binLogs.m_value.m_values[v2224] <= 0x800000p-21f);
                            float v2248;
                            size_t v2249;
                            if (v2243)
                            {
                                const float v2244 = (input.m_binLogs.m_value.m_values[v2224] - 0x800000p-22f);
                                const float v2245 = (v2244 / 0x800000p-22f);
                                v2248 = v2245;
                                v2249 = 1;
                            }
                            else
                            {
                                const float v2246 = (input.m_binLogs.m_value.m_values[v2224] - 0x800000p-21f);
                                const float v2247 = (v2246 / 0x800000p-22f);
                                v2248 = v2247;
                                v2249 = 2;
                            }

                            v2250 = v2248;
                            v2251 = v2249;
                        }

                        const double v2252 = static_cast<double>(state.m_spec.m_synthesis.m_linearFrequency[v2251]);
                        const bool v2253 = (0x119799812dea11p-92 <= v2252);
                        double v2255;
                        if (v2253)
                        {
                            const double v2254 = static_cast<double>(state.m_spec.m_synthesis.m_linearFrequency[v2251]);
                            v2255 = v2254;
                        }
                        else
                        {
                            v2255 = 0x119799812dea11p-92;
                        }

                        const bool v2256 = (v2251 < 3);
                        size_t v2258;
                        if (v2256)
                        {
                            const size_t v2257 = (static_cast<size_t>(v2251) + static_cast<size_t>(1));
                            v2258 = v2257;
                        }
                        else
                        {
                            v2258 = 0;
                        }

                        const double v2259 = static_cast<double>(state.m_spec.m_synthesis.m_linearFrequency[v2258]);
                        const bool v2260 = (0x119799812dea11p-92 <= v2259);
                        double v2265;
                        if (v2260)
                        {
                            const bool v2261 = (v2251 < 3);
                            size_t v2263;
                            if (v2261)
                            {
                                const size_t v2262 = (static_cast<size_t>(v2251) + static_cast<size_t>(1));
                                v2263 = v2262;
                            }
                            else
                            {
                                v2263 = 0;
                            }

                            const double v2264 = static_cast<double>(state.m_spec.m_synthesis.m_linearFrequency[v2263]);
                            v2265 = v2264;
                        }
                        else
                        {
                            v2265 = 0x119799812dea11p-92;
                        }

                        const bool v2266 = (v2255 == v2265);
                        const bool v2267 = (v2266 == true);
                        float v2276;
                        if (v2267)
                        {
                            const float v2268 = static_cast<float>(v2255);
                            v2276 = v2268;
                        }
                        else
                        {
                            const double v2269 = static_cast<double>(v2250);
                            const double v2270 = (v2265 / v2255);
                            const double v2271 = std::log(v2270);
                            const double v2272 = (v2269 * v2271);
                            const double v2273 = std::exp(v2272);
                            const double v2274 = (v2255 * v2273);
                            const float v2275 = static_cast<float>(v2274);
                            v2276 = v2275;
                        }

                        v2277 = v2276;
                    }

                    v2278 = v2277;
                }

                const float v2279 = (input.m_binLogs.m_value.m_values[v2224] * v2278);
                const float v2280 = (v2279 * 0x800000p-21f);
                const float v2281 = std::floor(v2280);
                const double v2282 = static_cast<double>(v2281);
                const std::int64_t v2283 = CodegenInteger::SaturatingFromFloat(v2282);
                const std::int64_t v2284 = CodegenInteger::FloorMod(v2283, static_cast<std::int64_t>(4LL));
                const float v2285 = (v2280 - v2281);
                const size_t v2286 = static_cast<size_t>(v2284);
                const double v2287 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_base[v2286]);
                const bool v2288 = (0x119799812dea11p-92 <= v2287);
                double v2290;
                if (v2288)
                {
                    const double v2289 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_base[v2286]);
                    v2290 = v2289;
                }
                else
                {
                    v2290 = 0x119799812dea11p-92;
                }

                const bool v2291 = (v2286 < 3);
                size_t v2293;
                if (v2291)
                {
                    const size_t v2292 = (static_cast<size_t>(v2286) + static_cast<size_t>(1));
                    v2293 = v2292;
                }
                else
                {
                    v2293 = 0;
                }

                const double v2294 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_base[v2293]);
                const bool v2295 = (0x119799812dea11p-92 <= v2294);
                double v2300;
                if (v2295)
                {
                    const bool v2296 = (v2286 < 3);
                    size_t v2298;
                    if (v2296)
                    {
                        const size_t v2297 = (static_cast<size_t>(v2286) + static_cast<size_t>(1));
                        v2298 = v2297;
                    }
                    else
                    {
                        v2298 = 0;
                    }

                    const double v2299 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_base[v2298]);
                    v2300 = v2299;
                }
                else
                {
                    v2300 = 0x119799812dea11p-92;
                }

                const bool v2301 = (v2290 == v2300);
                const bool v2302 = (v2301 == true);
                float v2311;
                if (v2302)
                {
                    const float v2303 = static_cast<float>(v2290);
                    v2311 = v2303;
                }
                else
                {
                    const double v2304 = static_cast<double>(v2285);
                    const double v2305 = (v2300 / v2290);
                    const double v2306 = std::log(v2305);
                    const double v2307 = (v2304 * v2306);
                    const double v2308 = std::exp(v2307);
                    const double v2309 = (v2290 * v2308);
                    const float v2310 = static_cast<float>(v2309);
                    v2311 = v2310;
                }

                const double v2312 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_width[v2286]);
                const bool v2313 = (0x119799812dea11p-92 <= v2312);
                double v2315;
                if (v2313)
                {
                    const double v2314 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_width[v2286]);
                    v2315 = v2314;
                }
                else
                {
                    v2315 = 0x119799812dea11p-92;
                }

                const bool v2316 = (v2286 < 3);
                size_t v2318;
                if (v2316)
                {
                    const size_t v2317 = (static_cast<size_t>(v2286) + static_cast<size_t>(1));
                    v2318 = v2317;
                }
                else
                {
                    v2318 = 0;
                }

                const double v2319 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_width[v2318]);
                const bool v2320 = (0x119799812dea11p-92 <= v2319);
                double v2325;
                if (v2320)
                {
                    const bool v2321 = (v2286 < 3);
                    size_t v2323;
                    if (v2321)
                    {
                        const size_t v2322 = (static_cast<size_t>(v2286) + static_cast<size_t>(1));
                        v2323 = v2322;
                    }
                    else
                    {
                        v2323 = 0;
                    }

                    const double v2324 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_width[v2323]);
                    v2325 = v2324;
                }
                else
                {
                    v2325 = 0x119799812dea11p-92;
                }

                const bool v2326 = (v2315 == v2325);
                const bool v2327 = (v2326 == true);
                float v2336;
                if (v2327)
                {
                    const float v2328 = static_cast<float>(v2315);
                    v2336 = v2328;
                }
                else
                {
                    const double v2329 = static_cast<double>(v2285);
                    const double v2330 = (v2325 / v2315);
                    const double v2331 = std::log(v2330);
                    const double v2332 = (v2329 * v2331);
                    const double v2333 = std::exp(v2332);
                    const double v2334 = (v2315 * v2333);
                    const float v2335 = static_cast<float>(v2334);
                    v2336 = v2335;
                }

                const float v2337 = (v2311 * v2336);
                const bool v2338 = (v2228 < v2311);
                float v2352;
                if (v2338)
                {
                    const double v2339 = static_cast<double>(0xa00000p-20f);
                    const double v2340 = std::log(v2339);
                    const float v2341 = (-0xc00000p-20f);
                    const float v2342 = (v2311 / v2228);
                    const double v2343 = static_cast<double>(v2342);
                    const double v2344 = std::log2(v2343);
                    const float v2345 = static_cast<float>(v2344);
                    const float v2346 = (v2341 * v2345);
                    const float v2347 = (v2346 / 0xa00000p-19f);
                    const double v2348 = static_cast<double>(v2347);
                    const double v2349 = (v2340 * v2348);
                    const double v2350 = std::exp(v2349);
                    const float v2351 = static_cast<float>(v2350);
                    v2352 = v2351;
                }
                else
                {
                    v2352 = 1.0f;
                }

                const bool v2353 = (v2337 < v2228);
                float v2367;
                if (v2353)
                {
                    const double v2354 = static_cast<double>(0xa00000p-20f);
                    const double v2355 = std::log(v2354);
                    const float v2356 = (-0xc00000p-20f);
                    const float v2357 = (v2228 / v2337);
                    const double v2358 = static_cast<double>(v2357);
                    const double v2359 = std::log2(v2358);
                    const float v2360 = static_cast<float>(v2359);
                    const float v2361 = (v2356 * v2360);
                    const float v2362 = (v2361 / 0xa00000p-19f);
                    const double v2363 = static_cast<double>(v2362);
                    const double v2364 = (v2355 * v2363);
                    const double v2365 = std::exp(v2364);
                    const float v2366 = static_cast<float>(v2365);
                    v2367 = v2366;
                }
                else
                {
                    v2367 = 1.0f;
                }

                const float v2368 = (v2352 * v2367);
                const double v2369 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_volume[v2286]);
                const bool v2370 = (0x119799812dea11p-92 <= v2369);
                double v2372;
                if (v2370)
                {
                    const double v2371 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_volume[v2286]);
                    v2372 = v2371;
                }
                else
                {
                    v2372 = 0x119799812dea11p-92;
                }

                const bool v2373 = (v2286 < 3);
                size_t v2375;
                if (v2373)
                {
                    const size_t v2374 = (static_cast<size_t>(v2286) + static_cast<size_t>(1));
                    v2375 = v2374;
                }
                else
                {
                    v2375 = 0;
                }

                const double v2376 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_volume[v2375]);
                const bool v2377 = (0x119799812dea11p-92 <= v2376);
                double v2382;
                if (v2377)
                {
                    const bool v2378 = (v2286 < 3);
                    size_t v2380;
                    if (v2378)
                    {
                        const size_t v2379 = (static_cast<size_t>(v2286) + static_cast<size_t>(1));
                        v2380 = v2379;
                    }
                    else
                    {
                        v2380 = 0;
                    }

                    const double v2381 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_volume[v2380]);
                    v2382 = v2381;
                }
                else
                {
                    v2382 = 0x119799812dea11p-92;
                }

                const bool v2383 = (v2372 == v2382);
                const bool v2384 = (v2383 == true);
                float v2393;
                if (v2384)
                {
                    const float v2385 = static_cast<float>(v2372);
                    v2393 = v2385;
                }
                else
                {
                    const double v2386 = static_cast<double>(v2285);
                    const double v2387 = (v2382 / v2372);
                    const double v2388 = std::log(v2387);
                    const double v2389 = (v2386 * v2388);
                    const double v2390 = std::exp(v2389);
                    const double v2391 = (v2372 * v2390);
                    const float v2392 = static_cast<float>(v2391);
                    v2393 = v2392;
                }

                const float v2394 = (v2368 * v2393);
                const float v2395 = (v2225 * v2394);
                const double v2396 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_azimuthFactor[v2286]);
                const bool v2397 = (0x119799812dea11p-92 <= v2396);
                double v2399;
                if (v2397)
                {
                    const double v2398 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_azimuthFactor[v2286]);
                    v2399 = v2398;
                }
                else
                {
                    v2399 = 0x119799812dea11p-92;
                }

                const bool v2400 = (v2286 < 3);
                size_t v2402;
                if (v2400)
                {
                    const size_t v2401 = (static_cast<size_t>(v2286) + static_cast<size_t>(1));
                    v2402 = v2401;
                }
                else
                {
                    v2402 = 0;
                }

                const double v2403 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_azimuthFactor[v2402]);
                const bool v2404 = (0x119799812dea11p-92 <= v2403);
                double v2409;
                if (v2404)
                {
                    const bool v2405 = (v2286 < 3);
                    size_t v2407;
                    if (v2405)
                    {
                        const size_t v2406 = (static_cast<size_t>(v2286) + static_cast<size_t>(1));
                        v2407 = v2406;
                    }
                    else
                    {
                        v2407 = 0;
                    }

                    const double v2408 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_azimuthFactor[v2407]);
                    v2409 = v2408;
                }
                else
                {
                    v2409 = 0x119799812dea11p-92;
                }

                const bool v2410 = (v2399 == v2409);
                const bool v2411 = (v2410 == true);
                float v2420;
                if (v2411)
                {
                    const float v2412 = static_cast<float>(v2399);
                    v2420 = v2412;
                }
                else
                {
                    const double v2413 = static_cast<double>(v2285);
                    const double v2414 = (v2409 / v2399);
                    const double v2415 = std::log(v2414);
                    const double v2416 = (v2413 * v2415);
                    const double v2417 = std::exp(v2416);
                    const double v2418 = (v2399 * v2417);
                    const float v2419 = static_cast<float>(v2418);
                    v2420 = v2419;
                }

                const double v2421 = static_cast<double>(v2420);
                const double v2422 = static_cast<double>(input.m_binLogs.m_value.m_values[v2224]);
                const double v2423 = (v2421 * v2422);
                const double v2424 = (v2423 + state.m_spec.m_synthesis.m_controls.m_azimuthOffset);
                const double v2425 = std::floor(v2424);
                const double v2426 = (v2424 - v2425);
                const float v2427 = static_cast<float>(v2426);
                const double v2428 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_bassCutoff[v2286]);
                const bool v2429 = (0x119799812dea11p-92 <= v2428);
                double v2431;
                if (v2429)
                {
                    const double v2430 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_bassCutoff[v2286]);
                    v2431 = v2430;
                }
                else
                {
                    v2431 = 0x119799812dea11p-92;
                }

                const bool v2432 = (v2286 < 3);
                size_t v2434;
                if (v2432)
                {
                    const size_t v2433 = (static_cast<size_t>(v2286) + static_cast<size_t>(1));
                    v2434 = v2433;
                }
                else
                {
                    v2434 = 0;
                }

                const double v2435 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_bassCutoff[v2434]);
                const bool v2436 = (0x119799812dea11p-92 <= v2435);
                double v2441;
                if (v2436)
                {
                    const bool v2437 = (v2286 < 3);
                    size_t v2439;
                    if (v2437)
                    {
                        const size_t v2438 = (static_cast<size_t>(v2286) + static_cast<size_t>(1));
                        v2439 = v2438;
                    }
                    else
                    {
                        v2439 = 0;
                    }

                    const double v2440 = static_cast<double>(state.m_spec.m_synthesis.m_controls.m_bassCutoff[v2439]);
                    v2441 = v2440;
                }
                else
                {
                    v2441 = 0x119799812dea11p-92;
                }

                const bool v2442 = (v2431 == v2441);
                const bool v2443 = (v2442 == true);
                float v2452;
                if (v2443)
                {
                    const float v2444 = static_cast<float>(v2431);
                    v2452 = v2444;
                }
                else
                {
                    const double v2445 = static_cast<double>(v2285);
                    const double v2446 = (v2441 / v2431);
                    const double v2447 = std::log(v2446);
                    const double v2448 = (v2445 * v2447);
                    const double v2449 = std::exp(v2448);
                    const double v2450 = (v2431 * v2449);
                    const float v2451 = static_cast<float>(v2450);
                    v2452 = v2451;
                }

                const bool v2453 = (v2228 < v2452);
                float v2462;
                if (v2453)
                {
                    v2462 = 0.0f;
                }
                else
                {
                    const float v2454 = (v2452 * 0x800000p-20f);
                    const bool v2455 = (v2454 < v2228);
                    float v2461;
                    if (v2455)
                    {
                        v2461 = 1.0f;
                    }
                    else
                    {
                        const float v2456 = (v2228 / v2452);
                        const double v2457 = static_cast<double>(v2456);
                        const double v2458 = std::log2(v2457);
                        const float v2459 = static_cast<float>(v2458);
                        const float v2460 = (v2459 / 0xc00000p-22f);
                        v2461 = v2460;
                    }

                    v2462 = v2461;
                }

                const float v2463 = (0x800000p-22f * v2462);
                const float v2464 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v2427))[0];
                const float v2465 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v2427))[0];
                const float v2466 = (v2463 * v2464);
                const float v2467 = (v2463 * v2465);
                const float v2468 = (v2466 * v2466);
                const float v2469 = (v2468 + 0xd80000p-19f);
                const float v2470 = (v2466 * v2469);
                const float v2471 = (v2466 * 0x900000p-20f);
                const float v2472 = std::fma(v2471, v2466, 0xd80000p-19f);
                const float v2473 = (v2470 / v2472);
                const float v2474 = (-1.0f);
                const bool v2475 = (v2474 < v2473);
                float v2477;
                if (v2475)
                {
                    v2477 = v2473;
                }
                else
                {
                    const float v2476 = (-1.0f);
                    v2477 = v2476;
                }

                const bool v2478 = (v2477 < 1.0f);
                float v2483;
                if (v2478)
                {
                    const float v2479 = (-1.0f);
                    const bool v2480 = (v2479 < v2473);
                    float v2482;
                    if (v2480)
                    {
                        v2482 = v2473;
                    }
                    else
                    {
                        const float v2481 = (-1.0f);
                        v2482 = v2481;
                    }

                    v2483 = v2482;
                }
                else
                {
                    v2483 = 1.0f;
                }

                const float v2484 = (0x800000p-24f * v2483);
                const float v2485 = (0x800000p-24f + v2484);
                const float v2486 = (v2467 * v2467);
                const float v2487 = (v2486 + 0xd80000p-19f);
                const float v2488 = (v2467 * v2487);
                const float v2489 = (v2467 * 0x900000p-20f);
                const float v2490 = std::fma(v2489, v2467, 0xd80000p-19f);
                const float v2491 = (v2488 / v2490);
                const float v2492 = (-1.0f);
                const bool v2493 = (v2492 < v2491);
                float v2495;
                if (v2493)
                {
                    v2495 = v2491;
                }
                else
                {
                    const float v2494 = (-1.0f);
                    v2495 = v2494;
                }

                const bool v2496 = (v2495 < 1.0f);
                float v2501;
                if (v2496)
                {
                    const float v2497 = (-1.0f);
                    const bool v2498 = (v2497 < v2491);
                    float v2500;
                    if (v2498)
                    {
                        v2500 = v2491;
                    }
                    else
                    {
                        const float v2499 = (-1.0f);
                        v2500 = v2499;
                    }

                    v2501 = v2500;
                }
                else
                {
                    v2501 = 1.0f;
                }

                const float v2502 = (0x800000p-24f * v2501);
                const float v2503 = (0x800000p-24f + v2502);
                const float v2504 = (1.0f - v2485);
                const float v2505 = (1.0f - v2503);
                const float v2506 = (v2504 * v2503);
                const float v2507 = (v2506 / 0x800000p-21f);
                const float v2508 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v2507))[0];
                const float v2509 = (v2485 * v2503);
                const float v2510 = (v2509 / 0x800000p-21f);
                const float v2511 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v2510))[0];
                const float v2512 = (v2485 * v2505);
                const float v2513 = (v2512 / 0x800000p-21f);
                const float v2514 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v2513))[0];
                const float v2515 = (v2504 * v2505);
                const float v2516 = (v2515 / 0x800000p-21f);
                const float v2517 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v2516))[0];
                static_assert(Size == 4);
                Vector v2518{};
                for (std::size_t v2519 = 0; v2519 < 4; ++v2519)
                {
                    const bool v2520 = (v2519 == 0);
                    bool v2521;
                    if (v2520)
                    {
                        v2521 = true;
                    }
                    else
                    {
                        v2521 = false;
                    }

                    const bool v2522 = (v2521 == true);
                    float v2531;
                    if (v2522)
                    {
                        v2531 = v2508;
                    }
                    else
                    {
                        const bool v2523 = (v2519 == 1);
                        bool v2524;
                        if (v2523)
                        {
                            v2524 = true;
                        }
                        else
                        {
                            v2524 = false;
                        }

                        const bool v2525 = (v2524 == true);
                        float v2530;
                        if (v2525)
                        {
                            v2530 = v2511;
                        }
                        else
                        {
                            const bool v2526 = (v2519 == 2);
                            bool v2527;
                            if (v2526)
                            {
                                v2527 = true;
                            }
                            else
                            {
                                v2527 = false;
                            }

                            const bool v2528 = (v2527 == true);
                            float v2529;
                            if (v2528)
                            {
                                v2529 = v2514;
                            }
                            else
                            {
                                v2529 = v2517;
                            }

                            v2530 = v2529;
                        }

                        v2531 = v2530;
                    }

                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v2518[v2519] = v2531;
                }

                const std::uint64_t v2532 = (state.m_core.m_stream.m_machine.m_residualSeed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v2533 = (v2532 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v2534 = (v2532 ^ v2533);
                const std::uint64_t v2535 = (v2534 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v2536 = (v2535 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v2537 = (v2535 ^ v2536);
                const std::uint64_t v2538 = (v2537 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v2539 = (v2538 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v2540 = (v2538 ^ v2539);
                const std::uint64_t v2541 = (v2540 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
                const double v2542 = static_cast<double>(v2541);
                const float v2543 = static_cast<float>(v2542);
                const float v2544 = (1.0f / 0x800000p1f);
                const float v2545 = (v2543 * v2544);
                state.m_core.m_stream.m_machine.m_residualSeed = v2532;
                const float v2546 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v2545))[0];
                const float v2547 = (v2395 * v2546);
                const float v2548 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v2545))[0];
                const float v2549 = (v2395 * v2548);
                static_assert(Size == 4);
                Vector v2550{};
                for (std::size_t v2551 = 0; v2551 < 4; ++v2551)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v2550[v2551] = v2547;
                }

                static_assert(Size == 4);
                Vector v2552{};
                for (std::size_t v2553 = 0; v2553 < 4; ++v2553)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v2552[v2553] = v2549;
                }

                const Vector v2554 = (v2550 * v2518);
                const Vector v2555 = (v2552 * v2518);
                const Vector v2556 = state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2224].m_real;
                const Vector v2557 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * v2554);
                const Vector v2558 = (v2556 + v2557);
                state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2224].m_real = v2558;
                const Vector v2559 = state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2224].m_imag;
                const Vector v2560 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * v2555);
                const Vector v2561 = (v2559 + v2560);
                state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2224].m_imag = v2561;
                const Vector v2563 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-25f : -0x10000000000000p-54)) * v2554);
                const Vector v2565 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-25f : -0x10000000000000p-54)) * v2555);
                const bool v2566 = (1 < v2224);
                if (v2566)
                {
                    const size_t v2567 = (static_cast<size_t>(v2224) - static_cast<size_t>(1));
                    const Vector v2568 = state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2567].m_real;
                    const Vector v2569 = (v2568 + v2563);
                    const size_t v2570 = (static_cast<size_t>(v2224) - static_cast<size_t>(1));
                    state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2570].m_real = v2569;
                    const size_t v2571 = (static_cast<size_t>(v2224) - static_cast<size_t>(1));
                    const Vector v2572 = state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2571].m_imag;
                    const Vector v2573 = (v2572 + v2565);
                    const size_t v2574 = (static_cast<size_t>(v2224) - static_cast<size_t>(1));
                    state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2574].m_imag = v2573;
                    const bool v2575 = (v2224 < 2047);
                    if (v2575)
                    {
                        const size_t v2576 = (static_cast<size_t>(v2224) + static_cast<size_t>(1));
                        const Vector v2577 = state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2576].m_real;
                        const Vector v2578 = (v2577 + v2563);
                        const size_t v2579 = (static_cast<size_t>(v2224) + static_cast<size_t>(1));
                        state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2579].m_real = v2578;
                        const size_t v2580 = (static_cast<size_t>(v2224) + static_cast<size_t>(1));
                        const Vector v2581 = state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2580].m_imag;
                        const Vector v2582 = (v2581 + v2565);
                        const size_t v2583 = (static_cast<size_t>(v2224) + static_cast<size_t>(1));
                        state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2583].m_imag = v2582;
                    }
                    else
                    {
                    }

                }
                else
                {
                    const bool v2584 = (v2224 < 2047);
                    if (v2584)
                    {
                        const size_t v2585 = (static_cast<size_t>(v2224) + static_cast<size_t>(1));
                        const Vector v2586 = state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2585].m_real;
                        const Vector v2587 = (v2586 + v2563);
                        const size_t v2588 = (static_cast<size_t>(v2224) + static_cast<size_t>(1));
                        state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2588].m_real = v2587;
                        const size_t v2589 = (static_cast<size_t>(v2224) + static_cast<size_t>(1));
                        const Vector v2590 = state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2589].m_imag;
                        const Vector v2591 = (v2590 + v2565);
                        const size_t v2592 = (static_cast<size_t>(v2224) + static_cast<size_t>(1));
                        state.m_core.m_stream.m_machine.m_transform.m_synthesis.m_components[v2592].m_imag = v2591;
                    }
                    else
                    {
                    }

                }

                const bool v2593 = (0xa7c5acp-40f <= v2225);
                float v2594;
                if (v2593)
                {
                    v2594 = 0xa7c5acp-40f;
                }
                else
                {
                    v2594 = v2225;
                }

                const bool v2595 = (v2286 < 3);
                size_t v2597;
                if (v2595)
                {
                    const size_t v2596 = (static_cast<size_t>(v2286) + static_cast<size_t>(1));
                    v2597 = v2596;
                }
                else
                {
                    v2597 = 0;
                }

                const float v2598 = (state.m_spec.m_synthesis.m_controls.m_feedback[v2597] - state.m_spec.m_synthesis.m_controls.m_feedback[v2286]);
                const float v2599 = (v2598 * v2285);
                const float v2600 = (state.m_spec.m_synthesis.m_controls.m_feedback[v2286] + v2599);
                const bool v2601 = (v2594 <= v2395);
                float v2602;
                if (v2601)
                {
                    v2602 = v2395;
                }
                else
                {
                    v2602 = v2594;
                }

                const float v2603 = (v2602 / v2225);
                const double v2604 = static_cast<double>(v2603);
                const double v2605 = std::log2(v2604);
                const float v2606 = static_cast<float>(v2605);
                const float v2607 = (v2600 * v2606);
                const float v2608 = MultiChannelNumber<float, 1>::Splat(v2607).Exp2()[0];
                const float v2609 = (v2225 * v2608);
                state.m_core.m_stream.m_machine.m_model.m_residual[v2224] = v2609;
            }
            else
            {
            }

        }

        state.m_core.m_stream.m_machine.m_transform.m_synthesis.InverseTransform(state.m_core.m_stream.m_machine.m_transform.m_output, decltype(state.m_core.m_stream.m_machine.m_transform.m_synthesis)::x_maxComponents - 1, state.m_core.m_stream.m_machine.m_transform.m_workspace);
        const size_t v2610 = state.m_core.m_stream.m_ola.m_index;
        const size_t v2611 = (static_cast<size_t>(16384) - static_cast<size_t>(v2610));
        const bool v2612 = (v2611 < 16384);
        size_t v2613;
        if (v2612)
        {
            v2613 = v2611;
        }
        else
        {
            v2613 = 16384;
        }

        struct loop_v2614_Type
        {
        };

        [[maybe_unused]] loop_v2614_Type loop_v2614;
        for (std::size_t v2615 = 0; v2615 < v2613; ++v2615)
        {
            const size_t v2616 = (static_cast<size_t>(v2610) + static_cast<size_t>(v2615));
            const Vector v2617 = state.m_core.m_stream.m_machine.m_transform.m_output.m_table[v2615];
            const Vector v2618 = (state.m_core.m_stream.m_ola.m_buffer[v2616] + v2617);
            state.m_core.m_stream.m_ola.m_buffer[v2616] = v2618;
        }

        const size_t v2619 = (static_cast<size_t>(16384) - static_cast<size_t>(v2613));
        struct loop_v2620_Type
        {
        };

        [[maybe_unused]] loop_v2620_Type loop_v2620;
        for (std::size_t v2621 = 0; v2621 < v2619; ++v2621)
        {
            const size_t v2622 = (static_cast<size_t>(v2613) + static_cast<size_t>(v2621));
            const Vector v2623 = state.m_core.m_stream.m_machine.m_transform.m_output.m_table[v2622];
            const Vector v2624 = (state.m_core.m_stream.m_ola.m_buffer[v2621] + v2623);
            state.m_core.m_stream.m_ola.m_buffer[v2621] = v2624;
        }

    }

};
