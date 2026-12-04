#pragma once

// Generated from DSP.QuadDelay.step4. Do not edit.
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
#include <type_traits>

template<typename Number, size_t Size>
struct QuadDelayStep4
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        struct
        {
            Vector m_sample;
            Vector m_feedback;
            Vector m_tail;
            size_t m_hostSample;
        } m_write;

        Vector m_phaseModulation;
        std::array<float, 4> m_rotation;
        Vector m_dampingBase;
        Vector m_dampingWidth;
        bool m_playbackReady;
    };

    struct Output
    {
        Vector m_sample;
        bool m_launch;
    };

    template<typename State, typename InputView>
    static Output Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v0 = (input.m_write.m_tail * input.m_write.m_feedback);
        const Vector v1 = (input.m_write.m_sample + v0);
        const Vector v2 = (v1 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v3 = (v2 * v2);
        const Vector v4 = (v2 * (v3 + Vector::Splat(27)));
        const Vector v5 = Vector::FusedMultiplyAdd(v2 * Vector::Splat(9), v2, Vector::Splat(27));
        const Vector v6 = (v4 / v5);
        const Vector v7 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v6));
        const Vector v8 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v9 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * (v8 + Vector::Splat(27)));
        const Vector v10 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * Vector::Splat(9), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(27));
        const Vector v11 = (v9 / v10);
        const Vector v12 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v11));
        const Vector v13 = (v7 / v12);
        const bool v14 = (4 == 1);
        if (v14)
        {
            const size_t v15 = state.m_writer.m_subSample;
            const bool v16 = (v15 < 3);
            if (v16)
            {
                const size_t v17 = (static_cast<size_t>(v15) + static_cast<size_t>(1));
                state.m_writer.m_subSample = v17;
            }
            else
            {
                const size_t v18 = 0;
                state.m_writer.m_subSample = v18;
                const size_t v19 = (static_cast<size_t>(input.m_write.m_hostSample) % static_cast<size_t>(16777216));
                const double v20 = static_cast<double>(input.m_write.m_hostSample);
                const bool v21 = (v20 < state.m_writer.m_tape.m_firstSampleTime);
                double v22;
                if (v21)
                {
                    v22 = v20;
                }
                else
                {
                    v22 = state.m_writer.m_tape.m_firstSampleTime;
                }

                state.m_writer.m_tape.m_delayLine[v19] = v13;
                state.m_writer.m_tape.m_firstSampleTime = v22;
                state.m_writer.m_tape.m_latestSampleTime = v20;
                const Vector v23 = v13.Abs();
                state.m_writer.m_envelope = v23;
            }

        }
        else
        {
            const Vector v24 = (state.m_writer.m_decimator.m_first.m_first.m_coefficients.m_gain * v13);
            const Vector v25 = (v24 + state.m_writer.m_decimator.m_first.m_first.m_delay1);
            const Vector v26 = (v24 + v24);
            const Vector v27 = (v26 + state.m_writer.m_decimator.m_first.m_first.m_delay2);
            const Vector v28 = Vector::FusedMultiplyAdd(state.m_writer.m_decimator.m_first.m_first.m_coefficients.m_feedback1, v25, v27);
            const Vector v29 = Vector::FusedMultiplyAdd(state.m_writer.m_decimator.m_first.m_first.m_coefficients.m_feedback2, v25, v24);
            const Vector v30 = (state.m_writer.m_decimator.m_first.m_second.m_coefficients.m_gain * v25);
            const Vector v31 = (v30 + state.m_writer.m_decimator.m_first.m_second.m_delay1);
            const Vector v32 = (v30 + v30);
            const Vector v33 = (v32 + state.m_writer.m_decimator.m_first.m_second.m_delay2);
            const Vector v34 = Vector::FusedMultiplyAdd(state.m_writer.m_decimator.m_first.m_second.m_coefficients.m_feedback1, v31, v33);
            const Vector v35 = Vector::FusedMultiplyAdd(state.m_writer.m_decimator.m_first.m_second.m_coefficients.m_feedback2, v31, v30);
            const Vector v36 = (state.m_writer.m_decimator.m_second.m_first.m_coefficients.m_gain * v31);
            const Vector v37 = (v36 + state.m_writer.m_decimator.m_second.m_first.m_delay1);
            const Vector v38 = (v36 + v36);
            const Vector v39 = (v38 + state.m_writer.m_decimator.m_second.m_first.m_delay2);
            const Vector v40 = Vector::FusedMultiplyAdd(state.m_writer.m_decimator.m_second.m_first.m_coefficients.m_feedback1, v37, v39);
            const Vector v41 = Vector::FusedMultiplyAdd(state.m_writer.m_decimator.m_second.m_first.m_coefficients.m_feedback2, v37, v36);
            const Vector v42 = (state.m_writer.m_decimator.m_second.m_second.m_coefficients.m_gain * v37);
            const Vector v43 = (v42 + state.m_writer.m_decimator.m_second.m_second.m_delay1);
            const Vector v44 = (v42 + v42);
            const Vector v45 = (v44 + state.m_writer.m_decimator.m_second.m_second.m_delay2);
            const Vector v46 = Vector::FusedMultiplyAdd(state.m_writer.m_decimator.m_second.m_second.m_coefficients.m_feedback1, v43, v45);
            const Vector v47 = Vector::FusedMultiplyAdd(state.m_writer.m_decimator.m_second.m_second.m_coefficients.m_feedback2, v43, v42);
            state.m_writer.m_decimator.m_first.m_first.m_delay1 = v28;
            state.m_writer.m_decimator.m_first.m_first.m_delay2 = v29;
            state.m_writer.m_decimator.m_first.m_second.m_delay1 = v34;
            state.m_writer.m_decimator.m_first.m_second.m_delay2 = v35;
            state.m_writer.m_decimator.m_second.m_first.m_delay1 = v40;
            state.m_writer.m_decimator.m_second.m_first.m_delay2 = v41;
            state.m_writer.m_decimator.m_second.m_second.m_delay1 = v46;
            state.m_writer.m_decimator.m_second.m_second.m_delay2 = v47;
            const size_t v48 = state.m_writer.m_subSample;
            const bool v49 = (v48 < 3);
            if (v49)
            {
                const size_t v50 = (static_cast<size_t>(v48) + static_cast<size_t>(1));
                state.m_writer.m_subSample = v50;
            }
            else
            {
                const size_t v51 = 0;
                state.m_writer.m_subSample = v51;
                const size_t v52 = (static_cast<size_t>(input.m_write.m_hostSample) % static_cast<size_t>(16777216));
                const double v53 = static_cast<double>(input.m_write.m_hostSample);
                const bool v54 = (v53 < state.m_writer.m_tape.m_firstSampleTime);
                double v55;
                if (v54)
                {
                    v55 = v53;
                }
                else
                {
                    v55 = state.m_writer.m_tape.m_firstSampleTime;
                }

                state.m_writer.m_tape.m_delayLine[v52] = v43;
                state.m_writer.m_tape.m_firstSampleTime = v55;
                state.m_writer.m_tape.m_latestSampleTime = v53;
                const Vector v56 = v43.Abs();
                state.m_writer.m_envelope = v56;
            }

        }

        const bool v57 = (input.m_playbackReady == true);
        Vector v247;
        bool v248;
        if (v57)
        {
            const size_t v59 = state.m_playback.m_ola.m_index;
            const Vector v60 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(4096ULL)));
            const Vector v61 = (v60 - input.m_phaseModulation);
            const Vector v62 = (-v61);
            const Vector v63 = v62.Floor();
            const Vector v64 = (-v63);
            const Vector v65 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(4096ULL)));
            const Vector v66 = (v65 - input.m_phaseModulation);
            const Vector v67 = (v64 - v66);
            const MultiChannelNumber<std::uint32_t, Size> v68 = v64.template Convert<std::uint32_t>();
            Vector v69{};
            Vector v70{};
            Vector v71{};
            Vector v72{};
            for (std::size_t v73 = 0; v73 < Size; ++v73)
            {
                const bool v74 = (v68[v73] < 8192);
                size_t v76;
                if (v74)
                {
                    v76 = v68[v73];
                }
                else
                {
                    const size_t v75 = (static_cast<size_t>(8192) - static_cast<size_t>(2));
                    v76 = v75;
                }

                const bool v77 = (v76 <= v59);
                size_t v81;
                if (v77)
                {
                    const size_t v78 = (static_cast<size_t>(v59) - static_cast<size_t>(v76));
                    v81 = v78;
                }
                else
                {
                    const size_t v79 = (static_cast<size_t>(24576) - static_cast<size_t>(v76));
                    const size_t v80 = (static_cast<size_t>(v59) + static_cast<size_t>(v79));
                    v81 = v80;
                }

                const bool v82 = (0 < v81);
                size_t v85;
                if (v82)
                {
                    const size_t v83 = (static_cast<size_t>(v81) - static_cast<size_t>(1));
                    v85 = v83;
                }
                else
                {
                    const size_t v84 = (static_cast<size_t>(24576) - static_cast<size_t>(1));
                    v85 = v84;
                }

                const size_t v86 = (static_cast<size_t>(v81) + static_cast<size_t>(1));
                const bool v87 = (v86 < 24576);
                size_t v91;
                if (v87)
                {
                    const size_t v88 = (static_cast<size_t>(v81) + static_cast<size_t>(1));
                    v91 = v88;
                }
                else
                {
                    const size_t v89 = (static_cast<size_t>(v81) + static_cast<size_t>(1));
                    const size_t v90 = (static_cast<size_t>(v89) - static_cast<size_t>(24576));
                    v91 = v90;
                }

                const size_t v92 = (static_cast<size_t>(v81) + static_cast<size_t>(2));
                const bool v93 = (v92 < 24576);
                size_t v97;
                if (v93)
                {
                    const size_t v94 = (static_cast<size_t>(v81) + static_cast<size_t>(2));
                    v97 = v94;
                }
                else
                {
                    const size_t v95 = (static_cast<size_t>(v81) + static_cast<size_t>(2));
                    const size_t v96 = (static_cast<size_t>(v95) - static_cast<size_t>(24576));
                    v97 = v96;
                }

                const Vector v98 = state.m_playback.m_ola.m_buffer[v85];
                const Vector v99 = state.m_playback.m_ola.m_buffer[v81];
                const Vector v100 = state.m_playback.m_ola.m_buffer[v91];
                const Vector v101 = state.m_playback.m_ola.m_buffer[v97];
                v69[v73] = v98[v73];
                v70[v73] = v99[v73];
                v71[v73] = v100[v73];
                v72[v73] = v101[v73];
            }

            const Vector v103 = (v69 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-24f : -0x10000000000000p-53)));
            const Vector v104 = (v70 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-23f : 0x18000000000000p-52)));
            const Vector v105 = (v103 + v104);
            const Vector v106 = (v71 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-23f : 0x18000000000000p-52)));
            const Vector v107 = (v105 - v106);
            const Vector v108 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v109 = (v107 + v108);
            const Vector v110 = (v70 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-22f : 0x14000000000000p-51)));
            const Vector v111 = (v69 - v110);
            const Vector v112 = (v71 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v113 = (v111 + v112);
            const Vector v114 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v115 = (v113 - v114);
            const Vector v117 = (v69 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-24f : -0x10000000000000p-53)));
            const Vector v118 = (v71 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v119 = (v117 + v118);
            const Vector v120 = (v109 * v67);
            const Vector v121 = (v120 + v115);
            const Vector v122 = (v121 * v67);
            const Vector v123 = (v122 + v119);
            const Vector v124 = (v123 * v67);
            const Vector v125 = (v124 + v70);
            const size_t v127 = state.m_playback.m_ola.m_index;
            const size_t v128 = (static_cast<size_t>(v127) + static_cast<size_t>(16384));
            const bool v129 = (v128 < 24576);
            size_t v133;
            if (v129)
            {
                const size_t v130 = (static_cast<size_t>(v127) + static_cast<size_t>(16384));
                v133 = v130;
            }
            else
            {
                const size_t v131 = (static_cast<size_t>(v127) + static_cast<size_t>(16384));
                const size_t v132 = (static_cast<size_t>(v131) - static_cast<size_t>(24576));
                v133 = v132;
            }

            const size_t v134 = (static_cast<size_t>(v127) + static_cast<size_t>(1));
            const bool v135 = (v134 < 24576);
            size_t v139;
            if (v135)
            {
                const size_t v136 = (static_cast<size_t>(v127) + static_cast<size_t>(1));
                v139 = v136;
            }
            else
            {
                const size_t v137 = (static_cast<size_t>(v127) + static_cast<size_t>(1));
                const size_t v138 = (static_cast<size_t>(v137) - static_cast<size_t>(24576));
                v139 = v138;
            }

            const Vector v140 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_playback.m_ola.m_buffer[v133] = v140;
            state.m_playback.m_ola.m_index = v139;
            const size_t v141 = state.m_playback.m_clock.m_remaining;
            const bool v142 = (v141 <= 1);
            bool v145;
            if (v142)
            {
                const size_t v143 = 4096;
                state.m_playback.m_clock.m_remaining = v143;
                v145 = true;
            }
            else
            {
                const size_t v144 = (static_cast<size_t>(v141) - static_cast<size_t>(1));
                state.m_playback.m_clock.m_remaining = v144;
                v145 = false;
            }

            const Vector v146 = (v125 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-23f : 0x18000000000000p-52)));
            const bool v147 = (Size == 4);
            Vector v173;
            if (v147)
            {
                std::array<std::tuple<size_t, size_t, float>, 4> v148;
                for (std::size_t v149 = 0; v149 < 4; ++v149)
                {
                    const float v150 = (input.m_rotation[v149] * 0x800000p-21f);
                    const double v151 = static_cast<double>(v150);
                    const std::int64_t v152 = static_cast<std::int64_t>(v151);
                    const std::int64_t v153 = CodegenInteger::FloorMod(v152, static_cast<std::int64_t>(4LL));
                    const size_t v154 = static_cast<size_t>(v153);
                    const size_t v155 = (static_cast<size_t>(v149) + static_cast<size_t>(v154));
                    const size_t v156 = (static_cast<size_t>(v155) % static_cast<size_t>(4));
                    const size_t v157 = (static_cast<size_t>(v156) + static_cast<size_t>(1));
                    const size_t v158 = (static_cast<size_t>(v157) % static_cast<size_t>(4));
                    const double v159 = static_cast<double>(v152);
                    const float v160 = static_cast<float>(v159);
                    const float v161 = (v150 - v160);
                    std::get<0>(v148[v149]) = v156;
                    std::get<1>(v148[v149]) = v158;
                    std::get<2>(v148[v149]) = v161;
                }

                Vector v162{};
                Vector v163{};
                for (std::size_t v164 = 0; v164 < Size; ++v164)
                {
                    const Vector v165 = Vector::Splat(v146[std::get<0>(v148[v164])]);
                    const Vector v166 = Vector::Splat(v146[std::get<1>(v148[v164])]);
                    v162[v164] = v165[v164];
                    v163[v164] = v166[v164];
                }

                Vector v167{};
                for (std::size_t v168 = 0; v168 < Size; ++v168)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v167[v168] = std::get<2>(v148[v168]);
                }

                const Vector v169 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v167);
                const Vector v170 = (v162 * v169);
                const Vector v171 = (v163 * v167);
                const Vector v172 = (v170 + v171);
                v173 = v172;
            }
            else
            {
                v173 = v146;
            }

            const Vector v174 = Vector::IfLess(input.m_dampingBase, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), input.m_dampingBase, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
            const Vector v175 = Math4096::TanPi(v174);
            const Vector v176 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v175);
            const Vector v177 = (v175 / v176);
            state.m_damping.m_state.m_highPass.m_lowPass.m_G = v177;
            const Vector v180 = (input.m_dampingBase * input.m_dampingWidth);
            const Vector v181 = (input.m_dampingBase * input.m_dampingWidth);
            const Vector v182 = Vector::IfLess(v180, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v181, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
            const Vector v183 = Math4096::TanPi(v182);
            const Vector v184 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v183);
            const Vector v185 = (v183 / v184);
            state.m_damping.m_state.m_lowPass.m_G = v185;
            const Vector v190 = (v173 - state.m_damping.m_state.m_highPass.m_lowPass.m_s);
            const Vector v191 = Vector::FusedMultiplyAdd(v190, state.m_damping.m_state.m_highPass.m_lowPass.m_G, state.m_damping.m_state.m_highPass.m_lowPass.m_s);
            const Vector v192 = Vector::FusedMultiplyAdd(v190, state.m_damping.m_state.m_highPass.m_lowPass.m_G, v191);
            const Vector v193 = (v173 - v191);
            const Vector v194 = (v193 - state.m_damping.m_state.m_lowPass.m_s);
            const Vector v195 = Vector::FusedMultiplyAdd(v194, state.m_damping.m_state.m_lowPass.m_G, state.m_damping.m_state.m_lowPass.m_s);
            const Vector v196 = Vector::FusedMultiplyAdd(v194, state.m_damping.m_state.m_lowPass.m_G, v195);
            state.m_damping.m_state.m_highPass.m_lowPass.m_s = v192;
            state.m_damping.m_state.m_lowPass.m_s = v196;
            v247 = v195;
            v248 = v145;
        }
        else
        {
            const bool v197 = (Size == 4);
            Vector v223;
            if (v197)
            {
                std::array<std::tuple<size_t, size_t, float>, 4> v198;
                for (std::size_t v199 = 0; v199 < 4; ++v199)
                {
                    const float v200 = (input.m_rotation[v199] * 0x800000p-21f);
                    const double v201 = static_cast<double>(v200);
                    const std::int64_t v202 = static_cast<std::int64_t>(v201);
                    const std::int64_t v203 = CodegenInteger::FloorMod(v202, static_cast<std::int64_t>(4LL));
                    const size_t v204 = static_cast<size_t>(v203);
                    const size_t v205 = (static_cast<size_t>(v199) + static_cast<size_t>(v204));
                    const size_t v206 = (static_cast<size_t>(v205) % static_cast<size_t>(4));
                    const size_t v207 = (static_cast<size_t>(v206) + static_cast<size_t>(1));
                    const size_t v208 = (static_cast<size_t>(v207) % static_cast<size_t>(4));
                    const double v209 = static_cast<double>(v202);
                    const float v210 = static_cast<float>(v209);
                    const float v211 = (v200 - v210);
                    std::get<0>(v198[v199]) = v206;
                    std::get<1>(v198[v199]) = v208;
                    std::get<2>(v198[v199]) = v211;
                }

                Vector v212{};
                Vector v213{};
                for (std::size_t v214 = 0; v214 < Size; ++v214)
                {
                    const Vector v215 = Vector::Splat(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0))[std::get<0>(v198[v214])]);
                    const Vector v216 = Vector::Splat(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0))[std::get<1>(v198[v214])]);
                    v212[v214] = v215[v214];
                    v213[v214] = v216[v214];
                }

                Vector v217{};
                for (std::size_t v218 = 0; v218 < Size; ++v218)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v217[v218] = std::get<2>(v198[v218]);
                }

                const Vector v219 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v217);
                const Vector v220 = (v212 * v219);
                const Vector v221 = (v213 * v217);
                const Vector v222 = (v220 + v221);
                v223 = v222;
            }
            else
            {
                v223 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            }

            const Vector v224 = Vector::IfLess(input.m_dampingBase, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), input.m_dampingBase, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
            const Vector v225 = Math4096::TanPi(v224);
            const Vector v226 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v225);
            const Vector v227 = (v225 / v226);
            state.m_damping.m_state.m_highPass.m_lowPass.m_G = v227;
            const Vector v230 = (input.m_dampingBase * input.m_dampingWidth);
            const Vector v231 = (input.m_dampingBase * input.m_dampingWidth);
            const Vector v232 = Vector::IfLess(v230, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v231, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
            const Vector v233 = Math4096::TanPi(v232);
            const Vector v234 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v233);
            const Vector v235 = (v233 / v234);
            state.m_damping.m_state.m_lowPass.m_G = v235;
            const Vector v240 = (v223 - state.m_damping.m_state.m_highPass.m_lowPass.m_s);
            const Vector v241 = Vector::FusedMultiplyAdd(v240, state.m_damping.m_state.m_highPass.m_lowPass.m_G, state.m_damping.m_state.m_highPass.m_lowPass.m_s);
            const Vector v242 = Vector::FusedMultiplyAdd(v240, state.m_damping.m_state.m_highPass.m_lowPass.m_G, v241);
            const Vector v243 = (v223 - v241);
            const Vector v244 = (v243 - state.m_damping.m_state.m_lowPass.m_s);
            const Vector v245 = Vector::FusedMultiplyAdd(v244, state.m_damping.m_state.m_lowPass.m_G, state.m_damping.m_state.m_lowPass.m_s);
            const Vector v246 = Vector::FusedMultiplyAdd(v244, state.m_damping.m_state.m_lowPass.m_G, v245);
            state.m_damping.m_state.m_highPass.m_lowPass.m_s = v242;
            state.m_damping.m_state.m_lowPass.m_s = v246;
            v247 = v245;
            v248 = false;
        }

        Output output;
        output.m_sample = v247;
        output.m_launch = v248;
        return output;
    }

};
