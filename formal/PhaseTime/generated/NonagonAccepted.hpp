#pragma once

// Generated from SmartGridOne.Nonagon.processAccepted. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "TimeWarpInverter.hpp"
#include "NonagonModule.hpp"
#include "NonagonSequencerStep.hpp"
#include "NonagonSequencerSteady.hpp"
struct NonagonAccepted
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    using State = NonagonModule::State;

    template<typename Borrowed0, typename Borrowed1, typename Borrowed2, typename Borrowed3>
    struct Input
    {
        struct
        {
            struct
            {
                const Borrowed0& m_value;
            } m_matrix;

            struct
            {
                const Borrowed1& m_value;
            } m_arps;

            struct
            {
                const Borrowed2& m_value;
            } m_routing;

            struct
            {
                const Borrowed3& m_value;
            } m_octaves;

        } m_settings;

        bool m_running;
        bool m_hostFrame;
    };

    template<typename Borrowed0, typename Borrowed1, typename Borrowed2, typename Borrowed3>
    static void Process(State& state, [[maybe_unused]] const Input<Borrowed0, Borrowed1, Borrowed2, Borrowed3>& input)
    {
        const double v4 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_unmodulatedPhase;
        const double v5 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_modulatedPhase;
        const double v6 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_modulatedPhaseIncrement;
        const bool v7 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_turnaroundPhase.m_present;
        const double v8 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_turnaroundPhase.m_value;
        const std::int64_t v9 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_unmodulatedGlobalTickPosition;
        const std::int64_t v10 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_modulatedGlobalTickPosition;
        const std::int64_t v11 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_previousModulatedGlobalTickPosition;
        const std::array<std::tuple<std::tuple<size_t, size_t>, std::tuple<std::int64_t, std::int64_t, std::array<bool, 16>>, size_t, size_t, bool, bool, bool>, 6> v12 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_loops;
        const bool v13 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_running;
        const bool v14 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_anyChange;
        const bool v15 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_started;
        const bool v16 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_rebased;
        const double v29 = state.m_processor.m_core.m_clock.m_core.m_base.m_globalPeriodSamples;
        const double v55 = (1.0 / v29);
        const bool v56 = state.m_processor.m_core.m_sequencer.m_initialized;
        bool v58;
        if (v14)
        {
            v58 = true;
        }
        else
        {
            const bool v57 = !v56;
            v58 = v57;
        }

        bool v61;
        if (v58)
        {
            v61 = true;
        }
        else
        {
            const bool v59 = !input.m_running;
            bool v60;
            if (v59)
            {
                v60 = input.m_hostFrame;
            }
            else
            {
                v60 = false;
            }

            v61 = v60;
        }

        const bool v62 = (v61 == true);
        if (v62)
        {
            const size_t v63 = static_cast<size_t>(input.m_settings.m_matrix.m_value.m_operationInput[0].m_switch);
            const size_t v64 = (static_cast<size_t>(2) - static_cast<size_t>(v63));
            const unsigned v65 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[0].m_elements[0]);
            const unsigned v66 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[0].m_elements[1]);
            const unsigned v67 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[0].m_elements[2]);
            const unsigned v68 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[0].m_elements[3]);
            const unsigned v69 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[0].m_elements[4]);
            const unsigned v70 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[0].m_elements[5]);
            unsigned char v71{};
            for (std::size_t v72 = 0; v72 < 7; ++v72)
            {
                v71 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_matrix.m_value.m_operationInput[0].m_rhs[v72]) << v72);
            }

            const size_t v73 = static_cast<size_t>(input.m_settings.m_matrix.m_value.m_operationInput[1].m_switch);
            const size_t v74 = (static_cast<size_t>(2) - static_cast<size_t>(v73));
            const unsigned v75 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[1].m_elements[0]);
            const unsigned v76 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[1].m_elements[1]);
            const unsigned v77 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[1].m_elements[2]);
            const unsigned v78 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[1].m_elements[3]);
            const unsigned v79 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[1].m_elements[4]);
            const unsigned v80 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[1].m_elements[5]);
            unsigned char v81{};
            for (std::size_t v82 = 0; v82 < 7; ++v82)
            {
                v81 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_matrix.m_value.m_operationInput[1].m_rhs[v82]) << v82);
            }

            const size_t v83 = static_cast<size_t>(input.m_settings.m_matrix.m_value.m_operationInput[2].m_switch);
            const size_t v84 = (static_cast<size_t>(2) - static_cast<size_t>(v83));
            const unsigned v85 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[2].m_elements[0]);
            const unsigned v86 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[2].m_elements[1]);
            const unsigned v87 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[2].m_elements[2]);
            const unsigned v88 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[2].m_elements[3]);
            const unsigned v89 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[2].m_elements[4]);
            const unsigned v90 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[2].m_elements[5]);
            unsigned char v91{};
            for (std::size_t v92 = 0; v92 < 7; ++v92)
            {
                v91 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_matrix.m_value.m_operationInput[2].m_rhs[v92]) << v92);
            }

            const size_t v93 = static_cast<size_t>(input.m_settings.m_matrix.m_value.m_operationInput[3].m_switch);
            const size_t v94 = (static_cast<size_t>(2) - static_cast<size_t>(v93));
            const unsigned v95 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[3].m_elements[0]);
            const unsigned v96 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[3].m_elements[1]);
            const unsigned v97 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[3].m_elements[2]);
            const unsigned v98 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[3].m_elements[3]);
            const unsigned v99 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[3].m_elements[4]);
            const unsigned v100 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[3].m_elements[5]);
            unsigned char v101{};
            for (std::size_t v102 = 0; v102 < 7; ++v102)
            {
                v101 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_matrix.m_value.m_operationInput[3].m_rhs[v102]) << v102);
            }

            const size_t v103 = static_cast<size_t>(input.m_settings.m_matrix.m_value.m_operationInput[4].m_switch);
            const size_t v104 = (static_cast<size_t>(2) - static_cast<size_t>(v103));
            const unsigned v105 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[4].m_elements[0]);
            const unsigned v106 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[4].m_elements[1]);
            const unsigned v107 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[4].m_elements[2]);
            const unsigned v108 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[4].m_elements[3]);
            const unsigned v109 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[4].m_elements[4]);
            const unsigned v110 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[4].m_elements[5]);
            unsigned char v111{};
            for (std::size_t v112 = 0; v112 < 7; ++v112)
            {
                v111 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_matrix.m_value.m_operationInput[4].m_rhs[v112]) << v112);
            }

            const size_t v113 = static_cast<size_t>(input.m_settings.m_matrix.m_value.m_operationInput[5].m_switch);
            const size_t v114 = (static_cast<size_t>(2) - static_cast<size_t>(v113));
            const unsigned v115 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[5].m_elements[0]);
            const unsigned v116 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[5].m_elements[1]);
            const unsigned v117 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[5].m_elements[2]);
            const unsigned v118 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[5].m_elements[3]);
            const unsigned v119 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[5].m_elements[4]);
            const unsigned v120 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_operationInput[5].m_elements[5]);
            unsigned char v121{};
            for (std::size_t v122 = 0; v122 < 7; ++v122)
            {
                v121 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_matrix.m_value.m_operationInput[5].m_rhs[v122]) << v122);
            }

            const unsigned v123 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_accumulatorInput[0].m_interval);
            const unsigned v124 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_accumulatorInput[1].m_interval);
            const unsigned v125 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_accumulatorInput[2].m_interval);
            [[maybe_unused]] unsigned char loop_v126;
            loop_v126 = static_cast<unsigned char>(0ULL);
            for (std::size_t v127 = 0; v127 < 6; ++v127)
            {
                const bool v128 = (input.m_settings.m_matrix.m_value.m_laneInput[0].m_coMuteInput.m_coMutes[v127] == true);
                unsigned char v131;
                if (v128)
                {
                    const unsigned char v129 = static_cast<unsigned char>((static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v127) & 63ULL);
                    const unsigned char v130 = (loop_v126 | v129);
                    v131 = v130;
                }
                else
                {
                    v131 = loop_v126;
                }

                loop_v126 = v131;
            }

            const unsigned char v132 = static_cast<unsigned char>((~static_cast<unsigned long long>(loop_v126)) & 63ULL);
            const unsigned v133 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_laneInput[0].m_chooserInput.m_baseStrategy);
            const unsigned v134 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_laneInput[0].m_chooserInput.m_strategy);
            [[maybe_unused]] unsigned char loop_v135;
            loop_v135 = static_cast<unsigned char>(0ULL);
            for (std::size_t v136 = 0; v136 < 6; ++v136)
            {
                const bool v137 = (input.m_settings.m_matrix.m_value.m_laneInput[1].m_coMuteInput.m_coMutes[v136] == true);
                unsigned char v140;
                if (v137)
                {
                    const unsigned char v138 = static_cast<unsigned char>((static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v136) & 63ULL);
                    const unsigned char v139 = (loop_v135 | v138);
                    v140 = v139;
                }
                else
                {
                    v140 = loop_v135;
                }

                loop_v135 = v140;
            }

            const unsigned char v141 = static_cast<unsigned char>((~static_cast<unsigned long long>(loop_v135)) & 63ULL);
            const unsigned v142 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_laneInput[1].m_chooserInput.m_baseStrategy);
            const unsigned v143 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_laneInput[1].m_chooserInput.m_strategy);
            [[maybe_unused]] unsigned char loop_v144;
            loop_v144 = static_cast<unsigned char>(0ULL);
            for (std::size_t v145 = 0; v145 < 6; ++v145)
            {
                const bool v146 = (input.m_settings.m_matrix.m_value.m_laneInput[2].m_coMuteInput.m_coMutes[v145] == true);
                unsigned char v149;
                if (v146)
                {
                    const unsigned char v147 = static_cast<unsigned char>((static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v145) & 63ULL);
                    const unsigned char v148 = (loop_v144 | v147);
                    v149 = v148;
                }
                else
                {
                    v149 = loop_v144;
                }

                loop_v144 = v149;
            }

            const unsigned char v150 = static_cast<unsigned char>((~static_cast<unsigned long long>(loop_v144)) & 63ULL);
            const unsigned v151 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_laneInput[2].m_chooserInput.m_baseStrategy);
            const unsigned v152 = static_cast<unsigned>(input.m_settings.m_matrix.m_value.m_laneInput[2].m_chooserInput.m_strategy);
            const size_t v153 = (static_cast<size_t>(3) * static_cast<size_t>(0));
            const size_t v154 = (static_cast<size_t>(v153) + static_cast<size_t>(0));
            std::array<std::tuple<float, float, float, float, float>, 9> v155;
            std::get<0>(v155[0]) = input.m_settings.m_arps.m_value.m_zoneHeight[0];
            std::get<1>(v155[0]) = input.m_settings.m_arps.m_value.m_zoneOverlap[0];
            std::get<2>(v155[0]) = input.m_settings.m_arps.m_value.m_offset[0];
            std::get<3>(v155[0]) = input.m_settings.m_arps.m_value.m_interval[0];
            std::get<4>(v155[0]) = input.m_settings.m_arps.m_value.m_pageInterval[0];
            std::get<0>(v155[1]) = input.m_settings.m_arps.m_value.m_zoneHeight[1];
            std::get<1>(v155[1]) = input.m_settings.m_arps.m_value.m_zoneOverlap[1];
            std::get<2>(v155[1]) = input.m_settings.m_arps.m_value.m_offset[1];
            std::get<3>(v155[1]) = input.m_settings.m_arps.m_value.m_interval[1];
            std::get<4>(v155[1]) = input.m_settings.m_arps.m_value.m_pageInterval[1];
            std::get<0>(v155[2]) = input.m_settings.m_arps.m_value.m_zoneHeight[2];
            std::get<1>(v155[2]) = input.m_settings.m_arps.m_value.m_zoneOverlap[2];
            std::get<2>(v155[2]) = input.m_settings.m_arps.m_value.m_offset[2];
            std::get<3>(v155[2]) = input.m_settings.m_arps.m_value.m_interval[2];
            std::get<4>(v155[2]) = input.m_settings.m_arps.m_value.m_pageInterval[2];
            std::get<0>(v155[3]) = input.m_settings.m_arps.m_value.m_zoneHeight[3];
            std::get<1>(v155[3]) = input.m_settings.m_arps.m_value.m_zoneOverlap[3];
            std::get<2>(v155[3]) = input.m_settings.m_arps.m_value.m_offset[3];
            std::get<3>(v155[3]) = input.m_settings.m_arps.m_value.m_interval[3];
            std::get<4>(v155[3]) = input.m_settings.m_arps.m_value.m_pageInterval[3];
            std::get<0>(v155[4]) = input.m_settings.m_arps.m_value.m_zoneHeight[4];
            std::get<1>(v155[4]) = input.m_settings.m_arps.m_value.m_zoneOverlap[4];
            std::get<2>(v155[4]) = input.m_settings.m_arps.m_value.m_offset[4];
            std::get<3>(v155[4]) = input.m_settings.m_arps.m_value.m_interval[4];
            std::get<4>(v155[4]) = input.m_settings.m_arps.m_value.m_pageInterval[4];
            std::get<0>(v155[5]) = input.m_settings.m_arps.m_value.m_zoneHeight[5];
            std::get<1>(v155[5]) = input.m_settings.m_arps.m_value.m_zoneOverlap[5];
            std::get<2>(v155[5]) = input.m_settings.m_arps.m_value.m_offset[5];
            std::get<3>(v155[5]) = input.m_settings.m_arps.m_value.m_interval[5];
            std::get<4>(v155[5]) = input.m_settings.m_arps.m_value.m_pageInterval[5];
            std::get<0>(v155[6]) = input.m_settings.m_arps.m_value.m_zoneHeight[6];
            std::get<1>(v155[6]) = input.m_settings.m_arps.m_value.m_zoneOverlap[6];
            std::get<2>(v155[6]) = input.m_settings.m_arps.m_value.m_offset[6];
            std::get<3>(v155[6]) = input.m_settings.m_arps.m_value.m_interval[6];
            std::get<4>(v155[6]) = input.m_settings.m_arps.m_value.m_pageInterval[6];
            std::get<0>(v155[7]) = input.m_settings.m_arps.m_value.m_zoneHeight[7];
            std::get<1>(v155[7]) = input.m_settings.m_arps.m_value.m_zoneOverlap[7];
            std::get<2>(v155[7]) = input.m_settings.m_arps.m_value.m_offset[7];
            std::get<3>(v155[7]) = input.m_settings.m_arps.m_value.m_interval[7];
            std::get<4>(v155[7]) = input.m_settings.m_arps.m_value.m_pageInterval[7];
            std::get<0>(v155[8]) = input.m_settings.m_arps.m_value.m_zoneHeight[8];
            std::get<1>(v155[8]) = input.m_settings.m_arps.m_value.m_zoneOverlap[8];
            std::get<2>(v155[8]) = input.m_settings.m_arps.m_value.m_offset[8];
            std::get<3>(v155[8]) = input.m_settings.m_arps.m_value.m_interval[8];
            std::get<4>(v155[8]) = input.m_settings.m_arps.m_value.m_pageInterval[8];
            const size_t v156 = (static_cast<size_t>(3) * static_cast<size_t>(0));
            const size_t v157 = (static_cast<size_t>(v156) + static_cast<size_t>(1));
            std::array<std::tuple<float, float, float, float, float>, 9> v158;
            std::get<0>(v158[0]) = input.m_settings.m_arps.m_value.m_zoneHeight[0];
            std::get<1>(v158[0]) = input.m_settings.m_arps.m_value.m_zoneOverlap[0];
            std::get<2>(v158[0]) = input.m_settings.m_arps.m_value.m_offset[0];
            std::get<3>(v158[0]) = input.m_settings.m_arps.m_value.m_interval[0];
            std::get<4>(v158[0]) = input.m_settings.m_arps.m_value.m_pageInterval[0];
            std::get<0>(v158[1]) = input.m_settings.m_arps.m_value.m_zoneHeight[1];
            std::get<1>(v158[1]) = input.m_settings.m_arps.m_value.m_zoneOverlap[1];
            std::get<2>(v158[1]) = input.m_settings.m_arps.m_value.m_offset[1];
            std::get<3>(v158[1]) = input.m_settings.m_arps.m_value.m_interval[1];
            std::get<4>(v158[1]) = input.m_settings.m_arps.m_value.m_pageInterval[1];
            std::get<0>(v158[2]) = input.m_settings.m_arps.m_value.m_zoneHeight[2];
            std::get<1>(v158[2]) = input.m_settings.m_arps.m_value.m_zoneOverlap[2];
            std::get<2>(v158[2]) = input.m_settings.m_arps.m_value.m_offset[2];
            std::get<3>(v158[2]) = input.m_settings.m_arps.m_value.m_interval[2];
            std::get<4>(v158[2]) = input.m_settings.m_arps.m_value.m_pageInterval[2];
            std::get<0>(v158[3]) = input.m_settings.m_arps.m_value.m_zoneHeight[3];
            std::get<1>(v158[3]) = input.m_settings.m_arps.m_value.m_zoneOverlap[3];
            std::get<2>(v158[3]) = input.m_settings.m_arps.m_value.m_offset[3];
            std::get<3>(v158[3]) = input.m_settings.m_arps.m_value.m_interval[3];
            std::get<4>(v158[3]) = input.m_settings.m_arps.m_value.m_pageInterval[3];
            std::get<0>(v158[4]) = input.m_settings.m_arps.m_value.m_zoneHeight[4];
            std::get<1>(v158[4]) = input.m_settings.m_arps.m_value.m_zoneOverlap[4];
            std::get<2>(v158[4]) = input.m_settings.m_arps.m_value.m_offset[4];
            std::get<3>(v158[4]) = input.m_settings.m_arps.m_value.m_interval[4];
            std::get<4>(v158[4]) = input.m_settings.m_arps.m_value.m_pageInterval[4];
            std::get<0>(v158[5]) = input.m_settings.m_arps.m_value.m_zoneHeight[5];
            std::get<1>(v158[5]) = input.m_settings.m_arps.m_value.m_zoneOverlap[5];
            std::get<2>(v158[5]) = input.m_settings.m_arps.m_value.m_offset[5];
            std::get<3>(v158[5]) = input.m_settings.m_arps.m_value.m_interval[5];
            std::get<4>(v158[5]) = input.m_settings.m_arps.m_value.m_pageInterval[5];
            std::get<0>(v158[6]) = input.m_settings.m_arps.m_value.m_zoneHeight[6];
            std::get<1>(v158[6]) = input.m_settings.m_arps.m_value.m_zoneOverlap[6];
            std::get<2>(v158[6]) = input.m_settings.m_arps.m_value.m_offset[6];
            std::get<3>(v158[6]) = input.m_settings.m_arps.m_value.m_interval[6];
            std::get<4>(v158[6]) = input.m_settings.m_arps.m_value.m_pageInterval[6];
            std::get<0>(v158[7]) = input.m_settings.m_arps.m_value.m_zoneHeight[7];
            std::get<1>(v158[7]) = input.m_settings.m_arps.m_value.m_zoneOverlap[7];
            std::get<2>(v158[7]) = input.m_settings.m_arps.m_value.m_offset[7];
            std::get<3>(v158[7]) = input.m_settings.m_arps.m_value.m_interval[7];
            std::get<4>(v158[7]) = input.m_settings.m_arps.m_value.m_pageInterval[7];
            std::get<0>(v158[8]) = input.m_settings.m_arps.m_value.m_zoneHeight[8];
            std::get<1>(v158[8]) = input.m_settings.m_arps.m_value.m_zoneOverlap[8];
            std::get<2>(v158[8]) = input.m_settings.m_arps.m_value.m_offset[8];
            std::get<3>(v158[8]) = input.m_settings.m_arps.m_value.m_interval[8];
            std::get<4>(v158[8]) = input.m_settings.m_arps.m_value.m_pageInterval[8];
            const size_t v159 = (static_cast<size_t>(3) * static_cast<size_t>(0));
            const size_t v160 = (static_cast<size_t>(v159) + static_cast<size_t>(2));
            std::array<std::tuple<float, float, float, float, float>, 9> v161;
            std::get<0>(v161[0]) = input.m_settings.m_arps.m_value.m_zoneHeight[0];
            std::get<1>(v161[0]) = input.m_settings.m_arps.m_value.m_zoneOverlap[0];
            std::get<2>(v161[0]) = input.m_settings.m_arps.m_value.m_offset[0];
            std::get<3>(v161[0]) = input.m_settings.m_arps.m_value.m_interval[0];
            std::get<4>(v161[0]) = input.m_settings.m_arps.m_value.m_pageInterval[0];
            std::get<0>(v161[1]) = input.m_settings.m_arps.m_value.m_zoneHeight[1];
            std::get<1>(v161[1]) = input.m_settings.m_arps.m_value.m_zoneOverlap[1];
            std::get<2>(v161[1]) = input.m_settings.m_arps.m_value.m_offset[1];
            std::get<3>(v161[1]) = input.m_settings.m_arps.m_value.m_interval[1];
            std::get<4>(v161[1]) = input.m_settings.m_arps.m_value.m_pageInterval[1];
            std::get<0>(v161[2]) = input.m_settings.m_arps.m_value.m_zoneHeight[2];
            std::get<1>(v161[2]) = input.m_settings.m_arps.m_value.m_zoneOverlap[2];
            std::get<2>(v161[2]) = input.m_settings.m_arps.m_value.m_offset[2];
            std::get<3>(v161[2]) = input.m_settings.m_arps.m_value.m_interval[2];
            std::get<4>(v161[2]) = input.m_settings.m_arps.m_value.m_pageInterval[2];
            std::get<0>(v161[3]) = input.m_settings.m_arps.m_value.m_zoneHeight[3];
            std::get<1>(v161[3]) = input.m_settings.m_arps.m_value.m_zoneOverlap[3];
            std::get<2>(v161[3]) = input.m_settings.m_arps.m_value.m_offset[3];
            std::get<3>(v161[3]) = input.m_settings.m_arps.m_value.m_interval[3];
            std::get<4>(v161[3]) = input.m_settings.m_arps.m_value.m_pageInterval[3];
            std::get<0>(v161[4]) = input.m_settings.m_arps.m_value.m_zoneHeight[4];
            std::get<1>(v161[4]) = input.m_settings.m_arps.m_value.m_zoneOverlap[4];
            std::get<2>(v161[4]) = input.m_settings.m_arps.m_value.m_offset[4];
            std::get<3>(v161[4]) = input.m_settings.m_arps.m_value.m_interval[4];
            std::get<4>(v161[4]) = input.m_settings.m_arps.m_value.m_pageInterval[4];
            std::get<0>(v161[5]) = input.m_settings.m_arps.m_value.m_zoneHeight[5];
            std::get<1>(v161[5]) = input.m_settings.m_arps.m_value.m_zoneOverlap[5];
            std::get<2>(v161[5]) = input.m_settings.m_arps.m_value.m_offset[5];
            std::get<3>(v161[5]) = input.m_settings.m_arps.m_value.m_interval[5];
            std::get<4>(v161[5]) = input.m_settings.m_arps.m_value.m_pageInterval[5];
            std::get<0>(v161[6]) = input.m_settings.m_arps.m_value.m_zoneHeight[6];
            std::get<1>(v161[6]) = input.m_settings.m_arps.m_value.m_zoneOverlap[6];
            std::get<2>(v161[6]) = input.m_settings.m_arps.m_value.m_offset[6];
            std::get<3>(v161[6]) = input.m_settings.m_arps.m_value.m_interval[6];
            std::get<4>(v161[6]) = input.m_settings.m_arps.m_value.m_pageInterval[6];
            std::get<0>(v161[7]) = input.m_settings.m_arps.m_value.m_zoneHeight[7];
            std::get<1>(v161[7]) = input.m_settings.m_arps.m_value.m_zoneOverlap[7];
            std::get<2>(v161[7]) = input.m_settings.m_arps.m_value.m_offset[7];
            std::get<3>(v161[7]) = input.m_settings.m_arps.m_value.m_interval[7];
            std::get<4>(v161[7]) = input.m_settings.m_arps.m_value.m_pageInterval[7];
            std::get<0>(v161[8]) = input.m_settings.m_arps.m_value.m_zoneHeight[8];
            std::get<1>(v161[8]) = input.m_settings.m_arps.m_value.m_zoneOverlap[8];
            std::get<2>(v161[8]) = input.m_settings.m_arps.m_value.m_offset[8];
            std::get<3>(v161[8]) = input.m_settings.m_arps.m_value.m_interval[8];
            std::get<4>(v161[8]) = input.m_settings.m_arps.m_value.m_pageInterval[8];
            const float v162 = (0.0f + std::get<0>(v155[v154]));
            const float v163 = (std::get<0>(v158[v157]) * std::get<1>(v158[v157]));
            const float v164 = (v162 - v163);
            const float v165 = (v164 + std::get<0>(v158[v157]));
            const float v166 = (std::get<0>(v161[v160]) * std::get<1>(v161[v160]));
            const float v167 = (v165 - v166);
            const float v168 = (v167 + std::get<0>(v161[v160]));
            const size_t v169 = (static_cast<size_t>(3) * static_cast<size_t>(1));
            const size_t v170 = (static_cast<size_t>(v169) + static_cast<size_t>(0));
            std::array<std::tuple<float, float, float, float, float>, 9> v171;
            std::get<0>(v171[0]) = input.m_settings.m_arps.m_value.m_zoneHeight[0];
            std::get<1>(v171[0]) = input.m_settings.m_arps.m_value.m_zoneOverlap[0];
            std::get<2>(v171[0]) = input.m_settings.m_arps.m_value.m_offset[0];
            std::get<3>(v171[0]) = input.m_settings.m_arps.m_value.m_interval[0];
            std::get<4>(v171[0]) = input.m_settings.m_arps.m_value.m_pageInterval[0];
            std::get<0>(v171[1]) = input.m_settings.m_arps.m_value.m_zoneHeight[1];
            std::get<1>(v171[1]) = input.m_settings.m_arps.m_value.m_zoneOverlap[1];
            std::get<2>(v171[1]) = input.m_settings.m_arps.m_value.m_offset[1];
            std::get<3>(v171[1]) = input.m_settings.m_arps.m_value.m_interval[1];
            std::get<4>(v171[1]) = input.m_settings.m_arps.m_value.m_pageInterval[1];
            std::get<0>(v171[2]) = input.m_settings.m_arps.m_value.m_zoneHeight[2];
            std::get<1>(v171[2]) = input.m_settings.m_arps.m_value.m_zoneOverlap[2];
            std::get<2>(v171[2]) = input.m_settings.m_arps.m_value.m_offset[2];
            std::get<3>(v171[2]) = input.m_settings.m_arps.m_value.m_interval[2];
            std::get<4>(v171[2]) = input.m_settings.m_arps.m_value.m_pageInterval[2];
            std::get<0>(v171[3]) = input.m_settings.m_arps.m_value.m_zoneHeight[3];
            std::get<1>(v171[3]) = input.m_settings.m_arps.m_value.m_zoneOverlap[3];
            std::get<2>(v171[3]) = input.m_settings.m_arps.m_value.m_offset[3];
            std::get<3>(v171[3]) = input.m_settings.m_arps.m_value.m_interval[3];
            std::get<4>(v171[3]) = input.m_settings.m_arps.m_value.m_pageInterval[3];
            std::get<0>(v171[4]) = input.m_settings.m_arps.m_value.m_zoneHeight[4];
            std::get<1>(v171[4]) = input.m_settings.m_arps.m_value.m_zoneOverlap[4];
            std::get<2>(v171[4]) = input.m_settings.m_arps.m_value.m_offset[4];
            std::get<3>(v171[4]) = input.m_settings.m_arps.m_value.m_interval[4];
            std::get<4>(v171[4]) = input.m_settings.m_arps.m_value.m_pageInterval[4];
            std::get<0>(v171[5]) = input.m_settings.m_arps.m_value.m_zoneHeight[5];
            std::get<1>(v171[5]) = input.m_settings.m_arps.m_value.m_zoneOverlap[5];
            std::get<2>(v171[5]) = input.m_settings.m_arps.m_value.m_offset[5];
            std::get<3>(v171[5]) = input.m_settings.m_arps.m_value.m_interval[5];
            std::get<4>(v171[5]) = input.m_settings.m_arps.m_value.m_pageInterval[5];
            std::get<0>(v171[6]) = input.m_settings.m_arps.m_value.m_zoneHeight[6];
            std::get<1>(v171[6]) = input.m_settings.m_arps.m_value.m_zoneOverlap[6];
            std::get<2>(v171[6]) = input.m_settings.m_arps.m_value.m_offset[6];
            std::get<3>(v171[6]) = input.m_settings.m_arps.m_value.m_interval[6];
            std::get<4>(v171[6]) = input.m_settings.m_arps.m_value.m_pageInterval[6];
            std::get<0>(v171[7]) = input.m_settings.m_arps.m_value.m_zoneHeight[7];
            std::get<1>(v171[7]) = input.m_settings.m_arps.m_value.m_zoneOverlap[7];
            std::get<2>(v171[7]) = input.m_settings.m_arps.m_value.m_offset[7];
            std::get<3>(v171[7]) = input.m_settings.m_arps.m_value.m_interval[7];
            std::get<4>(v171[7]) = input.m_settings.m_arps.m_value.m_pageInterval[7];
            std::get<0>(v171[8]) = input.m_settings.m_arps.m_value.m_zoneHeight[8];
            std::get<1>(v171[8]) = input.m_settings.m_arps.m_value.m_zoneOverlap[8];
            std::get<2>(v171[8]) = input.m_settings.m_arps.m_value.m_offset[8];
            std::get<3>(v171[8]) = input.m_settings.m_arps.m_value.m_interval[8];
            std::get<4>(v171[8]) = input.m_settings.m_arps.m_value.m_pageInterval[8];
            const size_t v172 = (static_cast<size_t>(3) * static_cast<size_t>(1));
            const size_t v173 = (static_cast<size_t>(v172) + static_cast<size_t>(1));
            std::array<std::tuple<float, float, float, float, float>, 9> v174;
            std::get<0>(v174[0]) = input.m_settings.m_arps.m_value.m_zoneHeight[0];
            std::get<1>(v174[0]) = input.m_settings.m_arps.m_value.m_zoneOverlap[0];
            std::get<2>(v174[0]) = input.m_settings.m_arps.m_value.m_offset[0];
            std::get<3>(v174[0]) = input.m_settings.m_arps.m_value.m_interval[0];
            std::get<4>(v174[0]) = input.m_settings.m_arps.m_value.m_pageInterval[0];
            std::get<0>(v174[1]) = input.m_settings.m_arps.m_value.m_zoneHeight[1];
            std::get<1>(v174[1]) = input.m_settings.m_arps.m_value.m_zoneOverlap[1];
            std::get<2>(v174[1]) = input.m_settings.m_arps.m_value.m_offset[1];
            std::get<3>(v174[1]) = input.m_settings.m_arps.m_value.m_interval[1];
            std::get<4>(v174[1]) = input.m_settings.m_arps.m_value.m_pageInterval[1];
            std::get<0>(v174[2]) = input.m_settings.m_arps.m_value.m_zoneHeight[2];
            std::get<1>(v174[2]) = input.m_settings.m_arps.m_value.m_zoneOverlap[2];
            std::get<2>(v174[2]) = input.m_settings.m_arps.m_value.m_offset[2];
            std::get<3>(v174[2]) = input.m_settings.m_arps.m_value.m_interval[2];
            std::get<4>(v174[2]) = input.m_settings.m_arps.m_value.m_pageInterval[2];
            std::get<0>(v174[3]) = input.m_settings.m_arps.m_value.m_zoneHeight[3];
            std::get<1>(v174[3]) = input.m_settings.m_arps.m_value.m_zoneOverlap[3];
            std::get<2>(v174[3]) = input.m_settings.m_arps.m_value.m_offset[3];
            std::get<3>(v174[3]) = input.m_settings.m_arps.m_value.m_interval[3];
            std::get<4>(v174[3]) = input.m_settings.m_arps.m_value.m_pageInterval[3];
            std::get<0>(v174[4]) = input.m_settings.m_arps.m_value.m_zoneHeight[4];
            std::get<1>(v174[4]) = input.m_settings.m_arps.m_value.m_zoneOverlap[4];
            std::get<2>(v174[4]) = input.m_settings.m_arps.m_value.m_offset[4];
            std::get<3>(v174[4]) = input.m_settings.m_arps.m_value.m_interval[4];
            std::get<4>(v174[4]) = input.m_settings.m_arps.m_value.m_pageInterval[4];
            std::get<0>(v174[5]) = input.m_settings.m_arps.m_value.m_zoneHeight[5];
            std::get<1>(v174[5]) = input.m_settings.m_arps.m_value.m_zoneOverlap[5];
            std::get<2>(v174[5]) = input.m_settings.m_arps.m_value.m_offset[5];
            std::get<3>(v174[5]) = input.m_settings.m_arps.m_value.m_interval[5];
            std::get<4>(v174[5]) = input.m_settings.m_arps.m_value.m_pageInterval[5];
            std::get<0>(v174[6]) = input.m_settings.m_arps.m_value.m_zoneHeight[6];
            std::get<1>(v174[6]) = input.m_settings.m_arps.m_value.m_zoneOverlap[6];
            std::get<2>(v174[6]) = input.m_settings.m_arps.m_value.m_offset[6];
            std::get<3>(v174[6]) = input.m_settings.m_arps.m_value.m_interval[6];
            std::get<4>(v174[6]) = input.m_settings.m_arps.m_value.m_pageInterval[6];
            std::get<0>(v174[7]) = input.m_settings.m_arps.m_value.m_zoneHeight[7];
            std::get<1>(v174[7]) = input.m_settings.m_arps.m_value.m_zoneOverlap[7];
            std::get<2>(v174[7]) = input.m_settings.m_arps.m_value.m_offset[7];
            std::get<3>(v174[7]) = input.m_settings.m_arps.m_value.m_interval[7];
            std::get<4>(v174[7]) = input.m_settings.m_arps.m_value.m_pageInterval[7];
            std::get<0>(v174[8]) = input.m_settings.m_arps.m_value.m_zoneHeight[8];
            std::get<1>(v174[8]) = input.m_settings.m_arps.m_value.m_zoneOverlap[8];
            std::get<2>(v174[8]) = input.m_settings.m_arps.m_value.m_offset[8];
            std::get<3>(v174[8]) = input.m_settings.m_arps.m_value.m_interval[8];
            std::get<4>(v174[8]) = input.m_settings.m_arps.m_value.m_pageInterval[8];
            const size_t v175 = (static_cast<size_t>(3) * static_cast<size_t>(1));
            const size_t v176 = (static_cast<size_t>(v175) + static_cast<size_t>(2));
            std::array<std::tuple<float, float, float, float, float>, 9> v177;
            std::get<0>(v177[0]) = input.m_settings.m_arps.m_value.m_zoneHeight[0];
            std::get<1>(v177[0]) = input.m_settings.m_arps.m_value.m_zoneOverlap[0];
            std::get<2>(v177[0]) = input.m_settings.m_arps.m_value.m_offset[0];
            std::get<3>(v177[0]) = input.m_settings.m_arps.m_value.m_interval[0];
            std::get<4>(v177[0]) = input.m_settings.m_arps.m_value.m_pageInterval[0];
            std::get<0>(v177[1]) = input.m_settings.m_arps.m_value.m_zoneHeight[1];
            std::get<1>(v177[1]) = input.m_settings.m_arps.m_value.m_zoneOverlap[1];
            std::get<2>(v177[1]) = input.m_settings.m_arps.m_value.m_offset[1];
            std::get<3>(v177[1]) = input.m_settings.m_arps.m_value.m_interval[1];
            std::get<4>(v177[1]) = input.m_settings.m_arps.m_value.m_pageInterval[1];
            std::get<0>(v177[2]) = input.m_settings.m_arps.m_value.m_zoneHeight[2];
            std::get<1>(v177[2]) = input.m_settings.m_arps.m_value.m_zoneOverlap[2];
            std::get<2>(v177[2]) = input.m_settings.m_arps.m_value.m_offset[2];
            std::get<3>(v177[2]) = input.m_settings.m_arps.m_value.m_interval[2];
            std::get<4>(v177[2]) = input.m_settings.m_arps.m_value.m_pageInterval[2];
            std::get<0>(v177[3]) = input.m_settings.m_arps.m_value.m_zoneHeight[3];
            std::get<1>(v177[3]) = input.m_settings.m_arps.m_value.m_zoneOverlap[3];
            std::get<2>(v177[3]) = input.m_settings.m_arps.m_value.m_offset[3];
            std::get<3>(v177[3]) = input.m_settings.m_arps.m_value.m_interval[3];
            std::get<4>(v177[3]) = input.m_settings.m_arps.m_value.m_pageInterval[3];
            std::get<0>(v177[4]) = input.m_settings.m_arps.m_value.m_zoneHeight[4];
            std::get<1>(v177[4]) = input.m_settings.m_arps.m_value.m_zoneOverlap[4];
            std::get<2>(v177[4]) = input.m_settings.m_arps.m_value.m_offset[4];
            std::get<3>(v177[4]) = input.m_settings.m_arps.m_value.m_interval[4];
            std::get<4>(v177[4]) = input.m_settings.m_arps.m_value.m_pageInterval[4];
            std::get<0>(v177[5]) = input.m_settings.m_arps.m_value.m_zoneHeight[5];
            std::get<1>(v177[5]) = input.m_settings.m_arps.m_value.m_zoneOverlap[5];
            std::get<2>(v177[5]) = input.m_settings.m_arps.m_value.m_offset[5];
            std::get<3>(v177[5]) = input.m_settings.m_arps.m_value.m_interval[5];
            std::get<4>(v177[5]) = input.m_settings.m_arps.m_value.m_pageInterval[5];
            std::get<0>(v177[6]) = input.m_settings.m_arps.m_value.m_zoneHeight[6];
            std::get<1>(v177[6]) = input.m_settings.m_arps.m_value.m_zoneOverlap[6];
            std::get<2>(v177[6]) = input.m_settings.m_arps.m_value.m_offset[6];
            std::get<3>(v177[6]) = input.m_settings.m_arps.m_value.m_interval[6];
            std::get<4>(v177[6]) = input.m_settings.m_arps.m_value.m_pageInterval[6];
            std::get<0>(v177[7]) = input.m_settings.m_arps.m_value.m_zoneHeight[7];
            std::get<1>(v177[7]) = input.m_settings.m_arps.m_value.m_zoneOverlap[7];
            std::get<2>(v177[7]) = input.m_settings.m_arps.m_value.m_offset[7];
            std::get<3>(v177[7]) = input.m_settings.m_arps.m_value.m_interval[7];
            std::get<4>(v177[7]) = input.m_settings.m_arps.m_value.m_pageInterval[7];
            std::get<0>(v177[8]) = input.m_settings.m_arps.m_value.m_zoneHeight[8];
            std::get<1>(v177[8]) = input.m_settings.m_arps.m_value.m_zoneOverlap[8];
            std::get<2>(v177[8]) = input.m_settings.m_arps.m_value.m_offset[8];
            std::get<3>(v177[8]) = input.m_settings.m_arps.m_value.m_interval[8];
            std::get<4>(v177[8]) = input.m_settings.m_arps.m_value.m_pageInterval[8];
            const float v178 = (0.0f + std::get<0>(v171[v170]));
            const float v179 = (std::get<0>(v174[v173]) * std::get<1>(v174[v173]));
            const float v180 = (v178 - v179);
            const float v181 = (v180 + std::get<0>(v174[v173]));
            const float v182 = (std::get<0>(v177[v176]) * std::get<1>(v177[v176]));
            const float v183 = (v181 - v182);
            const float v184 = (v183 + std::get<0>(v177[v176]));
            const size_t v185 = (static_cast<size_t>(3) * static_cast<size_t>(2));
            const size_t v186 = (static_cast<size_t>(v185) + static_cast<size_t>(0));
            std::array<std::tuple<float, float, float, float, float>, 9> v187;
            std::get<0>(v187[0]) = input.m_settings.m_arps.m_value.m_zoneHeight[0];
            std::get<1>(v187[0]) = input.m_settings.m_arps.m_value.m_zoneOverlap[0];
            std::get<2>(v187[0]) = input.m_settings.m_arps.m_value.m_offset[0];
            std::get<3>(v187[0]) = input.m_settings.m_arps.m_value.m_interval[0];
            std::get<4>(v187[0]) = input.m_settings.m_arps.m_value.m_pageInterval[0];
            std::get<0>(v187[1]) = input.m_settings.m_arps.m_value.m_zoneHeight[1];
            std::get<1>(v187[1]) = input.m_settings.m_arps.m_value.m_zoneOverlap[1];
            std::get<2>(v187[1]) = input.m_settings.m_arps.m_value.m_offset[1];
            std::get<3>(v187[1]) = input.m_settings.m_arps.m_value.m_interval[1];
            std::get<4>(v187[1]) = input.m_settings.m_arps.m_value.m_pageInterval[1];
            std::get<0>(v187[2]) = input.m_settings.m_arps.m_value.m_zoneHeight[2];
            std::get<1>(v187[2]) = input.m_settings.m_arps.m_value.m_zoneOverlap[2];
            std::get<2>(v187[2]) = input.m_settings.m_arps.m_value.m_offset[2];
            std::get<3>(v187[2]) = input.m_settings.m_arps.m_value.m_interval[2];
            std::get<4>(v187[2]) = input.m_settings.m_arps.m_value.m_pageInterval[2];
            std::get<0>(v187[3]) = input.m_settings.m_arps.m_value.m_zoneHeight[3];
            std::get<1>(v187[3]) = input.m_settings.m_arps.m_value.m_zoneOverlap[3];
            std::get<2>(v187[3]) = input.m_settings.m_arps.m_value.m_offset[3];
            std::get<3>(v187[3]) = input.m_settings.m_arps.m_value.m_interval[3];
            std::get<4>(v187[3]) = input.m_settings.m_arps.m_value.m_pageInterval[3];
            std::get<0>(v187[4]) = input.m_settings.m_arps.m_value.m_zoneHeight[4];
            std::get<1>(v187[4]) = input.m_settings.m_arps.m_value.m_zoneOverlap[4];
            std::get<2>(v187[4]) = input.m_settings.m_arps.m_value.m_offset[4];
            std::get<3>(v187[4]) = input.m_settings.m_arps.m_value.m_interval[4];
            std::get<4>(v187[4]) = input.m_settings.m_arps.m_value.m_pageInterval[4];
            std::get<0>(v187[5]) = input.m_settings.m_arps.m_value.m_zoneHeight[5];
            std::get<1>(v187[5]) = input.m_settings.m_arps.m_value.m_zoneOverlap[5];
            std::get<2>(v187[5]) = input.m_settings.m_arps.m_value.m_offset[5];
            std::get<3>(v187[5]) = input.m_settings.m_arps.m_value.m_interval[5];
            std::get<4>(v187[5]) = input.m_settings.m_arps.m_value.m_pageInterval[5];
            std::get<0>(v187[6]) = input.m_settings.m_arps.m_value.m_zoneHeight[6];
            std::get<1>(v187[6]) = input.m_settings.m_arps.m_value.m_zoneOverlap[6];
            std::get<2>(v187[6]) = input.m_settings.m_arps.m_value.m_offset[6];
            std::get<3>(v187[6]) = input.m_settings.m_arps.m_value.m_interval[6];
            std::get<4>(v187[6]) = input.m_settings.m_arps.m_value.m_pageInterval[6];
            std::get<0>(v187[7]) = input.m_settings.m_arps.m_value.m_zoneHeight[7];
            std::get<1>(v187[7]) = input.m_settings.m_arps.m_value.m_zoneOverlap[7];
            std::get<2>(v187[7]) = input.m_settings.m_arps.m_value.m_offset[7];
            std::get<3>(v187[7]) = input.m_settings.m_arps.m_value.m_interval[7];
            std::get<4>(v187[7]) = input.m_settings.m_arps.m_value.m_pageInterval[7];
            std::get<0>(v187[8]) = input.m_settings.m_arps.m_value.m_zoneHeight[8];
            std::get<1>(v187[8]) = input.m_settings.m_arps.m_value.m_zoneOverlap[8];
            std::get<2>(v187[8]) = input.m_settings.m_arps.m_value.m_offset[8];
            std::get<3>(v187[8]) = input.m_settings.m_arps.m_value.m_interval[8];
            std::get<4>(v187[8]) = input.m_settings.m_arps.m_value.m_pageInterval[8];
            const size_t v188 = (static_cast<size_t>(3) * static_cast<size_t>(2));
            const size_t v189 = (static_cast<size_t>(v188) + static_cast<size_t>(1));
            std::array<std::tuple<float, float, float, float, float>, 9> v190;
            std::get<0>(v190[0]) = input.m_settings.m_arps.m_value.m_zoneHeight[0];
            std::get<1>(v190[0]) = input.m_settings.m_arps.m_value.m_zoneOverlap[0];
            std::get<2>(v190[0]) = input.m_settings.m_arps.m_value.m_offset[0];
            std::get<3>(v190[0]) = input.m_settings.m_arps.m_value.m_interval[0];
            std::get<4>(v190[0]) = input.m_settings.m_arps.m_value.m_pageInterval[0];
            std::get<0>(v190[1]) = input.m_settings.m_arps.m_value.m_zoneHeight[1];
            std::get<1>(v190[1]) = input.m_settings.m_arps.m_value.m_zoneOverlap[1];
            std::get<2>(v190[1]) = input.m_settings.m_arps.m_value.m_offset[1];
            std::get<3>(v190[1]) = input.m_settings.m_arps.m_value.m_interval[1];
            std::get<4>(v190[1]) = input.m_settings.m_arps.m_value.m_pageInterval[1];
            std::get<0>(v190[2]) = input.m_settings.m_arps.m_value.m_zoneHeight[2];
            std::get<1>(v190[2]) = input.m_settings.m_arps.m_value.m_zoneOverlap[2];
            std::get<2>(v190[2]) = input.m_settings.m_arps.m_value.m_offset[2];
            std::get<3>(v190[2]) = input.m_settings.m_arps.m_value.m_interval[2];
            std::get<4>(v190[2]) = input.m_settings.m_arps.m_value.m_pageInterval[2];
            std::get<0>(v190[3]) = input.m_settings.m_arps.m_value.m_zoneHeight[3];
            std::get<1>(v190[3]) = input.m_settings.m_arps.m_value.m_zoneOverlap[3];
            std::get<2>(v190[3]) = input.m_settings.m_arps.m_value.m_offset[3];
            std::get<3>(v190[3]) = input.m_settings.m_arps.m_value.m_interval[3];
            std::get<4>(v190[3]) = input.m_settings.m_arps.m_value.m_pageInterval[3];
            std::get<0>(v190[4]) = input.m_settings.m_arps.m_value.m_zoneHeight[4];
            std::get<1>(v190[4]) = input.m_settings.m_arps.m_value.m_zoneOverlap[4];
            std::get<2>(v190[4]) = input.m_settings.m_arps.m_value.m_offset[4];
            std::get<3>(v190[4]) = input.m_settings.m_arps.m_value.m_interval[4];
            std::get<4>(v190[4]) = input.m_settings.m_arps.m_value.m_pageInterval[4];
            std::get<0>(v190[5]) = input.m_settings.m_arps.m_value.m_zoneHeight[5];
            std::get<1>(v190[5]) = input.m_settings.m_arps.m_value.m_zoneOverlap[5];
            std::get<2>(v190[5]) = input.m_settings.m_arps.m_value.m_offset[5];
            std::get<3>(v190[5]) = input.m_settings.m_arps.m_value.m_interval[5];
            std::get<4>(v190[5]) = input.m_settings.m_arps.m_value.m_pageInterval[5];
            std::get<0>(v190[6]) = input.m_settings.m_arps.m_value.m_zoneHeight[6];
            std::get<1>(v190[6]) = input.m_settings.m_arps.m_value.m_zoneOverlap[6];
            std::get<2>(v190[6]) = input.m_settings.m_arps.m_value.m_offset[6];
            std::get<3>(v190[6]) = input.m_settings.m_arps.m_value.m_interval[6];
            std::get<4>(v190[6]) = input.m_settings.m_arps.m_value.m_pageInterval[6];
            std::get<0>(v190[7]) = input.m_settings.m_arps.m_value.m_zoneHeight[7];
            std::get<1>(v190[7]) = input.m_settings.m_arps.m_value.m_zoneOverlap[7];
            std::get<2>(v190[7]) = input.m_settings.m_arps.m_value.m_offset[7];
            std::get<3>(v190[7]) = input.m_settings.m_arps.m_value.m_interval[7];
            std::get<4>(v190[7]) = input.m_settings.m_arps.m_value.m_pageInterval[7];
            std::get<0>(v190[8]) = input.m_settings.m_arps.m_value.m_zoneHeight[8];
            std::get<1>(v190[8]) = input.m_settings.m_arps.m_value.m_zoneOverlap[8];
            std::get<2>(v190[8]) = input.m_settings.m_arps.m_value.m_offset[8];
            std::get<3>(v190[8]) = input.m_settings.m_arps.m_value.m_interval[8];
            std::get<4>(v190[8]) = input.m_settings.m_arps.m_value.m_pageInterval[8];
            const size_t v191 = (static_cast<size_t>(3) * static_cast<size_t>(2));
            const size_t v192 = (static_cast<size_t>(v191) + static_cast<size_t>(2));
            std::array<std::tuple<float, float, float, float, float>, 9> v193;
            std::get<0>(v193[0]) = input.m_settings.m_arps.m_value.m_zoneHeight[0];
            std::get<1>(v193[0]) = input.m_settings.m_arps.m_value.m_zoneOverlap[0];
            std::get<2>(v193[0]) = input.m_settings.m_arps.m_value.m_offset[0];
            std::get<3>(v193[0]) = input.m_settings.m_arps.m_value.m_interval[0];
            std::get<4>(v193[0]) = input.m_settings.m_arps.m_value.m_pageInterval[0];
            std::get<0>(v193[1]) = input.m_settings.m_arps.m_value.m_zoneHeight[1];
            std::get<1>(v193[1]) = input.m_settings.m_arps.m_value.m_zoneOverlap[1];
            std::get<2>(v193[1]) = input.m_settings.m_arps.m_value.m_offset[1];
            std::get<3>(v193[1]) = input.m_settings.m_arps.m_value.m_interval[1];
            std::get<4>(v193[1]) = input.m_settings.m_arps.m_value.m_pageInterval[1];
            std::get<0>(v193[2]) = input.m_settings.m_arps.m_value.m_zoneHeight[2];
            std::get<1>(v193[2]) = input.m_settings.m_arps.m_value.m_zoneOverlap[2];
            std::get<2>(v193[2]) = input.m_settings.m_arps.m_value.m_offset[2];
            std::get<3>(v193[2]) = input.m_settings.m_arps.m_value.m_interval[2];
            std::get<4>(v193[2]) = input.m_settings.m_arps.m_value.m_pageInterval[2];
            std::get<0>(v193[3]) = input.m_settings.m_arps.m_value.m_zoneHeight[3];
            std::get<1>(v193[3]) = input.m_settings.m_arps.m_value.m_zoneOverlap[3];
            std::get<2>(v193[3]) = input.m_settings.m_arps.m_value.m_offset[3];
            std::get<3>(v193[3]) = input.m_settings.m_arps.m_value.m_interval[3];
            std::get<4>(v193[3]) = input.m_settings.m_arps.m_value.m_pageInterval[3];
            std::get<0>(v193[4]) = input.m_settings.m_arps.m_value.m_zoneHeight[4];
            std::get<1>(v193[4]) = input.m_settings.m_arps.m_value.m_zoneOverlap[4];
            std::get<2>(v193[4]) = input.m_settings.m_arps.m_value.m_offset[4];
            std::get<3>(v193[4]) = input.m_settings.m_arps.m_value.m_interval[4];
            std::get<4>(v193[4]) = input.m_settings.m_arps.m_value.m_pageInterval[4];
            std::get<0>(v193[5]) = input.m_settings.m_arps.m_value.m_zoneHeight[5];
            std::get<1>(v193[5]) = input.m_settings.m_arps.m_value.m_zoneOverlap[5];
            std::get<2>(v193[5]) = input.m_settings.m_arps.m_value.m_offset[5];
            std::get<3>(v193[5]) = input.m_settings.m_arps.m_value.m_interval[5];
            std::get<4>(v193[5]) = input.m_settings.m_arps.m_value.m_pageInterval[5];
            std::get<0>(v193[6]) = input.m_settings.m_arps.m_value.m_zoneHeight[6];
            std::get<1>(v193[6]) = input.m_settings.m_arps.m_value.m_zoneOverlap[6];
            std::get<2>(v193[6]) = input.m_settings.m_arps.m_value.m_offset[6];
            std::get<3>(v193[6]) = input.m_settings.m_arps.m_value.m_interval[6];
            std::get<4>(v193[6]) = input.m_settings.m_arps.m_value.m_pageInterval[6];
            std::get<0>(v193[7]) = input.m_settings.m_arps.m_value.m_zoneHeight[7];
            std::get<1>(v193[7]) = input.m_settings.m_arps.m_value.m_zoneOverlap[7];
            std::get<2>(v193[7]) = input.m_settings.m_arps.m_value.m_offset[7];
            std::get<3>(v193[7]) = input.m_settings.m_arps.m_value.m_interval[7];
            std::get<4>(v193[7]) = input.m_settings.m_arps.m_value.m_pageInterval[7];
            std::get<0>(v193[8]) = input.m_settings.m_arps.m_value.m_zoneHeight[8];
            std::get<1>(v193[8]) = input.m_settings.m_arps.m_value.m_zoneOverlap[8];
            std::get<2>(v193[8]) = input.m_settings.m_arps.m_value.m_offset[8];
            std::get<3>(v193[8]) = input.m_settings.m_arps.m_value.m_interval[8];
            std::get<4>(v193[8]) = input.m_settings.m_arps.m_value.m_pageInterval[8];
            const float v194 = (0.0f + std::get<0>(v187[v186]));
            const float v195 = (std::get<0>(v190[v189]) * std::get<1>(v190[v189]));
            const float v196 = (v194 - v195);
            const float v197 = (v196 + std::get<0>(v190[v189]));
            const float v198 = (std::get<0>(v193[v192]) * std::get<1>(v193[v192]));
            const float v199 = (v197 - v198);
            const float v200 = (v199 + std::get<0>(v193[v192]));
            const size_t v201 = (static_cast<size_t>(0) / static_cast<size_t>(3));
            const bool v202 = (v201 == 0);
            bool v203;
            if (v202)
            {
                v203 = true;
            }
            else
            {
                v203 = false;
            }

            const bool v204 = (v203 == true);
            float v213;
            float v214;
            float v215;
            float v216;
            float v217;
            if (v204)
            {
                v213 = v162;
                v214 = v164;
                v215 = v165;
                v216 = v167;
                v217 = v168;
            }
            else
            {
                const bool v205 = (v201 == 1);
                bool v206;
                if (v205)
                {
                    v206 = true;
                }
                else
                {
                    v206 = false;
                }

                const bool v207 = (v206 == true);
                float v208;
                float v209;
                float v210;
                float v211;
                float v212;
                if (v207)
                {
                    v208 = v178;
                    v209 = v180;
                    v210 = v181;
                    v211 = v183;
                    v212 = v184;
                }
                else
                {
                    v208 = v194;
                    v209 = v196;
                    v210 = v197;
                    v211 = v199;
                    v212 = v200;
                }

                v213 = v208;
                v214 = v209;
                v215 = v210;
                v216 = v211;
                v217 = v212;
            }

            const size_t v218 = (static_cast<size_t>(0) % static_cast<size_t>(3));
            const bool v219 = (v218 == 0);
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
            float v227;
            float v228;
            if (v221)
            {
                v227 = 0.0f;
                v228 = v213;
            }
            else
            {
                const bool v222 = (v218 == 1);
                bool v223;
                if (v222)
                {
                    v223 = true;
                }
                else
                {
                    v223 = false;
                }

                const bool v224 = (v223 == true);
                float v225;
                float v226;
                if (v224)
                {
                    v225 = v214;
                    v226 = v215;
                }
                else
                {
                    v225 = v216;
                    v226 = v217;
                }

                v227 = v225;
                v228 = v226;
            }

            const bool v229 = (input.m_settings.m_arps.m_value.m_input[0].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v232;
            if (v229)
            {
                v232 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v230 = (static_cast<std::int64_t>(8LL) < input.m_settings.m_arps.m_value.m_input[0].m_rhythmLength);
                std::int64_t v231;
                if (v230)
                {
                    v231 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v231 = input.m_settings.m_arps.m_value.m_input[0].m_rhythmLength;
                }

                v232 = v231;
            }

            const size_t v233 = static_cast<size_t>(v232);
            unsigned char v234{};
            for (std::size_t v235 = 0; v235 < 8; ++v235)
            {
                v234 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_arps.m_value.m_input[0].m_rhythm[v235]) << v235);
            }

            const double v236 = static_cast<double>(input.m_settings.m_arps.m_value.m_offset[0]);
            const double v237 = static_cast<double>(input.m_settings.m_arps.m_value.m_interval[0]);
            const double v238 = static_cast<double>(input.m_settings.m_arps.m_value.m_pageInterval[0]);
            const double v239 = static_cast<double>(v227);
            const double v240 = static_cast<double>(v228);
            const size_t v241 = (static_cast<size_t>(1) / static_cast<size_t>(3));
            const bool v242 = (v241 == 0);
            bool v243;
            if (v242)
            {
                v243 = true;
            }
            else
            {
                v243 = false;
            }

            const bool v244 = (v243 == true);
            float v253;
            float v254;
            float v255;
            float v256;
            float v257;
            if (v244)
            {
                v253 = v162;
                v254 = v164;
                v255 = v165;
                v256 = v167;
                v257 = v168;
            }
            else
            {
                const bool v245 = (v241 == 1);
                bool v246;
                if (v245)
                {
                    v246 = true;
                }
                else
                {
                    v246 = false;
                }

                const bool v247 = (v246 == true);
                float v248;
                float v249;
                float v250;
                float v251;
                float v252;
                if (v247)
                {
                    v248 = v178;
                    v249 = v180;
                    v250 = v181;
                    v251 = v183;
                    v252 = v184;
                }
                else
                {
                    v248 = v194;
                    v249 = v196;
                    v250 = v197;
                    v251 = v199;
                    v252 = v200;
                }

                v253 = v248;
                v254 = v249;
                v255 = v250;
                v256 = v251;
                v257 = v252;
            }

            const size_t v258 = (static_cast<size_t>(1) % static_cast<size_t>(3));
            const bool v259 = (v258 == 0);
            bool v260;
            if (v259)
            {
                v260 = true;
            }
            else
            {
                v260 = false;
            }

            const bool v261 = (v260 == true);
            float v267;
            float v268;
            if (v261)
            {
                v267 = 0.0f;
                v268 = v253;
            }
            else
            {
                const bool v262 = (v258 == 1);
                bool v263;
                if (v262)
                {
                    v263 = true;
                }
                else
                {
                    v263 = false;
                }

                const bool v264 = (v263 == true);
                float v265;
                float v266;
                if (v264)
                {
                    v265 = v254;
                    v266 = v255;
                }
                else
                {
                    v265 = v256;
                    v266 = v257;
                }

                v267 = v265;
                v268 = v266;
            }

            const bool v269 = (input.m_settings.m_arps.m_value.m_input[1].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v272;
            if (v269)
            {
                v272 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v270 = (static_cast<std::int64_t>(8LL) < input.m_settings.m_arps.m_value.m_input[1].m_rhythmLength);
                std::int64_t v271;
                if (v270)
                {
                    v271 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v271 = input.m_settings.m_arps.m_value.m_input[1].m_rhythmLength;
                }

                v272 = v271;
            }

            const size_t v273 = static_cast<size_t>(v272);
            unsigned char v274{};
            for (std::size_t v275 = 0; v275 < 8; ++v275)
            {
                v274 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_arps.m_value.m_input[1].m_rhythm[v275]) << v275);
            }

            const double v276 = static_cast<double>(input.m_settings.m_arps.m_value.m_offset[1]);
            const double v277 = static_cast<double>(input.m_settings.m_arps.m_value.m_interval[1]);
            const double v278 = static_cast<double>(input.m_settings.m_arps.m_value.m_pageInterval[1]);
            const double v279 = static_cast<double>(v267);
            const double v280 = static_cast<double>(v268);
            const size_t v281 = (static_cast<size_t>(2) / static_cast<size_t>(3));
            const bool v282 = (v281 == 0);
            bool v283;
            if (v282)
            {
                v283 = true;
            }
            else
            {
                v283 = false;
            }

            const bool v284 = (v283 == true);
            float v293;
            float v294;
            float v295;
            float v296;
            float v297;
            if (v284)
            {
                v293 = v162;
                v294 = v164;
                v295 = v165;
                v296 = v167;
                v297 = v168;
            }
            else
            {
                const bool v285 = (v281 == 1);
                bool v286;
                if (v285)
                {
                    v286 = true;
                }
                else
                {
                    v286 = false;
                }

                const bool v287 = (v286 == true);
                float v288;
                float v289;
                float v290;
                float v291;
                float v292;
                if (v287)
                {
                    v288 = v178;
                    v289 = v180;
                    v290 = v181;
                    v291 = v183;
                    v292 = v184;
                }
                else
                {
                    v288 = v194;
                    v289 = v196;
                    v290 = v197;
                    v291 = v199;
                    v292 = v200;
                }

                v293 = v288;
                v294 = v289;
                v295 = v290;
                v296 = v291;
                v297 = v292;
            }

            const size_t v298 = (static_cast<size_t>(2) % static_cast<size_t>(3));
            const bool v299 = (v298 == 0);
            bool v300;
            if (v299)
            {
                v300 = true;
            }
            else
            {
                v300 = false;
            }

            const bool v301 = (v300 == true);
            float v307;
            float v308;
            if (v301)
            {
                v307 = 0.0f;
                v308 = v293;
            }
            else
            {
                const bool v302 = (v298 == 1);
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
                float v305;
                float v306;
                if (v304)
                {
                    v305 = v294;
                    v306 = v295;
                }
                else
                {
                    v305 = v296;
                    v306 = v297;
                }

                v307 = v305;
                v308 = v306;
            }

            const bool v309 = (input.m_settings.m_arps.m_value.m_input[2].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v312;
            if (v309)
            {
                v312 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v310 = (static_cast<std::int64_t>(8LL) < input.m_settings.m_arps.m_value.m_input[2].m_rhythmLength);
                std::int64_t v311;
                if (v310)
                {
                    v311 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v311 = input.m_settings.m_arps.m_value.m_input[2].m_rhythmLength;
                }

                v312 = v311;
            }

            const size_t v313 = static_cast<size_t>(v312);
            unsigned char v314{};
            for (std::size_t v315 = 0; v315 < 8; ++v315)
            {
                v314 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_arps.m_value.m_input[2].m_rhythm[v315]) << v315);
            }

            const double v316 = static_cast<double>(input.m_settings.m_arps.m_value.m_offset[2]);
            const double v317 = static_cast<double>(input.m_settings.m_arps.m_value.m_interval[2]);
            const double v318 = static_cast<double>(input.m_settings.m_arps.m_value.m_pageInterval[2]);
            const double v319 = static_cast<double>(v307);
            const double v320 = static_cast<double>(v308);
            const size_t v321 = (static_cast<size_t>(3) / static_cast<size_t>(3));
            const bool v322 = (v321 == 0);
            bool v323;
            if (v322)
            {
                v323 = true;
            }
            else
            {
                v323 = false;
            }

            const bool v324 = (v323 == true);
            float v333;
            float v334;
            float v335;
            float v336;
            float v337;
            if (v324)
            {
                v333 = v162;
                v334 = v164;
                v335 = v165;
                v336 = v167;
                v337 = v168;
            }
            else
            {
                const bool v325 = (v321 == 1);
                bool v326;
                if (v325)
                {
                    v326 = true;
                }
                else
                {
                    v326 = false;
                }

                const bool v327 = (v326 == true);
                float v328;
                float v329;
                float v330;
                float v331;
                float v332;
                if (v327)
                {
                    v328 = v178;
                    v329 = v180;
                    v330 = v181;
                    v331 = v183;
                    v332 = v184;
                }
                else
                {
                    v328 = v194;
                    v329 = v196;
                    v330 = v197;
                    v331 = v199;
                    v332 = v200;
                }

                v333 = v328;
                v334 = v329;
                v335 = v330;
                v336 = v331;
                v337 = v332;
            }

            const size_t v338 = (static_cast<size_t>(3) % static_cast<size_t>(3));
            const bool v339 = (v338 == 0);
            bool v340;
            if (v339)
            {
                v340 = true;
            }
            else
            {
                v340 = false;
            }

            const bool v341 = (v340 == true);
            float v347;
            float v348;
            if (v341)
            {
                v347 = 0.0f;
                v348 = v333;
            }
            else
            {
                const bool v342 = (v338 == 1);
                bool v343;
                if (v342)
                {
                    v343 = true;
                }
                else
                {
                    v343 = false;
                }

                const bool v344 = (v343 == true);
                float v345;
                float v346;
                if (v344)
                {
                    v345 = v334;
                    v346 = v335;
                }
                else
                {
                    v345 = v336;
                    v346 = v337;
                }

                v347 = v345;
                v348 = v346;
            }

            const bool v349 = (input.m_settings.m_arps.m_value.m_input[3].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v352;
            if (v349)
            {
                v352 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v350 = (static_cast<std::int64_t>(8LL) < input.m_settings.m_arps.m_value.m_input[3].m_rhythmLength);
                std::int64_t v351;
                if (v350)
                {
                    v351 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v351 = input.m_settings.m_arps.m_value.m_input[3].m_rhythmLength;
                }

                v352 = v351;
            }

            const size_t v353 = static_cast<size_t>(v352);
            unsigned char v354{};
            for (std::size_t v355 = 0; v355 < 8; ++v355)
            {
                v354 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_arps.m_value.m_input[3].m_rhythm[v355]) << v355);
            }

            const double v356 = static_cast<double>(input.m_settings.m_arps.m_value.m_offset[3]);
            const double v357 = static_cast<double>(input.m_settings.m_arps.m_value.m_interval[3]);
            const double v358 = static_cast<double>(input.m_settings.m_arps.m_value.m_pageInterval[3]);
            const double v359 = static_cast<double>(v347);
            const double v360 = static_cast<double>(v348);
            const size_t v361 = (static_cast<size_t>(4) / static_cast<size_t>(3));
            const bool v362 = (v361 == 0);
            bool v363;
            if (v362)
            {
                v363 = true;
            }
            else
            {
                v363 = false;
            }

            const bool v364 = (v363 == true);
            float v373;
            float v374;
            float v375;
            float v376;
            float v377;
            if (v364)
            {
                v373 = v162;
                v374 = v164;
                v375 = v165;
                v376 = v167;
                v377 = v168;
            }
            else
            {
                const bool v365 = (v361 == 1);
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
                float v368;
                float v369;
                float v370;
                float v371;
                float v372;
                if (v367)
                {
                    v368 = v178;
                    v369 = v180;
                    v370 = v181;
                    v371 = v183;
                    v372 = v184;
                }
                else
                {
                    v368 = v194;
                    v369 = v196;
                    v370 = v197;
                    v371 = v199;
                    v372 = v200;
                }

                v373 = v368;
                v374 = v369;
                v375 = v370;
                v376 = v371;
                v377 = v372;
            }

            const size_t v378 = (static_cast<size_t>(4) % static_cast<size_t>(3));
            const bool v379 = (v378 == 0);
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
            float v387;
            float v388;
            if (v381)
            {
                v387 = 0.0f;
                v388 = v373;
            }
            else
            {
                const bool v382 = (v378 == 1);
                bool v383;
                if (v382)
                {
                    v383 = true;
                }
                else
                {
                    v383 = false;
                }

                const bool v384 = (v383 == true);
                float v385;
                float v386;
                if (v384)
                {
                    v385 = v374;
                    v386 = v375;
                }
                else
                {
                    v385 = v376;
                    v386 = v377;
                }

                v387 = v385;
                v388 = v386;
            }

            const bool v389 = (input.m_settings.m_arps.m_value.m_input[4].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v392;
            if (v389)
            {
                v392 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v390 = (static_cast<std::int64_t>(8LL) < input.m_settings.m_arps.m_value.m_input[4].m_rhythmLength);
                std::int64_t v391;
                if (v390)
                {
                    v391 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v391 = input.m_settings.m_arps.m_value.m_input[4].m_rhythmLength;
                }

                v392 = v391;
            }

            const size_t v393 = static_cast<size_t>(v392);
            unsigned char v394{};
            for (std::size_t v395 = 0; v395 < 8; ++v395)
            {
                v394 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_arps.m_value.m_input[4].m_rhythm[v395]) << v395);
            }

            const double v396 = static_cast<double>(input.m_settings.m_arps.m_value.m_offset[4]);
            const double v397 = static_cast<double>(input.m_settings.m_arps.m_value.m_interval[4]);
            const double v398 = static_cast<double>(input.m_settings.m_arps.m_value.m_pageInterval[4]);
            const double v399 = static_cast<double>(v387);
            const double v400 = static_cast<double>(v388);
            const size_t v401 = (static_cast<size_t>(5) / static_cast<size_t>(3));
            const bool v402 = (v401 == 0);
            bool v403;
            if (v402)
            {
                v403 = true;
            }
            else
            {
                v403 = false;
            }

            const bool v404 = (v403 == true);
            float v413;
            float v414;
            float v415;
            float v416;
            float v417;
            if (v404)
            {
                v413 = v162;
                v414 = v164;
                v415 = v165;
                v416 = v167;
                v417 = v168;
            }
            else
            {
                const bool v405 = (v401 == 1);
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
                float v408;
                float v409;
                float v410;
                float v411;
                float v412;
                if (v407)
                {
                    v408 = v178;
                    v409 = v180;
                    v410 = v181;
                    v411 = v183;
                    v412 = v184;
                }
                else
                {
                    v408 = v194;
                    v409 = v196;
                    v410 = v197;
                    v411 = v199;
                    v412 = v200;
                }

                v413 = v408;
                v414 = v409;
                v415 = v410;
                v416 = v411;
                v417 = v412;
            }

            const size_t v418 = (static_cast<size_t>(5) % static_cast<size_t>(3));
            const bool v419 = (v418 == 0);
            bool v420;
            if (v419)
            {
                v420 = true;
            }
            else
            {
                v420 = false;
            }

            const bool v421 = (v420 == true);
            float v427;
            float v428;
            if (v421)
            {
                v427 = 0.0f;
                v428 = v413;
            }
            else
            {
                const bool v422 = (v418 == 1);
                bool v423;
                if (v422)
                {
                    v423 = true;
                }
                else
                {
                    v423 = false;
                }

                const bool v424 = (v423 == true);
                float v425;
                float v426;
                if (v424)
                {
                    v425 = v414;
                    v426 = v415;
                }
                else
                {
                    v425 = v416;
                    v426 = v417;
                }

                v427 = v425;
                v428 = v426;
            }

            const bool v429 = (input.m_settings.m_arps.m_value.m_input[5].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v432;
            if (v429)
            {
                v432 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v430 = (static_cast<std::int64_t>(8LL) < input.m_settings.m_arps.m_value.m_input[5].m_rhythmLength);
                std::int64_t v431;
                if (v430)
                {
                    v431 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v431 = input.m_settings.m_arps.m_value.m_input[5].m_rhythmLength;
                }

                v432 = v431;
            }

            const size_t v433 = static_cast<size_t>(v432);
            unsigned char v434{};
            for (std::size_t v435 = 0; v435 < 8; ++v435)
            {
                v434 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_arps.m_value.m_input[5].m_rhythm[v435]) << v435);
            }

            const double v436 = static_cast<double>(input.m_settings.m_arps.m_value.m_offset[5]);
            const double v437 = static_cast<double>(input.m_settings.m_arps.m_value.m_interval[5]);
            const double v438 = static_cast<double>(input.m_settings.m_arps.m_value.m_pageInterval[5]);
            const double v439 = static_cast<double>(v427);
            const double v440 = static_cast<double>(v428);
            const size_t v441 = (static_cast<size_t>(6) / static_cast<size_t>(3));
            const bool v442 = (v441 == 0);
            bool v443;
            if (v442)
            {
                v443 = true;
            }
            else
            {
                v443 = false;
            }

            const bool v444 = (v443 == true);
            float v453;
            float v454;
            float v455;
            float v456;
            float v457;
            if (v444)
            {
                v453 = v162;
                v454 = v164;
                v455 = v165;
                v456 = v167;
                v457 = v168;
            }
            else
            {
                const bool v445 = (v441 == 1);
                bool v446;
                if (v445)
                {
                    v446 = true;
                }
                else
                {
                    v446 = false;
                }

                const bool v447 = (v446 == true);
                float v448;
                float v449;
                float v450;
                float v451;
                float v452;
                if (v447)
                {
                    v448 = v178;
                    v449 = v180;
                    v450 = v181;
                    v451 = v183;
                    v452 = v184;
                }
                else
                {
                    v448 = v194;
                    v449 = v196;
                    v450 = v197;
                    v451 = v199;
                    v452 = v200;
                }

                v453 = v448;
                v454 = v449;
                v455 = v450;
                v456 = v451;
                v457 = v452;
            }

            const size_t v458 = (static_cast<size_t>(6) % static_cast<size_t>(3));
            const bool v459 = (v458 == 0);
            bool v460;
            if (v459)
            {
                v460 = true;
            }
            else
            {
                v460 = false;
            }

            const bool v461 = (v460 == true);
            float v467;
            float v468;
            if (v461)
            {
                v467 = 0.0f;
                v468 = v453;
            }
            else
            {
                const bool v462 = (v458 == 1);
                bool v463;
                if (v462)
                {
                    v463 = true;
                }
                else
                {
                    v463 = false;
                }

                const bool v464 = (v463 == true);
                float v465;
                float v466;
                if (v464)
                {
                    v465 = v454;
                    v466 = v455;
                }
                else
                {
                    v465 = v456;
                    v466 = v457;
                }

                v467 = v465;
                v468 = v466;
            }

            const bool v469 = (input.m_settings.m_arps.m_value.m_input[6].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v472;
            if (v469)
            {
                v472 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v470 = (static_cast<std::int64_t>(8LL) < input.m_settings.m_arps.m_value.m_input[6].m_rhythmLength);
                std::int64_t v471;
                if (v470)
                {
                    v471 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v471 = input.m_settings.m_arps.m_value.m_input[6].m_rhythmLength;
                }

                v472 = v471;
            }

            const size_t v473 = static_cast<size_t>(v472);
            unsigned char v474{};
            for (std::size_t v475 = 0; v475 < 8; ++v475)
            {
                v474 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_arps.m_value.m_input[6].m_rhythm[v475]) << v475);
            }

            const double v476 = static_cast<double>(input.m_settings.m_arps.m_value.m_offset[6]);
            const double v477 = static_cast<double>(input.m_settings.m_arps.m_value.m_interval[6]);
            const double v478 = static_cast<double>(input.m_settings.m_arps.m_value.m_pageInterval[6]);
            const double v479 = static_cast<double>(v467);
            const double v480 = static_cast<double>(v468);
            const size_t v481 = (static_cast<size_t>(7) / static_cast<size_t>(3));
            const bool v482 = (v481 == 0);
            bool v483;
            if (v482)
            {
                v483 = true;
            }
            else
            {
                v483 = false;
            }

            const bool v484 = (v483 == true);
            float v493;
            float v494;
            float v495;
            float v496;
            float v497;
            if (v484)
            {
                v493 = v162;
                v494 = v164;
                v495 = v165;
                v496 = v167;
                v497 = v168;
            }
            else
            {
                const bool v485 = (v481 == 1);
                bool v486;
                if (v485)
                {
                    v486 = true;
                }
                else
                {
                    v486 = false;
                }

                const bool v487 = (v486 == true);
                float v488;
                float v489;
                float v490;
                float v491;
                float v492;
                if (v487)
                {
                    v488 = v178;
                    v489 = v180;
                    v490 = v181;
                    v491 = v183;
                    v492 = v184;
                }
                else
                {
                    v488 = v194;
                    v489 = v196;
                    v490 = v197;
                    v491 = v199;
                    v492 = v200;
                }

                v493 = v488;
                v494 = v489;
                v495 = v490;
                v496 = v491;
                v497 = v492;
            }

            const size_t v498 = (static_cast<size_t>(7) % static_cast<size_t>(3));
            const bool v499 = (v498 == 0);
            bool v500;
            if (v499)
            {
                v500 = true;
            }
            else
            {
                v500 = false;
            }

            const bool v501 = (v500 == true);
            float v507;
            float v508;
            if (v501)
            {
                v507 = 0.0f;
                v508 = v493;
            }
            else
            {
                const bool v502 = (v498 == 1);
                bool v503;
                if (v502)
                {
                    v503 = true;
                }
                else
                {
                    v503 = false;
                }

                const bool v504 = (v503 == true);
                float v505;
                float v506;
                if (v504)
                {
                    v505 = v494;
                    v506 = v495;
                }
                else
                {
                    v505 = v496;
                    v506 = v497;
                }

                v507 = v505;
                v508 = v506;
            }

            const bool v509 = (input.m_settings.m_arps.m_value.m_input[7].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v512;
            if (v509)
            {
                v512 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v510 = (static_cast<std::int64_t>(8LL) < input.m_settings.m_arps.m_value.m_input[7].m_rhythmLength);
                std::int64_t v511;
                if (v510)
                {
                    v511 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v511 = input.m_settings.m_arps.m_value.m_input[7].m_rhythmLength;
                }

                v512 = v511;
            }

            const size_t v513 = static_cast<size_t>(v512);
            unsigned char v514{};
            for (std::size_t v515 = 0; v515 < 8; ++v515)
            {
                v514 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_arps.m_value.m_input[7].m_rhythm[v515]) << v515);
            }

            const double v516 = static_cast<double>(input.m_settings.m_arps.m_value.m_offset[7]);
            const double v517 = static_cast<double>(input.m_settings.m_arps.m_value.m_interval[7]);
            const double v518 = static_cast<double>(input.m_settings.m_arps.m_value.m_pageInterval[7]);
            const double v519 = static_cast<double>(v507);
            const double v520 = static_cast<double>(v508);
            const size_t v521 = (static_cast<size_t>(8) / static_cast<size_t>(3));
            const bool v522 = (v521 == 0);
            bool v523;
            if (v522)
            {
                v523 = true;
            }
            else
            {
                v523 = false;
            }

            const bool v524 = (v523 == true);
            float v533;
            float v534;
            float v535;
            float v536;
            float v537;
            if (v524)
            {
                v533 = v162;
                v534 = v164;
                v535 = v165;
                v536 = v167;
                v537 = v168;
            }
            else
            {
                const bool v525 = (v521 == 1);
                bool v526;
                if (v525)
                {
                    v526 = true;
                }
                else
                {
                    v526 = false;
                }

                const bool v527 = (v526 == true);
                float v528;
                float v529;
                float v530;
                float v531;
                float v532;
                if (v527)
                {
                    v528 = v178;
                    v529 = v180;
                    v530 = v181;
                    v531 = v183;
                    v532 = v184;
                }
                else
                {
                    v528 = v194;
                    v529 = v196;
                    v530 = v197;
                    v531 = v199;
                    v532 = v200;
                }

                v533 = v528;
                v534 = v529;
                v535 = v530;
                v536 = v531;
                v537 = v532;
            }

            const size_t v538 = (static_cast<size_t>(8) % static_cast<size_t>(3));
            const bool v539 = (v538 == 0);
            bool v540;
            if (v539)
            {
                v540 = true;
            }
            else
            {
                v540 = false;
            }

            const bool v541 = (v540 == true);
            float v547;
            float v548;
            if (v541)
            {
                v547 = 0.0f;
                v548 = v533;
            }
            else
            {
                const bool v542 = (v538 == 1);
                bool v543;
                if (v542)
                {
                    v543 = true;
                }
                else
                {
                    v543 = false;
                }

                const bool v544 = (v543 == true);
                float v545;
                float v546;
                if (v544)
                {
                    v545 = v534;
                    v546 = v535;
                }
                else
                {
                    v545 = v536;
                    v546 = v537;
                }

                v547 = v545;
                v548 = v546;
            }

            const bool v549 = (input.m_settings.m_arps.m_value.m_input[8].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v552;
            if (v549)
            {
                v552 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v550 = (static_cast<std::int64_t>(8LL) < input.m_settings.m_arps.m_value.m_input[8].m_rhythmLength);
                std::int64_t v551;
                if (v550)
                {
                    v551 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v551 = input.m_settings.m_arps.m_value.m_input[8].m_rhythmLength;
                }

                v552 = v551;
            }

            const size_t v553 = static_cast<size_t>(v552);
            unsigned char v554{};
            for (std::size_t v555 = 0; v555 < 8; ++v555)
            {
                v554 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_arps.m_value.m_input[8].m_rhythm[v555]) << v555);
            }

            const double v556 = static_cast<double>(input.m_settings.m_arps.m_value.m_offset[8]);
            const double v557 = static_cast<double>(input.m_settings.m_arps.m_value.m_interval[8]);
            const double v558 = static_cast<double>(input.m_settings.m_arps.m_value.m_pageInterval[8]);
            const double v559 = static_cast<double>(v547);
            const double v560 = static_cast<double>(v548);
            const bool v561 = (static_cast<std::int64_t>(0LL) <= input.m_settings.m_arps.m_value.m_clockSelect[0]);
            bool v562;
            if (v561)
            {
                v562 = true;
            }
            else
            {
                v562 = false;
            }

            bool v568;
            size_t v569;
            if (v562)
            {
                const bool v563 = (input.m_settings.m_arps.m_value.m_clockSelect[0] < static_cast<std::int64_t>(6LL));
                bool v564;
                if (v563)
                {
                    v564 = true;
                }
                else
                {
                    v564 = false;
                }

                bool v566;
                size_t v567;
                if (v564)
                {
                    const size_t v565 = static_cast<size_t>(input.m_settings.m_arps.m_value.m_clockSelect[0]);
                    v566 = true;
                    v567 = v565;
                }
                else
                {
                    v566 = false;
                    v567 = size_t{};
                }

                v568 = v566;
                v569 = v567;
            }
            else
            {
                v568 = false;
                v569 = size_t{};
            }

            const bool v570 = (static_cast<std::int64_t>(0LL) <= input.m_settings.m_arps.m_value.m_clockSelect[1]);
            bool v571;
            if (v570)
            {
                v571 = true;
            }
            else
            {
                v571 = false;
            }

            bool v577;
            size_t v578;
            if (v571)
            {
                const bool v572 = (input.m_settings.m_arps.m_value.m_clockSelect[1] < static_cast<std::int64_t>(6LL));
                bool v573;
                if (v572)
                {
                    v573 = true;
                }
                else
                {
                    v573 = false;
                }

                bool v575;
                size_t v576;
                if (v573)
                {
                    const size_t v574 = static_cast<size_t>(input.m_settings.m_arps.m_value.m_clockSelect[1]);
                    v575 = true;
                    v576 = v574;
                }
                else
                {
                    v575 = false;
                    v576 = size_t{};
                }

                v577 = v575;
                v578 = v576;
            }
            else
            {
                v577 = false;
                v578 = size_t{};
            }

            const bool v579 = (static_cast<std::int64_t>(0LL) <= input.m_settings.m_arps.m_value.m_clockSelect[2]);
            bool v580;
            if (v579)
            {
                v580 = true;
            }
            else
            {
                v580 = false;
            }

            bool v586;
            size_t v587;
            if (v580)
            {
                const bool v581 = (input.m_settings.m_arps.m_value.m_clockSelect[2] < static_cast<std::int64_t>(6LL));
                bool v582;
                if (v581)
                {
                    v582 = true;
                }
                else
                {
                    v582 = false;
                }

                bool v584;
                size_t v585;
                if (v582)
                {
                    const size_t v583 = static_cast<size_t>(input.m_settings.m_arps.m_value.m_clockSelect[2]);
                    v584 = true;
                    v585 = v583;
                }
                else
                {
                    v584 = false;
                    v585 = size_t{};
                }

                v586 = v584;
                v587 = v585;
            }
            else
            {
                v586 = false;
                v587 = size_t{};
            }

            const bool v588 = (static_cast<std::int64_t>(0LL) <= input.m_settings.m_arps.m_value.m_resetSelect[0]);
            bool v589;
            if (v588)
            {
                v589 = true;
            }
            else
            {
                v589 = false;
            }

            bool v595;
            size_t v596;
            if (v589)
            {
                const bool v590 = (input.m_settings.m_arps.m_value.m_resetSelect[0] < static_cast<std::int64_t>(6LL));
                bool v591;
                if (v590)
                {
                    v591 = true;
                }
                else
                {
                    v591 = false;
                }

                bool v593;
                size_t v594;
                if (v591)
                {
                    const size_t v592 = static_cast<size_t>(input.m_settings.m_arps.m_value.m_resetSelect[0]);
                    v593 = true;
                    v594 = v592;
                }
                else
                {
                    v593 = false;
                    v594 = size_t{};
                }

                v595 = v593;
                v596 = v594;
            }
            else
            {
                v595 = false;
                v596 = size_t{};
            }

            const bool v597 = (static_cast<std::int64_t>(0LL) <= input.m_settings.m_arps.m_value.m_resetSelect[1]);
            bool v598;
            if (v597)
            {
                v598 = true;
            }
            else
            {
                v598 = false;
            }

            bool v604;
            size_t v605;
            if (v598)
            {
                const bool v599 = (input.m_settings.m_arps.m_value.m_resetSelect[1] < static_cast<std::int64_t>(6LL));
                bool v600;
                if (v599)
                {
                    v600 = true;
                }
                else
                {
                    v600 = false;
                }

                bool v602;
                size_t v603;
                if (v600)
                {
                    const size_t v601 = static_cast<size_t>(input.m_settings.m_arps.m_value.m_resetSelect[1]);
                    v602 = true;
                    v603 = v601;
                }
                else
                {
                    v602 = false;
                    v603 = size_t{};
                }

                v604 = v602;
                v605 = v603;
            }
            else
            {
                v604 = false;
                v605 = size_t{};
            }

            const bool v606 = (static_cast<std::int64_t>(0LL) <= input.m_settings.m_arps.m_value.m_resetSelect[2]);
            bool v607;
            if (v606)
            {
                v607 = true;
            }
            else
            {
                v607 = false;
            }

            bool v613;
            size_t v614;
            if (v607)
            {
                const bool v608 = (input.m_settings.m_arps.m_value.m_resetSelect[2] < static_cast<std::int64_t>(6LL));
                bool v609;
                if (v608)
                {
                    v609 = true;
                }
                else
                {
                    v609 = false;
                }

                bool v611;
                size_t v612;
                if (v609)
                {
                    const size_t v610 = static_cast<size_t>(input.m_settings.m_arps.m_value.m_resetSelect[2]);
                    v611 = true;
                    v612 = v610;
                }
                else
                {
                    v611 = false;
                    v612 = size_t{};
                }

                v613 = v611;
                v614 = v612;
            }
            else
            {
                v613 = false;
                v614 = size_t{};
            }

            unsigned char v615{};
            for (std::size_t v616 = 0; v616 < 3; ++v616)
            {
                v615 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_routing.m_value.m_trigOnPitchChanged[v616]) << v616);
            }

            unsigned char v617{};
            for (std::size_t v618 = 0; v618 < 3; ++v618)
            {
                v617 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_routing.m_value.m_trigOnSubTrigger[v618]) << v618);
            }

            unsigned short v619{};
            for (std::size_t v620 = 0; v620 < 9; ++v620)
            {
                v619 |= static_cast<unsigned short>(static_cast<unsigned long long>(input.m_settings.m_routing.m_value.m_mute[v620]) << v620);
            }

            const size_t v621 = (static_cast<size_t>(0) * static_cast<size_t>(3));
            const std::int64_t v622 = static_cast<std::int64_t>(v621);
            const std::int64_t v623 = (static_cast<std::int64_t>(input.m_settings.m_routing.m_value.m_unisonMaster[0]) - static_cast<std::int64_t>(v622));
            const bool v624 = (static_cast<std::int64_t>(0LL) <= v623);
            bool v625;
            if (v624)
            {
                v625 = true;
            }
            else
            {
                v625 = false;
            }

            bool v631;
            size_t v632;
            if (v625)
            {
                const bool v626 = (v623 < static_cast<std::int64_t>(3LL));
                bool v627;
                if (v626)
                {
                    v627 = true;
                }
                else
                {
                    v627 = false;
                }

                bool v629;
                size_t v630;
                if (v627)
                {
                    const size_t v628 = static_cast<size_t>(v623);
                    v629 = true;
                    v630 = v628;
                }
                else
                {
                    v629 = false;
                    v630 = size_t{};
                }

                v631 = v629;
                v632 = v630;
            }
            else
            {
                v631 = false;
                v632 = size_t{};
            }

            const size_t v633 = (static_cast<size_t>(1) * static_cast<size_t>(3));
            const std::int64_t v634 = static_cast<std::int64_t>(v633);
            const std::int64_t v635 = (static_cast<std::int64_t>(input.m_settings.m_routing.m_value.m_unisonMaster[1]) - static_cast<std::int64_t>(v634));
            const bool v636 = (static_cast<std::int64_t>(0LL) <= v635);
            bool v637;
            if (v636)
            {
                v637 = true;
            }
            else
            {
                v637 = false;
            }

            bool v643;
            size_t v644;
            if (v637)
            {
                const bool v638 = (v635 < static_cast<std::int64_t>(3LL));
                bool v639;
                if (v638)
                {
                    v639 = true;
                }
                else
                {
                    v639 = false;
                }

                bool v641;
                size_t v642;
                if (v639)
                {
                    const size_t v640 = static_cast<size_t>(v635);
                    v641 = true;
                    v642 = v640;
                }
                else
                {
                    v641 = false;
                    v642 = size_t{};
                }

                v643 = v641;
                v644 = v642;
            }
            else
            {
                v643 = false;
                v644 = size_t{};
            }

            const size_t v645 = (static_cast<size_t>(2) * static_cast<size_t>(3));
            const std::int64_t v646 = static_cast<std::int64_t>(v645);
            const std::int64_t v647 = (static_cast<std::int64_t>(input.m_settings.m_routing.m_value.m_unisonMaster[2]) - static_cast<std::int64_t>(v646));
            const bool v648 = (static_cast<std::int64_t>(0LL) <= v647);
            bool v649;
            if (v648)
            {
                v649 = true;
            }
            else
            {
                v649 = false;
            }

            bool v655;
            size_t v656;
            if (v649)
            {
                const bool v650 = (v647 < static_cast<std::int64_t>(3LL));
                bool v651;
                if (v650)
                {
                    v651 = true;
                }
                else
                {
                    v651 = false;
                }

                bool v653;
                size_t v654;
                if (v651)
                {
                    const size_t v652 = static_cast<size_t>(v647);
                    v653 = true;
                    v654 = v652;
                }
                else
                {
                    v653 = false;
                    v654 = size_t{};
                }

                v655 = v653;
                v656 = v654;
            }
            else
            {
                v655 = false;
                v656 = size_t{};
            }

            unsigned char v657{};
            for (std::size_t v658 = 0; v658 < 3; ++v658)
            {
                v657 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_routing.m_value.m_interrupt[0][v658]) << v658);
            }

            unsigned char v659{};
            for (std::size_t v660 = 0; v660 < 3; ++v660)
            {
                v659 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_routing.m_value.m_interrupt[1][v660]) << v660);
            }

            unsigned char v661{};
            for (std::size_t v662 = 0; v662 < 3; ++v662)
            {
                v661 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_settings.m_routing.m_value.m_interrupt[2][v662]) << v662);
            }

            const size_t v663 = (static_cast<size_t>(0) / static_cast<size_t>(3));
            const size_t v664 = (static_cast<size_t>(0) % static_cast<size_t>(3));
            const size_t v665 = static_cast<size_t>(input.m_settings.m_octaves.m_value.m_spread[v663]);
            const size_t v666 = (static_cast<size_t>(v665) + static_cast<size_t>(v664));
            const bool v667 = (v665 == 3);
            bool v668;
            if (v667)
            {
                v668 = true;
            }
            else
            {
                v668 = false;
            }

            const bool v669 = (v668 == true);
            size_t v671;
            if (v669)
            {
                v671 = v664;
            }
            else
            {
                const size_t v670 = (static_cast<size_t>(v666) / static_cast<size_t>(3));
                v671 = v670;
            }

            const std::int64_t v672 = static_cast<std::int64_t>(v671);
            const size_t v673 = (static_cast<size_t>(0) / static_cast<size_t>(3));
            const std::int64_t v674 = (static_cast<std::int64_t>(input.m_settings.m_octaves.m_value.m_octave[v673]) + static_cast<std::int64_t>(v672));
            const size_t v675 = (static_cast<size_t>(1) / static_cast<size_t>(3));
            const size_t v676 = (static_cast<size_t>(1) % static_cast<size_t>(3));
            const size_t v677 = static_cast<size_t>(input.m_settings.m_octaves.m_value.m_spread[v675]);
            const size_t v678 = (static_cast<size_t>(v677) + static_cast<size_t>(v676));
            const bool v679 = (v677 == 3);
            bool v680;
            if (v679)
            {
                v680 = true;
            }
            else
            {
                v680 = false;
            }

            const bool v681 = (v680 == true);
            size_t v683;
            if (v681)
            {
                v683 = v676;
            }
            else
            {
                const size_t v682 = (static_cast<size_t>(v678) / static_cast<size_t>(3));
                v683 = v682;
            }

            const std::int64_t v684 = static_cast<std::int64_t>(v683);
            const size_t v685 = (static_cast<size_t>(1) / static_cast<size_t>(3));
            const std::int64_t v686 = (static_cast<std::int64_t>(input.m_settings.m_octaves.m_value.m_octave[v685]) + static_cast<std::int64_t>(v684));
            const size_t v687 = (static_cast<size_t>(2) / static_cast<size_t>(3));
            const size_t v688 = (static_cast<size_t>(2) % static_cast<size_t>(3));
            const size_t v689 = static_cast<size_t>(input.m_settings.m_octaves.m_value.m_spread[v687]);
            const size_t v690 = (static_cast<size_t>(v689) + static_cast<size_t>(v688));
            const bool v691 = (v689 == 3);
            bool v692;
            if (v691)
            {
                v692 = true;
            }
            else
            {
                v692 = false;
            }

            const bool v693 = (v692 == true);
            size_t v695;
            if (v693)
            {
                v695 = v688;
            }
            else
            {
                const size_t v694 = (static_cast<size_t>(v690) / static_cast<size_t>(3));
                v695 = v694;
            }

            const std::int64_t v696 = static_cast<std::int64_t>(v695);
            const size_t v697 = (static_cast<size_t>(2) / static_cast<size_t>(3));
            const std::int64_t v698 = (static_cast<std::int64_t>(input.m_settings.m_octaves.m_value.m_octave[v697]) + static_cast<std::int64_t>(v696));
            const size_t v699 = (static_cast<size_t>(3) / static_cast<size_t>(3));
            const size_t v700 = (static_cast<size_t>(3) % static_cast<size_t>(3));
            const size_t v701 = static_cast<size_t>(input.m_settings.m_octaves.m_value.m_spread[v699]);
            const size_t v702 = (static_cast<size_t>(v701) + static_cast<size_t>(v700));
            const bool v703 = (v701 == 3);
            bool v704;
            if (v703)
            {
                v704 = true;
            }
            else
            {
                v704 = false;
            }

            const bool v705 = (v704 == true);
            size_t v707;
            if (v705)
            {
                v707 = v700;
            }
            else
            {
                const size_t v706 = (static_cast<size_t>(v702) / static_cast<size_t>(3));
                v707 = v706;
            }

            const std::int64_t v708 = static_cast<std::int64_t>(v707);
            const size_t v709 = (static_cast<size_t>(3) / static_cast<size_t>(3));
            const std::int64_t v710 = (static_cast<std::int64_t>(input.m_settings.m_octaves.m_value.m_octave[v709]) + static_cast<std::int64_t>(v708));
            const size_t v711 = (static_cast<size_t>(4) / static_cast<size_t>(3));
            const size_t v712 = (static_cast<size_t>(4) % static_cast<size_t>(3));
            const size_t v713 = static_cast<size_t>(input.m_settings.m_octaves.m_value.m_spread[v711]);
            const size_t v714 = (static_cast<size_t>(v713) + static_cast<size_t>(v712));
            const bool v715 = (v713 == 3);
            bool v716;
            if (v715)
            {
                v716 = true;
            }
            else
            {
                v716 = false;
            }

            const bool v717 = (v716 == true);
            size_t v719;
            if (v717)
            {
                v719 = v712;
            }
            else
            {
                const size_t v718 = (static_cast<size_t>(v714) / static_cast<size_t>(3));
                v719 = v718;
            }

            const std::int64_t v720 = static_cast<std::int64_t>(v719);
            const size_t v721 = (static_cast<size_t>(4) / static_cast<size_t>(3));
            const std::int64_t v722 = (static_cast<std::int64_t>(input.m_settings.m_octaves.m_value.m_octave[v721]) + static_cast<std::int64_t>(v720));
            const size_t v723 = (static_cast<size_t>(5) / static_cast<size_t>(3));
            const size_t v724 = (static_cast<size_t>(5) % static_cast<size_t>(3));
            const size_t v725 = static_cast<size_t>(input.m_settings.m_octaves.m_value.m_spread[v723]);
            const size_t v726 = (static_cast<size_t>(v725) + static_cast<size_t>(v724));
            const bool v727 = (v725 == 3);
            bool v728;
            if (v727)
            {
                v728 = true;
            }
            else
            {
                v728 = false;
            }

            const bool v729 = (v728 == true);
            size_t v731;
            if (v729)
            {
                v731 = v724;
            }
            else
            {
                const size_t v730 = (static_cast<size_t>(v726) / static_cast<size_t>(3));
                v731 = v730;
            }

            const std::int64_t v732 = static_cast<std::int64_t>(v731);
            const size_t v733 = (static_cast<size_t>(5) / static_cast<size_t>(3));
            const std::int64_t v734 = (static_cast<std::int64_t>(input.m_settings.m_octaves.m_value.m_octave[v733]) + static_cast<std::int64_t>(v732));
            const size_t v735 = (static_cast<size_t>(6) / static_cast<size_t>(3));
            const size_t v736 = (static_cast<size_t>(6) % static_cast<size_t>(3));
            const size_t v737 = static_cast<size_t>(input.m_settings.m_octaves.m_value.m_spread[v735]);
            const size_t v738 = (static_cast<size_t>(v737) + static_cast<size_t>(v736));
            const bool v739 = (v737 == 3);
            bool v740;
            if (v739)
            {
                v740 = true;
            }
            else
            {
                v740 = false;
            }

            const bool v741 = (v740 == true);
            size_t v743;
            if (v741)
            {
                v743 = v736;
            }
            else
            {
                const size_t v742 = (static_cast<size_t>(v738) / static_cast<size_t>(3));
                v743 = v742;
            }

            const std::int64_t v744 = static_cast<std::int64_t>(v743);
            const size_t v745 = (static_cast<size_t>(6) / static_cast<size_t>(3));
            const std::int64_t v746 = (static_cast<std::int64_t>(input.m_settings.m_octaves.m_value.m_octave[v745]) + static_cast<std::int64_t>(v744));
            const size_t v747 = (static_cast<size_t>(7) / static_cast<size_t>(3));
            const size_t v748 = (static_cast<size_t>(7) % static_cast<size_t>(3));
            const size_t v749 = static_cast<size_t>(input.m_settings.m_octaves.m_value.m_spread[v747]);
            const size_t v750 = (static_cast<size_t>(v749) + static_cast<size_t>(v748));
            const bool v751 = (v749 == 3);
            bool v752;
            if (v751)
            {
                v752 = true;
            }
            else
            {
                v752 = false;
            }

            const bool v753 = (v752 == true);
            size_t v755;
            if (v753)
            {
                v755 = v748;
            }
            else
            {
                const size_t v754 = (static_cast<size_t>(v750) / static_cast<size_t>(3));
                v755 = v754;
            }

            const std::int64_t v756 = static_cast<std::int64_t>(v755);
            const size_t v757 = (static_cast<size_t>(7) / static_cast<size_t>(3));
            const std::int64_t v758 = (static_cast<std::int64_t>(input.m_settings.m_octaves.m_value.m_octave[v757]) + static_cast<std::int64_t>(v756));
            const size_t v759 = (static_cast<size_t>(8) / static_cast<size_t>(3));
            const size_t v760 = (static_cast<size_t>(8) % static_cast<size_t>(3));
            const size_t v761 = static_cast<size_t>(input.m_settings.m_octaves.m_value.m_spread[v759]);
            const size_t v762 = (static_cast<size_t>(v761) + static_cast<size_t>(v760));
            const bool v763 = (v761 == 3);
            bool v764;
            if (v763)
            {
                v764 = true;
            }
            else
            {
                v764 = false;
            }

            const bool v765 = (v764 == true);
            size_t v767;
            if (v765)
            {
                v767 = v760;
            }
            else
            {
                const size_t v766 = (static_cast<size_t>(v762) / static_cast<size_t>(3));
                v767 = v766;
            }

            const std::int64_t v768 = static_cast<std::int64_t>(v767);
            const size_t v769 = (static_cast<size_t>(8) / static_cast<size_t>(3));
            const std::int64_t v770 = (static_cast<std::int64_t>(input.m_settings.m_octaves.m_value.m_octave[v769]) + static_cast<std::int64_t>(v768));
            NonagonSequencerStep::Input v771;
            v771.m_clock.m_sample.m_unmodulatedPhase = v4;
            v771.m_clock.m_sample.m_modulatedPhase = v5;
            v771.m_clock.m_sample.m_modulatedPhaseIncrement = v6;
            v771.m_clock.m_sample.m_turnaroundPhase.m_present = v7;
            v771.m_clock.m_sample.m_turnaroundPhase.m_value = v8;
            v771.m_clock.m_sample.m_unmodulatedGlobalTickPosition = v9;
            v771.m_clock.m_sample.m_modulatedGlobalTickPosition = v10;
            v771.m_clock.m_sample.m_previousModulatedGlobalTickPosition = v11;
            v771.m_clock.m_sample.m_loops = v12;
            v771.m_clock.m_sample.m_running = v13;
            v771.m_clock.m_sample.m_anyChange = v14;
            v771.m_clock.m_sample.m_started = v15;
            v771.m_clock.m_sample.m_rebased = v16;
            v771.m_clock.m_nominalIncrement = v55;
            v771.m_settings.m_matrix.m_operations[0].m_inputs[0] = v65;
            v771.m_settings.m_matrix.m_operations[0].m_inputs[1] = v66;
            v771.m_settings.m_matrix.m_operations[0].m_inputs[2] = v67;
            v771.m_settings.m_matrix.m_operations[0].m_inputs[3] = v68;
            v771.m_settings.m_matrix.m_operations[0].m_inputs[4] = v69;
            v771.m_settings.m_matrix.m_operations[0].m_inputs[5] = v70;
            v771.m_settings.m_matrix.m_operations[0].m_rhs = v71;
            v771.m_settings.m_matrix.m_operations[0].m_target = v64;
            v771.m_settings.m_matrix.m_operations[1].m_inputs[0] = v75;
            v771.m_settings.m_matrix.m_operations[1].m_inputs[1] = v76;
            v771.m_settings.m_matrix.m_operations[1].m_inputs[2] = v77;
            v771.m_settings.m_matrix.m_operations[1].m_inputs[3] = v78;
            v771.m_settings.m_matrix.m_operations[1].m_inputs[4] = v79;
            v771.m_settings.m_matrix.m_operations[1].m_inputs[5] = v80;
            v771.m_settings.m_matrix.m_operations[1].m_rhs = v81;
            v771.m_settings.m_matrix.m_operations[1].m_target = v74;
            v771.m_settings.m_matrix.m_operations[2].m_inputs[0] = v85;
            v771.m_settings.m_matrix.m_operations[2].m_inputs[1] = v86;
            v771.m_settings.m_matrix.m_operations[2].m_inputs[2] = v87;
            v771.m_settings.m_matrix.m_operations[2].m_inputs[3] = v88;
            v771.m_settings.m_matrix.m_operations[2].m_inputs[4] = v89;
            v771.m_settings.m_matrix.m_operations[2].m_inputs[5] = v90;
            v771.m_settings.m_matrix.m_operations[2].m_rhs = v91;
            v771.m_settings.m_matrix.m_operations[2].m_target = v84;
            v771.m_settings.m_matrix.m_operations[3].m_inputs[0] = v95;
            v771.m_settings.m_matrix.m_operations[3].m_inputs[1] = v96;
            v771.m_settings.m_matrix.m_operations[3].m_inputs[2] = v97;
            v771.m_settings.m_matrix.m_operations[3].m_inputs[3] = v98;
            v771.m_settings.m_matrix.m_operations[3].m_inputs[4] = v99;
            v771.m_settings.m_matrix.m_operations[3].m_inputs[5] = v100;
            v771.m_settings.m_matrix.m_operations[3].m_rhs = v101;
            v771.m_settings.m_matrix.m_operations[3].m_target = v94;
            v771.m_settings.m_matrix.m_operations[4].m_inputs[0] = v105;
            v771.m_settings.m_matrix.m_operations[4].m_inputs[1] = v106;
            v771.m_settings.m_matrix.m_operations[4].m_inputs[2] = v107;
            v771.m_settings.m_matrix.m_operations[4].m_inputs[3] = v108;
            v771.m_settings.m_matrix.m_operations[4].m_inputs[4] = v109;
            v771.m_settings.m_matrix.m_operations[4].m_inputs[5] = v110;
            v771.m_settings.m_matrix.m_operations[4].m_rhs = v111;
            v771.m_settings.m_matrix.m_operations[4].m_target = v104;
            v771.m_settings.m_matrix.m_operations[5].m_inputs[0] = v115;
            v771.m_settings.m_matrix.m_operations[5].m_inputs[1] = v116;
            v771.m_settings.m_matrix.m_operations[5].m_inputs[2] = v117;
            v771.m_settings.m_matrix.m_operations[5].m_inputs[3] = v118;
            v771.m_settings.m_matrix.m_operations[5].m_inputs[4] = v119;
            v771.m_settings.m_matrix.m_operations[5].m_inputs[5] = v120;
            v771.m_settings.m_matrix.m_operations[5].m_rhs = v121;
            v771.m_settings.m_matrix.m_operations[5].m_target = v114;
            v771.m_settings.m_matrix.m_intervals[0] = v123;
            v771.m_settings.m_matrix.m_intervals[1] = v124;
            v771.m_settings.m_matrix.m_intervals[2] = v125;
            v771.m_settings.m_matrix.m_laneChooser[0].m_lens = v132;
            v771.m_settings.m_matrix.m_laneChooser[0].m_baseStrategy = v133;
            v771.m_settings.m_matrix.m_laneChooser[0].m_strategy = v134;
            v771.m_settings.m_matrix.m_laneChooser[1].m_lens = v141;
            v771.m_settings.m_matrix.m_laneChooser[1].m_baseStrategy = v142;
            v771.m_settings.m_matrix.m_laneChooser[1].m_strategy = v143;
            v771.m_settings.m_matrix.m_laneChooser[2].m_lens = v150;
            v771.m_settings.m_matrix.m_laneChooser[2].m_baseStrategy = v151;
            v771.m_settings.m_matrix.m_laneChooser[2].m_strategy = v152;
            v771.m_settings.m_arp.m_settings[0].m_offset = v236;
            v771.m_settings.m_arp.m_settings[0].m_interval = v237;
            v771.m_settings.m_arp.m_settings[0].m_pageInterval = v238;
            v771.m_settings.m_arp.m_settings[0].m_min = v239;
            v771.m_settings.m_arp.m_settings[0].m_max = v240;
            v771.m_settings.m_arp.m_settings[0].m_invert = input.m_settings.m_arps.m_value.m_invert[0];
            v771.m_settings.m_arp.m_settings[0].m_retro = input.m_settings.m_arps.m_value.m_retro[0];
            v771.m_settings.m_arp.m_settings[0].m_cycle = input.m_settings.m_arps.m_value.m_cycle[0];
            v771.m_settings.m_arp.m_settings[0].m_rhythm.m_size = v233;
            v771.m_settings.m_arp.m_settings[0].m_rhythm.m_gate = v234;
            v771.m_settings.m_arp.m_settings[1].m_offset = v276;
            v771.m_settings.m_arp.m_settings[1].m_interval = v277;
            v771.m_settings.m_arp.m_settings[1].m_pageInterval = v278;
            v771.m_settings.m_arp.m_settings[1].m_min = v279;
            v771.m_settings.m_arp.m_settings[1].m_max = v280;
            v771.m_settings.m_arp.m_settings[1].m_invert = input.m_settings.m_arps.m_value.m_invert[1];
            v771.m_settings.m_arp.m_settings[1].m_retro = input.m_settings.m_arps.m_value.m_retro[1];
            v771.m_settings.m_arp.m_settings[1].m_cycle = input.m_settings.m_arps.m_value.m_cycle[1];
            v771.m_settings.m_arp.m_settings[1].m_rhythm.m_size = v273;
            v771.m_settings.m_arp.m_settings[1].m_rhythm.m_gate = v274;
            v771.m_settings.m_arp.m_settings[2].m_offset = v316;
            v771.m_settings.m_arp.m_settings[2].m_interval = v317;
            v771.m_settings.m_arp.m_settings[2].m_pageInterval = v318;
            v771.m_settings.m_arp.m_settings[2].m_min = v319;
            v771.m_settings.m_arp.m_settings[2].m_max = v320;
            v771.m_settings.m_arp.m_settings[2].m_invert = input.m_settings.m_arps.m_value.m_invert[2];
            v771.m_settings.m_arp.m_settings[2].m_retro = input.m_settings.m_arps.m_value.m_retro[2];
            v771.m_settings.m_arp.m_settings[2].m_cycle = input.m_settings.m_arps.m_value.m_cycle[2];
            v771.m_settings.m_arp.m_settings[2].m_rhythm.m_size = v313;
            v771.m_settings.m_arp.m_settings[2].m_rhythm.m_gate = v314;
            v771.m_settings.m_arp.m_settings[3].m_offset = v356;
            v771.m_settings.m_arp.m_settings[3].m_interval = v357;
            v771.m_settings.m_arp.m_settings[3].m_pageInterval = v358;
            v771.m_settings.m_arp.m_settings[3].m_min = v359;
            v771.m_settings.m_arp.m_settings[3].m_max = v360;
            v771.m_settings.m_arp.m_settings[3].m_invert = input.m_settings.m_arps.m_value.m_invert[3];
            v771.m_settings.m_arp.m_settings[3].m_retro = input.m_settings.m_arps.m_value.m_retro[3];
            v771.m_settings.m_arp.m_settings[3].m_cycle = input.m_settings.m_arps.m_value.m_cycle[3];
            v771.m_settings.m_arp.m_settings[3].m_rhythm.m_size = v353;
            v771.m_settings.m_arp.m_settings[3].m_rhythm.m_gate = v354;
            v771.m_settings.m_arp.m_settings[4].m_offset = v396;
            v771.m_settings.m_arp.m_settings[4].m_interval = v397;
            v771.m_settings.m_arp.m_settings[4].m_pageInterval = v398;
            v771.m_settings.m_arp.m_settings[4].m_min = v399;
            v771.m_settings.m_arp.m_settings[4].m_max = v400;
            v771.m_settings.m_arp.m_settings[4].m_invert = input.m_settings.m_arps.m_value.m_invert[4];
            v771.m_settings.m_arp.m_settings[4].m_retro = input.m_settings.m_arps.m_value.m_retro[4];
            v771.m_settings.m_arp.m_settings[4].m_cycle = input.m_settings.m_arps.m_value.m_cycle[4];
            v771.m_settings.m_arp.m_settings[4].m_rhythm.m_size = v393;
            v771.m_settings.m_arp.m_settings[4].m_rhythm.m_gate = v394;
            v771.m_settings.m_arp.m_settings[5].m_offset = v436;
            v771.m_settings.m_arp.m_settings[5].m_interval = v437;
            v771.m_settings.m_arp.m_settings[5].m_pageInterval = v438;
            v771.m_settings.m_arp.m_settings[5].m_min = v439;
            v771.m_settings.m_arp.m_settings[5].m_max = v440;
            v771.m_settings.m_arp.m_settings[5].m_invert = input.m_settings.m_arps.m_value.m_invert[5];
            v771.m_settings.m_arp.m_settings[5].m_retro = input.m_settings.m_arps.m_value.m_retro[5];
            v771.m_settings.m_arp.m_settings[5].m_cycle = input.m_settings.m_arps.m_value.m_cycle[5];
            v771.m_settings.m_arp.m_settings[5].m_rhythm.m_size = v433;
            v771.m_settings.m_arp.m_settings[5].m_rhythm.m_gate = v434;
            v771.m_settings.m_arp.m_settings[6].m_offset = v476;
            v771.m_settings.m_arp.m_settings[6].m_interval = v477;
            v771.m_settings.m_arp.m_settings[6].m_pageInterval = v478;
            v771.m_settings.m_arp.m_settings[6].m_min = v479;
            v771.m_settings.m_arp.m_settings[6].m_max = v480;
            v771.m_settings.m_arp.m_settings[6].m_invert = input.m_settings.m_arps.m_value.m_invert[6];
            v771.m_settings.m_arp.m_settings[6].m_retro = input.m_settings.m_arps.m_value.m_retro[6];
            v771.m_settings.m_arp.m_settings[6].m_cycle = input.m_settings.m_arps.m_value.m_cycle[6];
            v771.m_settings.m_arp.m_settings[6].m_rhythm.m_size = v473;
            v771.m_settings.m_arp.m_settings[6].m_rhythm.m_gate = v474;
            v771.m_settings.m_arp.m_settings[7].m_offset = v516;
            v771.m_settings.m_arp.m_settings[7].m_interval = v517;
            v771.m_settings.m_arp.m_settings[7].m_pageInterval = v518;
            v771.m_settings.m_arp.m_settings[7].m_min = v519;
            v771.m_settings.m_arp.m_settings[7].m_max = v520;
            v771.m_settings.m_arp.m_settings[7].m_invert = input.m_settings.m_arps.m_value.m_invert[7];
            v771.m_settings.m_arp.m_settings[7].m_retro = input.m_settings.m_arps.m_value.m_retro[7];
            v771.m_settings.m_arp.m_settings[7].m_cycle = input.m_settings.m_arps.m_value.m_cycle[7];
            v771.m_settings.m_arp.m_settings[7].m_rhythm.m_size = v513;
            v771.m_settings.m_arp.m_settings[7].m_rhythm.m_gate = v514;
            v771.m_settings.m_arp.m_settings[8].m_offset = v556;
            v771.m_settings.m_arp.m_settings[8].m_interval = v557;
            v771.m_settings.m_arp.m_settings[8].m_pageInterval = v558;
            v771.m_settings.m_arp.m_settings[8].m_min = v559;
            v771.m_settings.m_arp.m_settings[8].m_max = v560;
            v771.m_settings.m_arp.m_settings[8].m_invert = input.m_settings.m_arps.m_value.m_invert[8];
            v771.m_settings.m_arp.m_settings[8].m_retro = input.m_settings.m_arps.m_value.m_retro[8];
            v771.m_settings.m_arp.m_settings[8].m_cycle = input.m_settings.m_arps.m_value.m_cycle[8];
            v771.m_settings.m_arp.m_settings[8].m_rhythm.m_size = v553;
            v771.m_settings.m_arp.m_settings[8].m_rhythm.m_gate = v554;
            v771.m_settings.m_arp.m_clock[0].m_present = v568;
            v771.m_settings.m_arp.m_clock[0].m_value = v569;
            v771.m_settings.m_arp.m_clock[1].m_present = v577;
            v771.m_settings.m_arp.m_clock[1].m_value = v578;
            v771.m_settings.m_arp.m_clock[2].m_present = v586;
            v771.m_settings.m_arp.m_clock[2].m_value = v587;
            v771.m_settings.m_arp.m_reset[0].m_present = v595;
            v771.m_settings.m_arp.m_reset[0].m_value = v596;
            v771.m_settings.m_arp.m_reset[1].m_present = v604;
            v771.m_settings.m_arp.m_reset[1].m_value = v605;
            v771.m_settings.m_arp.m_reset[2].m_present = v613;
            v771.m_settings.m_arp.m_reset[2].m_value = v614;
            v771.m_settings.m_routing.m_onPitchChange = v615;
            v771.m_settings.m_routing.m_onSubTrigger = v617;
            v771.m_settings.m_routing.m_muted = v619;
            v771.m_settings.m_routing.m_unisonMaster[0].m_present = v631;
            v771.m_settings.m_routing.m_unisonMaster[0].m_value = v632;
            v771.m_settings.m_routing.m_unisonMaster[1].m_present = v643;
            v771.m_settings.m_routing.m_unisonMaster[1].m_value = v644;
            v771.m_settings.m_routing.m_unisonMaster[2].m_present = v655;
            v771.m_settings.m_routing.m_unisonMaster[2].m_value = v656;
            v771.m_settings.m_routing.m_interrupts[0] = v657;
            v771.m_settings.m_routing.m_interrupts[1] = v659;
            v771.m_settings.m_routing.m_interrupts[2] = v661;
            v771.m_settings.m_octaveOffset[0] = v674;
            v771.m_settings.m_octaveOffset[1] = v686;
            v771.m_settings.m_octaveOffset[2] = v698;
            v771.m_settings.m_octaveOffset[3] = v710;
            v771.m_settings.m_octaveOffset[4] = v722;
            v771.m_settings.m_octaveOffset[5] = v734;
            v771.m_settings.m_octaveOffset[6] = v746;
            v771.m_settings.m_octaveOffset[7] = v758;
            v771.m_settings.m_octaveOffset[8] = v770;
            v771.m_running = input.m_running;
            NonagonSequencerStep::Process(state.m_processor.m_core.m_sequencer, v771);
        }
        else
        {
            unsigned short v772{};
            for (std::size_t v773 = 0; v773 < 9; ++v773)
            {
                v772 |= static_cast<unsigned short>(static_cast<unsigned long long>(input.m_settings.m_routing.m_value.m_mute[v773]) << v773);
            }

            NonagonSequencerSteady::Input v774;
            v774.m_phase = v5;
            v774.m_modulatedIncrement = v6;
            v774.m_nominalIncrement = v55;
            v774.m_running = input.m_running;
            v774.m_clockRunning = v13;
            v774.m_started = v15;
            v774.m_turnaround.m_present = v7;
            v774.m_turnaround.m_value = v8;
            v774.m_muted = v772;
            NonagonSequencerSteady::Process(state.m_processor.m_core.m_sequencer, v774);
        }

    }

};
