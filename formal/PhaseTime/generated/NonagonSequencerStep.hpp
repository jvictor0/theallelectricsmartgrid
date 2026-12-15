#pragma once

// Generated from SmartGridOne.Nonagon.stepSequencerChanged. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "NonagonProcess.hpp"
struct NonagonSequencerStep
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        struct
        {
            struct
            {
                double m_unmodulatedPhase;
                double m_modulatedPhase;
                double m_modulatedPhaseIncrement;
                struct
                {
                    bool m_present;
                    double m_value;
                } m_turnaroundPhase{};

                std::int64_t m_unmodulatedGlobalTickPosition;
                std::int64_t m_modulatedGlobalTickPosition;
                std::int64_t m_previousModulatedGlobalTickPosition;
                std::array<std::tuple<std::tuple<size_t, size_t>, std::tuple<std::int64_t, std::int64_t, std::array<bool, 16>>, size_t, size_t, bool, bool, bool>, 6> m_loops;
                bool m_running;
                bool m_anyChange;
                bool m_started;
                bool m_rebased;
            } m_sample;

            double m_nominalIncrement;
        } m_clock;

        struct
        {
            struct
            {
                struct m_operations_Element
                {
                    std::array<unsigned, 6> m_inputs;
                    unsigned char m_rhs;
                    size_t m_target;
                };

                std::array<m_operations_Element, 6> m_operations;
                std::array<unsigned, 3> m_intervals;
                struct m_laneChooser_Element
                {
                    unsigned char m_lens;
                    unsigned m_baseStrategy;
                    unsigned m_strategy;
                };

                std::array<m_laneChooser_Element, 3> m_laneChooser;
            } m_matrix;

            struct
            {
                struct m_settings_Element
                {
                    double m_offset;
                    double m_interval;
                    double m_pageInterval;
                    double m_min;
                    double m_max;
                    bool m_invert;
                    bool m_retro;
                    bool m_cycle;
                    struct
                    {
                        size_t m_size;
                        unsigned char m_gate;
                    } m_rhythm;

                };

                std::array<m_settings_Element, 9> m_settings;
                struct m_clock_Element
                {
                    bool m_present;
                    size_t m_value;
                };

                std::array<m_clock_Element, 3> m_clock{};
                struct m_reset_Element
                {
                    bool m_present;
                    size_t m_value;
                };

                std::array<m_reset_Element, 3> m_reset{};
            } m_arp;

            struct
            {
                unsigned char m_onPitchChange;
                unsigned char m_onSubTrigger;
                unsigned short m_muted;
                struct m_unisonMaster_Element
                {
                    bool m_present;
                    size_t m_value;
                };

                std::array<m_unisonMaster_Element, 3> m_unisonMaster{};
                std::array<unsigned char, 3> m_interrupts;
            } m_routing;

            std::array<std::int64_t, 9> m_octaveOffset;
        } m_settings;

        bool m_running;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const bool v0 = state.m_initialized;
        const bool v1 = (static_cast<std::int64_t>(0LL) <= std::get<0>(std::get<1>(input.m_clock.m_sample.m_loops[0])));
        bool v3;
        size_t v4;
        if (v1)
        {
            const size_t v2 = static_cast<size_t>(std::get<0>(std::get<1>(input.m_clock.m_sample.m_loops[0])));
            v3 = true;
            v4 = v2;
        }
        else
        {
            v3 = false;
            v4 = size_t{};
        }

        const size_t v5 = static_cast<size_t>(std::get<1>(std::get<1>(input.m_clock.m_sample.m_loops[0])));
        unsigned short v6{};
        for (std::size_t v7 = 0; v7 < 16; ++v7)
        {
            v6 |= static_cast<unsigned short>(static_cast<unsigned long long>(std::get<2>(std::get<1>(input.m_clock.m_sample.m_loops[0]))[v7]) << v7);
        }

        const bool v8 = (static_cast<std::int64_t>(0LL) <= std::get<0>(std::get<1>(input.m_clock.m_sample.m_loops[1])));
        bool v10;
        size_t v11;
        if (v8)
        {
            const size_t v9 = static_cast<size_t>(std::get<0>(std::get<1>(input.m_clock.m_sample.m_loops[1])));
            v10 = true;
            v11 = v9;
        }
        else
        {
            v10 = false;
            v11 = size_t{};
        }

        const size_t v12 = static_cast<size_t>(std::get<1>(std::get<1>(input.m_clock.m_sample.m_loops[1])));
        unsigned short v13{};
        for (std::size_t v14 = 0; v14 < 16; ++v14)
        {
            v13 |= static_cast<unsigned short>(static_cast<unsigned long long>(std::get<2>(std::get<1>(input.m_clock.m_sample.m_loops[1]))[v14]) << v14);
        }

        const bool v15 = (static_cast<std::int64_t>(0LL) <= std::get<0>(std::get<1>(input.m_clock.m_sample.m_loops[2])));
        bool v17;
        size_t v18;
        if (v15)
        {
            const size_t v16 = static_cast<size_t>(std::get<0>(std::get<1>(input.m_clock.m_sample.m_loops[2])));
            v17 = true;
            v18 = v16;
        }
        else
        {
            v17 = false;
            v18 = size_t{};
        }

        const size_t v19 = static_cast<size_t>(std::get<1>(std::get<1>(input.m_clock.m_sample.m_loops[2])));
        unsigned short v20{};
        for (std::size_t v21 = 0; v21 < 16; ++v21)
        {
            v20 |= static_cast<unsigned short>(static_cast<unsigned long long>(std::get<2>(std::get<1>(input.m_clock.m_sample.m_loops[2]))[v21]) << v21);
        }

        const bool v22 = (static_cast<std::int64_t>(0LL) <= std::get<0>(std::get<1>(input.m_clock.m_sample.m_loops[3])));
        bool v24;
        size_t v25;
        if (v22)
        {
            const size_t v23 = static_cast<size_t>(std::get<0>(std::get<1>(input.m_clock.m_sample.m_loops[3])));
            v24 = true;
            v25 = v23;
        }
        else
        {
            v24 = false;
            v25 = size_t{};
        }

        const size_t v26 = static_cast<size_t>(std::get<1>(std::get<1>(input.m_clock.m_sample.m_loops[3])));
        unsigned short v27{};
        for (std::size_t v28 = 0; v28 < 16; ++v28)
        {
            v27 |= static_cast<unsigned short>(static_cast<unsigned long long>(std::get<2>(std::get<1>(input.m_clock.m_sample.m_loops[3]))[v28]) << v28);
        }

        const bool v29 = (static_cast<std::int64_t>(0LL) <= std::get<0>(std::get<1>(input.m_clock.m_sample.m_loops[4])));
        bool v31;
        size_t v32;
        if (v29)
        {
            const size_t v30 = static_cast<size_t>(std::get<0>(std::get<1>(input.m_clock.m_sample.m_loops[4])));
            v31 = true;
            v32 = v30;
        }
        else
        {
            v31 = false;
            v32 = size_t{};
        }

        const size_t v33 = static_cast<size_t>(std::get<1>(std::get<1>(input.m_clock.m_sample.m_loops[4])));
        unsigned short v34{};
        for (std::size_t v35 = 0; v35 < 16; ++v35)
        {
            v34 |= static_cast<unsigned short>(static_cast<unsigned long long>(std::get<2>(std::get<1>(input.m_clock.m_sample.m_loops[4]))[v35]) << v35);
        }

        const bool v36 = (static_cast<std::int64_t>(0LL) <= std::get<0>(std::get<1>(input.m_clock.m_sample.m_loops[5])));
        bool v38;
        size_t v39;
        if (v36)
        {
            const size_t v37 = static_cast<size_t>(std::get<0>(std::get<1>(input.m_clock.m_sample.m_loops[5])));
            v38 = true;
            v39 = v37;
        }
        else
        {
            v38 = false;
            v39 = size_t{};
        }

        const size_t v40 = static_cast<size_t>(std::get<1>(std::get<1>(input.m_clock.m_sample.m_loops[5])));
        unsigned short v41{};
        for (std::size_t v42 = 0; v42 < 16; ++v42)
        {
            v41 |= static_cast<unsigned short>(static_cast<unsigned long long>(std::get<2>(std::get<1>(input.m_clock.m_sample.m_loops[5]))[v42]) << v42);
        }

        const bool v43 = (input.m_clock.m_sample.m_started == true);
        std::int64_t v44;
        if (v43)
        {
            v44 = static_cast<std::int64_t>(0LL);
        }
        else
        {
            v44 = input.m_clock.m_sample.m_modulatedGlobalTickPosition;
        }

        bool v45;
        if (input.m_clock.m_sample.m_running)
        {
            v45 = input.m_clock.m_sample.m_anyChange;
        }
        else
        {
            v45 = false;
        }

        const bool v46 = (v45 == true);
        bool v47;
        std::int64_t v48;
        if (v46)
        {
            v47 = true;
            v48 = input.m_clock.m_sample.m_previousModulatedGlobalTickPosition;
        }
        else
        {
            v47 = false;
            v48 = std::int64_t{};
        }

        const unsigned v49 = input.m_settings.m_matrix.m_operations[0].m_inputs[0];
        const unsigned v50 = input.m_settings.m_matrix.m_operations[0].m_inputs[1];
        const unsigned v51 = input.m_settings.m_matrix.m_operations[0].m_inputs[2];
        const unsigned v52 = input.m_settings.m_matrix.m_operations[0].m_inputs[3];
        const unsigned v53 = input.m_settings.m_matrix.m_operations[0].m_inputs[4];
        const unsigned v54 = input.m_settings.m_matrix.m_operations[0].m_inputs[5];
        const unsigned char v55 = input.m_settings.m_matrix.m_operations[0].m_rhs;
        const size_t v56 = input.m_settings.m_matrix.m_operations[0].m_target;
        const unsigned v57 = input.m_settings.m_matrix.m_operations[1].m_inputs[0];
        const unsigned v58 = input.m_settings.m_matrix.m_operations[1].m_inputs[1];
        const unsigned v59 = input.m_settings.m_matrix.m_operations[1].m_inputs[2];
        const unsigned v60 = input.m_settings.m_matrix.m_operations[1].m_inputs[3];
        const unsigned v61 = input.m_settings.m_matrix.m_operations[1].m_inputs[4];
        const unsigned v62 = input.m_settings.m_matrix.m_operations[1].m_inputs[5];
        const unsigned char v63 = input.m_settings.m_matrix.m_operations[1].m_rhs;
        const size_t v64 = input.m_settings.m_matrix.m_operations[1].m_target;
        const unsigned v65 = input.m_settings.m_matrix.m_operations[2].m_inputs[0];
        const unsigned v66 = input.m_settings.m_matrix.m_operations[2].m_inputs[1];
        const unsigned v67 = input.m_settings.m_matrix.m_operations[2].m_inputs[2];
        const unsigned v68 = input.m_settings.m_matrix.m_operations[2].m_inputs[3];
        const unsigned v69 = input.m_settings.m_matrix.m_operations[2].m_inputs[4];
        const unsigned v70 = input.m_settings.m_matrix.m_operations[2].m_inputs[5];
        const unsigned char v71 = input.m_settings.m_matrix.m_operations[2].m_rhs;
        const size_t v72 = input.m_settings.m_matrix.m_operations[2].m_target;
        const unsigned v73 = input.m_settings.m_matrix.m_operations[3].m_inputs[0];
        const unsigned v74 = input.m_settings.m_matrix.m_operations[3].m_inputs[1];
        const unsigned v75 = input.m_settings.m_matrix.m_operations[3].m_inputs[2];
        const unsigned v76 = input.m_settings.m_matrix.m_operations[3].m_inputs[3];
        const unsigned v77 = input.m_settings.m_matrix.m_operations[3].m_inputs[4];
        const unsigned v78 = input.m_settings.m_matrix.m_operations[3].m_inputs[5];
        const unsigned char v79 = input.m_settings.m_matrix.m_operations[3].m_rhs;
        const size_t v80 = input.m_settings.m_matrix.m_operations[3].m_target;
        const unsigned v81 = input.m_settings.m_matrix.m_operations[4].m_inputs[0];
        const unsigned v82 = input.m_settings.m_matrix.m_operations[4].m_inputs[1];
        const unsigned v83 = input.m_settings.m_matrix.m_operations[4].m_inputs[2];
        const unsigned v84 = input.m_settings.m_matrix.m_operations[4].m_inputs[3];
        const unsigned v85 = input.m_settings.m_matrix.m_operations[4].m_inputs[4];
        const unsigned v86 = input.m_settings.m_matrix.m_operations[4].m_inputs[5];
        const unsigned char v87 = input.m_settings.m_matrix.m_operations[4].m_rhs;
        const size_t v88 = input.m_settings.m_matrix.m_operations[4].m_target;
        const unsigned v89 = input.m_settings.m_matrix.m_operations[5].m_inputs[0];
        const unsigned v90 = input.m_settings.m_matrix.m_operations[5].m_inputs[1];
        const unsigned v91 = input.m_settings.m_matrix.m_operations[5].m_inputs[2];
        const unsigned v92 = input.m_settings.m_matrix.m_operations[5].m_inputs[3];
        const unsigned v93 = input.m_settings.m_matrix.m_operations[5].m_inputs[4];
        const unsigned v94 = input.m_settings.m_matrix.m_operations[5].m_inputs[5];
        const unsigned char v95 = input.m_settings.m_matrix.m_operations[5].m_rhs;
        const size_t v96 = input.m_settings.m_matrix.m_operations[5].m_target;
        const unsigned v97 = input.m_settings.m_matrix.m_intervals[0];
        const unsigned v98 = input.m_settings.m_matrix.m_intervals[1];
        const unsigned v99 = input.m_settings.m_matrix.m_intervals[2];
        const unsigned char v100 = input.m_settings.m_matrix.m_laneChooser[0].m_lens;
        const unsigned v101 = input.m_settings.m_matrix.m_laneChooser[0].m_baseStrategy;
        const unsigned v102 = input.m_settings.m_matrix.m_laneChooser[0].m_strategy;
        const unsigned char v103 = input.m_settings.m_matrix.m_laneChooser[1].m_lens;
        const unsigned v104 = input.m_settings.m_matrix.m_laneChooser[1].m_baseStrategy;
        const unsigned v105 = input.m_settings.m_matrix.m_laneChooser[1].m_strategy;
        const unsigned char v106 = input.m_settings.m_matrix.m_laneChooser[2].m_lens;
        const unsigned v107 = input.m_settings.m_matrix.m_laneChooser[2].m_baseStrategy;
        const unsigned v108 = input.m_settings.m_matrix.m_laneChooser[2].m_strategy;
        const double v109 = input.m_settings.m_arp.m_settings[0].m_offset;
        const double v110 = input.m_settings.m_arp.m_settings[0].m_interval;
        const double v111 = input.m_settings.m_arp.m_settings[0].m_pageInterval;
        const double v112 = input.m_settings.m_arp.m_settings[0].m_min;
        const double v113 = input.m_settings.m_arp.m_settings[0].m_max;
        const bool v114 = input.m_settings.m_arp.m_settings[0].m_invert;
        const bool v115 = input.m_settings.m_arp.m_settings[0].m_retro;
        const bool v116 = input.m_settings.m_arp.m_settings[0].m_cycle;
        const size_t v117 = input.m_settings.m_arp.m_settings[0].m_rhythm.m_size;
        const unsigned char v118 = input.m_settings.m_arp.m_settings[0].m_rhythm.m_gate;
        const double v119 = input.m_settings.m_arp.m_settings[1].m_offset;
        const double v120 = input.m_settings.m_arp.m_settings[1].m_interval;
        const double v121 = input.m_settings.m_arp.m_settings[1].m_pageInterval;
        const double v122 = input.m_settings.m_arp.m_settings[1].m_min;
        const double v123 = input.m_settings.m_arp.m_settings[1].m_max;
        const bool v124 = input.m_settings.m_arp.m_settings[1].m_invert;
        const bool v125 = input.m_settings.m_arp.m_settings[1].m_retro;
        const bool v126 = input.m_settings.m_arp.m_settings[1].m_cycle;
        const size_t v127 = input.m_settings.m_arp.m_settings[1].m_rhythm.m_size;
        const unsigned char v128 = input.m_settings.m_arp.m_settings[1].m_rhythm.m_gate;
        const double v129 = input.m_settings.m_arp.m_settings[2].m_offset;
        const double v130 = input.m_settings.m_arp.m_settings[2].m_interval;
        const double v131 = input.m_settings.m_arp.m_settings[2].m_pageInterval;
        const double v132 = input.m_settings.m_arp.m_settings[2].m_min;
        const double v133 = input.m_settings.m_arp.m_settings[2].m_max;
        const bool v134 = input.m_settings.m_arp.m_settings[2].m_invert;
        const bool v135 = input.m_settings.m_arp.m_settings[2].m_retro;
        const bool v136 = input.m_settings.m_arp.m_settings[2].m_cycle;
        const size_t v137 = input.m_settings.m_arp.m_settings[2].m_rhythm.m_size;
        const unsigned char v138 = input.m_settings.m_arp.m_settings[2].m_rhythm.m_gate;
        const double v139 = input.m_settings.m_arp.m_settings[3].m_offset;
        const double v140 = input.m_settings.m_arp.m_settings[3].m_interval;
        const double v141 = input.m_settings.m_arp.m_settings[3].m_pageInterval;
        const double v142 = input.m_settings.m_arp.m_settings[3].m_min;
        const double v143 = input.m_settings.m_arp.m_settings[3].m_max;
        const bool v144 = input.m_settings.m_arp.m_settings[3].m_invert;
        const bool v145 = input.m_settings.m_arp.m_settings[3].m_retro;
        const bool v146 = input.m_settings.m_arp.m_settings[3].m_cycle;
        const size_t v147 = input.m_settings.m_arp.m_settings[3].m_rhythm.m_size;
        const unsigned char v148 = input.m_settings.m_arp.m_settings[3].m_rhythm.m_gate;
        const double v149 = input.m_settings.m_arp.m_settings[4].m_offset;
        const double v150 = input.m_settings.m_arp.m_settings[4].m_interval;
        const double v151 = input.m_settings.m_arp.m_settings[4].m_pageInterval;
        const double v152 = input.m_settings.m_arp.m_settings[4].m_min;
        const double v153 = input.m_settings.m_arp.m_settings[4].m_max;
        const bool v154 = input.m_settings.m_arp.m_settings[4].m_invert;
        const bool v155 = input.m_settings.m_arp.m_settings[4].m_retro;
        const bool v156 = input.m_settings.m_arp.m_settings[4].m_cycle;
        const size_t v157 = input.m_settings.m_arp.m_settings[4].m_rhythm.m_size;
        const unsigned char v158 = input.m_settings.m_arp.m_settings[4].m_rhythm.m_gate;
        const double v159 = input.m_settings.m_arp.m_settings[5].m_offset;
        const double v160 = input.m_settings.m_arp.m_settings[5].m_interval;
        const double v161 = input.m_settings.m_arp.m_settings[5].m_pageInterval;
        const double v162 = input.m_settings.m_arp.m_settings[5].m_min;
        const double v163 = input.m_settings.m_arp.m_settings[5].m_max;
        const bool v164 = input.m_settings.m_arp.m_settings[5].m_invert;
        const bool v165 = input.m_settings.m_arp.m_settings[5].m_retro;
        const bool v166 = input.m_settings.m_arp.m_settings[5].m_cycle;
        const size_t v167 = input.m_settings.m_arp.m_settings[5].m_rhythm.m_size;
        const unsigned char v168 = input.m_settings.m_arp.m_settings[5].m_rhythm.m_gate;
        const double v169 = input.m_settings.m_arp.m_settings[6].m_offset;
        const double v170 = input.m_settings.m_arp.m_settings[6].m_interval;
        const double v171 = input.m_settings.m_arp.m_settings[6].m_pageInterval;
        const double v172 = input.m_settings.m_arp.m_settings[6].m_min;
        const double v173 = input.m_settings.m_arp.m_settings[6].m_max;
        const bool v174 = input.m_settings.m_arp.m_settings[6].m_invert;
        const bool v175 = input.m_settings.m_arp.m_settings[6].m_retro;
        const bool v176 = input.m_settings.m_arp.m_settings[6].m_cycle;
        const size_t v177 = input.m_settings.m_arp.m_settings[6].m_rhythm.m_size;
        const unsigned char v178 = input.m_settings.m_arp.m_settings[6].m_rhythm.m_gate;
        const double v179 = input.m_settings.m_arp.m_settings[7].m_offset;
        const double v180 = input.m_settings.m_arp.m_settings[7].m_interval;
        const double v181 = input.m_settings.m_arp.m_settings[7].m_pageInterval;
        const double v182 = input.m_settings.m_arp.m_settings[7].m_min;
        const double v183 = input.m_settings.m_arp.m_settings[7].m_max;
        const bool v184 = input.m_settings.m_arp.m_settings[7].m_invert;
        const bool v185 = input.m_settings.m_arp.m_settings[7].m_retro;
        const bool v186 = input.m_settings.m_arp.m_settings[7].m_cycle;
        const size_t v187 = input.m_settings.m_arp.m_settings[7].m_rhythm.m_size;
        const unsigned char v188 = input.m_settings.m_arp.m_settings[7].m_rhythm.m_gate;
        const double v189 = input.m_settings.m_arp.m_settings[8].m_offset;
        const double v190 = input.m_settings.m_arp.m_settings[8].m_interval;
        const double v191 = input.m_settings.m_arp.m_settings[8].m_pageInterval;
        const double v192 = input.m_settings.m_arp.m_settings[8].m_min;
        const double v193 = input.m_settings.m_arp.m_settings[8].m_max;
        const bool v194 = input.m_settings.m_arp.m_settings[8].m_invert;
        const bool v195 = input.m_settings.m_arp.m_settings[8].m_retro;
        const bool v196 = input.m_settings.m_arp.m_settings[8].m_cycle;
        const size_t v197 = input.m_settings.m_arp.m_settings[8].m_rhythm.m_size;
        const unsigned char v198 = input.m_settings.m_arp.m_settings[8].m_rhythm.m_gate;
        const bool v199 = input.m_settings.m_arp.m_clock[0].m_present;
        const size_t v200 = input.m_settings.m_arp.m_clock[0].m_value;
        const bool v201 = input.m_settings.m_arp.m_clock[1].m_present;
        const size_t v202 = input.m_settings.m_arp.m_clock[1].m_value;
        const bool v203 = input.m_settings.m_arp.m_clock[2].m_present;
        const size_t v204 = input.m_settings.m_arp.m_clock[2].m_value;
        const bool v205 = input.m_settings.m_arp.m_reset[0].m_present;
        const size_t v206 = input.m_settings.m_arp.m_reset[0].m_value;
        const bool v207 = input.m_settings.m_arp.m_reset[1].m_present;
        const size_t v208 = input.m_settings.m_arp.m_reset[1].m_value;
        const bool v209 = input.m_settings.m_arp.m_reset[2].m_present;
        const size_t v210 = input.m_settings.m_arp.m_reset[2].m_value;
        const unsigned char v211 = input.m_settings.m_routing.m_onPitchChange;
        const unsigned char v212 = input.m_settings.m_routing.m_onSubTrigger;
        const unsigned short v213 = input.m_settings.m_routing.m_muted;
        const bool v214 = input.m_settings.m_routing.m_unisonMaster[0].m_present;
        const size_t v215 = input.m_settings.m_routing.m_unisonMaster[0].m_value;
        const bool v216 = input.m_settings.m_routing.m_unisonMaster[1].m_present;
        const size_t v217 = input.m_settings.m_routing.m_unisonMaster[1].m_value;
        const bool v218 = input.m_settings.m_routing.m_unisonMaster[2].m_present;
        const size_t v219 = input.m_settings.m_routing.m_unisonMaster[2].m_value;
        const unsigned char v220 = input.m_settings.m_routing.m_interrupts[0];
        const unsigned char v221 = input.m_settings.m_routing.m_interrupts[1];
        const unsigned char v222 = input.m_settings.m_routing.m_interrupts[2];
        const std::int64_t v223 = input.m_settings.m_octaveOffset[0];
        const std::int64_t v224 = input.m_settings.m_octaveOffset[1];
        const std::int64_t v225 = input.m_settings.m_octaveOffset[2];
        const std::int64_t v226 = input.m_settings.m_octaveOffset[3];
        const std::int64_t v227 = input.m_settings.m_octaveOffset[4];
        const std::int64_t v228 = input.m_settings.m_octaveOffset[5];
        const std::int64_t v229 = input.m_settings.m_octaveOffset[6];
        const std::int64_t v230 = input.m_settings.m_octaveOffset[7];
        const std::int64_t v231 = input.m_settings.m_octaveOffset[8];
        state.m_settings.m_matrix.m_operations[0].m_inputs[0] = v49;
        state.m_settings.m_matrix.m_operations[0].m_inputs[1] = v50;
        state.m_settings.m_matrix.m_operations[0].m_inputs[2] = v51;
        state.m_settings.m_matrix.m_operations[0].m_inputs[3] = v52;
        state.m_settings.m_matrix.m_operations[0].m_inputs[4] = v53;
        state.m_settings.m_matrix.m_operations[0].m_inputs[5] = v54;
        state.m_settings.m_matrix.m_operations[0].m_rhs = v55;
        state.m_settings.m_matrix.m_operations[0].m_target = v56;
        state.m_settings.m_matrix.m_operations[1].m_inputs[0] = v57;
        state.m_settings.m_matrix.m_operations[1].m_inputs[1] = v58;
        state.m_settings.m_matrix.m_operations[1].m_inputs[2] = v59;
        state.m_settings.m_matrix.m_operations[1].m_inputs[3] = v60;
        state.m_settings.m_matrix.m_operations[1].m_inputs[4] = v61;
        state.m_settings.m_matrix.m_operations[1].m_inputs[5] = v62;
        state.m_settings.m_matrix.m_operations[1].m_rhs = v63;
        state.m_settings.m_matrix.m_operations[1].m_target = v64;
        state.m_settings.m_matrix.m_operations[2].m_inputs[0] = v65;
        state.m_settings.m_matrix.m_operations[2].m_inputs[1] = v66;
        state.m_settings.m_matrix.m_operations[2].m_inputs[2] = v67;
        state.m_settings.m_matrix.m_operations[2].m_inputs[3] = v68;
        state.m_settings.m_matrix.m_operations[2].m_inputs[4] = v69;
        state.m_settings.m_matrix.m_operations[2].m_inputs[5] = v70;
        state.m_settings.m_matrix.m_operations[2].m_rhs = v71;
        state.m_settings.m_matrix.m_operations[2].m_target = v72;
        state.m_settings.m_matrix.m_operations[3].m_inputs[0] = v73;
        state.m_settings.m_matrix.m_operations[3].m_inputs[1] = v74;
        state.m_settings.m_matrix.m_operations[3].m_inputs[2] = v75;
        state.m_settings.m_matrix.m_operations[3].m_inputs[3] = v76;
        state.m_settings.m_matrix.m_operations[3].m_inputs[4] = v77;
        state.m_settings.m_matrix.m_operations[3].m_inputs[5] = v78;
        state.m_settings.m_matrix.m_operations[3].m_rhs = v79;
        state.m_settings.m_matrix.m_operations[3].m_target = v80;
        state.m_settings.m_matrix.m_operations[4].m_inputs[0] = v81;
        state.m_settings.m_matrix.m_operations[4].m_inputs[1] = v82;
        state.m_settings.m_matrix.m_operations[4].m_inputs[2] = v83;
        state.m_settings.m_matrix.m_operations[4].m_inputs[3] = v84;
        state.m_settings.m_matrix.m_operations[4].m_inputs[4] = v85;
        state.m_settings.m_matrix.m_operations[4].m_inputs[5] = v86;
        state.m_settings.m_matrix.m_operations[4].m_rhs = v87;
        state.m_settings.m_matrix.m_operations[4].m_target = v88;
        state.m_settings.m_matrix.m_operations[5].m_inputs[0] = v89;
        state.m_settings.m_matrix.m_operations[5].m_inputs[1] = v90;
        state.m_settings.m_matrix.m_operations[5].m_inputs[2] = v91;
        state.m_settings.m_matrix.m_operations[5].m_inputs[3] = v92;
        state.m_settings.m_matrix.m_operations[5].m_inputs[4] = v93;
        state.m_settings.m_matrix.m_operations[5].m_inputs[5] = v94;
        state.m_settings.m_matrix.m_operations[5].m_rhs = v95;
        state.m_settings.m_matrix.m_operations[5].m_target = v96;
        state.m_settings.m_matrix.m_intervals[0] = v97;
        state.m_settings.m_matrix.m_intervals[1] = v98;
        state.m_settings.m_matrix.m_intervals[2] = v99;
        state.m_settings.m_matrix.m_laneChooser[0].m_lens = v100;
        state.m_settings.m_matrix.m_laneChooser[0].m_baseStrategy = v101;
        state.m_settings.m_matrix.m_laneChooser[0].m_strategy = v102;
        state.m_settings.m_matrix.m_laneChooser[1].m_lens = v103;
        state.m_settings.m_matrix.m_laneChooser[1].m_baseStrategy = v104;
        state.m_settings.m_matrix.m_laneChooser[1].m_strategy = v105;
        state.m_settings.m_matrix.m_laneChooser[2].m_lens = v106;
        state.m_settings.m_matrix.m_laneChooser[2].m_baseStrategy = v107;
        state.m_settings.m_matrix.m_laneChooser[2].m_strategy = v108;
        state.m_settings.m_arp.m_settings[0].m_offset = v109;
        state.m_settings.m_arp.m_settings[0].m_interval = v110;
        state.m_settings.m_arp.m_settings[0].m_pageInterval = v111;
        state.m_settings.m_arp.m_settings[0].m_min = v112;
        state.m_settings.m_arp.m_settings[0].m_max = v113;
        state.m_settings.m_arp.m_settings[0].m_invert = v114;
        state.m_settings.m_arp.m_settings[0].m_retro = v115;
        state.m_settings.m_arp.m_settings[0].m_cycle = v116;
        state.m_settings.m_arp.m_settings[0].m_rhythm.m_size = v117;
        state.m_settings.m_arp.m_settings[0].m_rhythm.m_gate = v118;
        state.m_settings.m_arp.m_settings[1].m_offset = v119;
        state.m_settings.m_arp.m_settings[1].m_interval = v120;
        state.m_settings.m_arp.m_settings[1].m_pageInterval = v121;
        state.m_settings.m_arp.m_settings[1].m_min = v122;
        state.m_settings.m_arp.m_settings[1].m_max = v123;
        state.m_settings.m_arp.m_settings[1].m_invert = v124;
        state.m_settings.m_arp.m_settings[1].m_retro = v125;
        state.m_settings.m_arp.m_settings[1].m_cycle = v126;
        state.m_settings.m_arp.m_settings[1].m_rhythm.m_size = v127;
        state.m_settings.m_arp.m_settings[1].m_rhythm.m_gate = v128;
        state.m_settings.m_arp.m_settings[2].m_offset = v129;
        state.m_settings.m_arp.m_settings[2].m_interval = v130;
        state.m_settings.m_arp.m_settings[2].m_pageInterval = v131;
        state.m_settings.m_arp.m_settings[2].m_min = v132;
        state.m_settings.m_arp.m_settings[2].m_max = v133;
        state.m_settings.m_arp.m_settings[2].m_invert = v134;
        state.m_settings.m_arp.m_settings[2].m_retro = v135;
        state.m_settings.m_arp.m_settings[2].m_cycle = v136;
        state.m_settings.m_arp.m_settings[2].m_rhythm.m_size = v137;
        state.m_settings.m_arp.m_settings[2].m_rhythm.m_gate = v138;
        state.m_settings.m_arp.m_settings[3].m_offset = v139;
        state.m_settings.m_arp.m_settings[3].m_interval = v140;
        state.m_settings.m_arp.m_settings[3].m_pageInterval = v141;
        state.m_settings.m_arp.m_settings[3].m_min = v142;
        state.m_settings.m_arp.m_settings[3].m_max = v143;
        state.m_settings.m_arp.m_settings[3].m_invert = v144;
        state.m_settings.m_arp.m_settings[3].m_retro = v145;
        state.m_settings.m_arp.m_settings[3].m_cycle = v146;
        state.m_settings.m_arp.m_settings[3].m_rhythm.m_size = v147;
        state.m_settings.m_arp.m_settings[3].m_rhythm.m_gate = v148;
        state.m_settings.m_arp.m_settings[4].m_offset = v149;
        state.m_settings.m_arp.m_settings[4].m_interval = v150;
        state.m_settings.m_arp.m_settings[4].m_pageInterval = v151;
        state.m_settings.m_arp.m_settings[4].m_min = v152;
        state.m_settings.m_arp.m_settings[4].m_max = v153;
        state.m_settings.m_arp.m_settings[4].m_invert = v154;
        state.m_settings.m_arp.m_settings[4].m_retro = v155;
        state.m_settings.m_arp.m_settings[4].m_cycle = v156;
        state.m_settings.m_arp.m_settings[4].m_rhythm.m_size = v157;
        state.m_settings.m_arp.m_settings[4].m_rhythm.m_gate = v158;
        state.m_settings.m_arp.m_settings[5].m_offset = v159;
        state.m_settings.m_arp.m_settings[5].m_interval = v160;
        state.m_settings.m_arp.m_settings[5].m_pageInterval = v161;
        state.m_settings.m_arp.m_settings[5].m_min = v162;
        state.m_settings.m_arp.m_settings[5].m_max = v163;
        state.m_settings.m_arp.m_settings[5].m_invert = v164;
        state.m_settings.m_arp.m_settings[5].m_retro = v165;
        state.m_settings.m_arp.m_settings[5].m_cycle = v166;
        state.m_settings.m_arp.m_settings[5].m_rhythm.m_size = v167;
        state.m_settings.m_arp.m_settings[5].m_rhythm.m_gate = v168;
        state.m_settings.m_arp.m_settings[6].m_offset = v169;
        state.m_settings.m_arp.m_settings[6].m_interval = v170;
        state.m_settings.m_arp.m_settings[6].m_pageInterval = v171;
        state.m_settings.m_arp.m_settings[6].m_min = v172;
        state.m_settings.m_arp.m_settings[6].m_max = v173;
        state.m_settings.m_arp.m_settings[6].m_invert = v174;
        state.m_settings.m_arp.m_settings[6].m_retro = v175;
        state.m_settings.m_arp.m_settings[6].m_cycle = v176;
        state.m_settings.m_arp.m_settings[6].m_rhythm.m_size = v177;
        state.m_settings.m_arp.m_settings[6].m_rhythm.m_gate = v178;
        state.m_settings.m_arp.m_settings[7].m_offset = v179;
        state.m_settings.m_arp.m_settings[7].m_interval = v180;
        state.m_settings.m_arp.m_settings[7].m_pageInterval = v181;
        state.m_settings.m_arp.m_settings[7].m_min = v182;
        state.m_settings.m_arp.m_settings[7].m_max = v183;
        state.m_settings.m_arp.m_settings[7].m_invert = v184;
        state.m_settings.m_arp.m_settings[7].m_retro = v185;
        state.m_settings.m_arp.m_settings[7].m_cycle = v186;
        state.m_settings.m_arp.m_settings[7].m_rhythm.m_size = v187;
        state.m_settings.m_arp.m_settings[7].m_rhythm.m_gate = v188;
        state.m_settings.m_arp.m_settings[8].m_offset = v189;
        state.m_settings.m_arp.m_settings[8].m_interval = v190;
        state.m_settings.m_arp.m_settings[8].m_pageInterval = v191;
        state.m_settings.m_arp.m_settings[8].m_min = v192;
        state.m_settings.m_arp.m_settings[8].m_max = v193;
        state.m_settings.m_arp.m_settings[8].m_invert = v194;
        state.m_settings.m_arp.m_settings[8].m_retro = v195;
        state.m_settings.m_arp.m_settings[8].m_cycle = v196;
        state.m_settings.m_arp.m_settings[8].m_rhythm.m_size = v197;
        state.m_settings.m_arp.m_settings[8].m_rhythm.m_gate = v198;
        state.m_settings.m_arp.m_clock[0].m_present = v199;
        state.m_settings.m_arp.m_clock[0].m_value = v200;
        state.m_settings.m_arp.m_clock[1].m_present = v201;
        state.m_settings.m_arp.m_clock[1].m_value = v202;
        state.m_settings.m_arp.m_clock[2].m_present = v203;
        state.m_settings.m_arp.m_clock[2].m_value = v204;
        state.m_settings.m_arp.m_reset[0].m_present = v205;
        state.m_settings.m_arp.m_reset[0].m_value = v206;
        state.m_settings.m_arp.m_reset[1].m_present = v207;
        state.m_settings.m_arp.m_reset[1].m_value = v208;
        state.m_settings.m_arp.m_reset[2].m_present = v209;
        state.m_settings.m_arp.m_reset[2].m_value = v210;
        state.m_settings.m_routing.m_onPitchChange = v211;
        state.m_settings.m_routing.m_onSubTrigger = v212;
        state.m_settings.m_routing.m_muted = v213;
        state.m_settings.m_routing.m_unisonMaster[0].m_present = v214;
        state.m_settings.m_routing.m_unisonMaster[0].m_value = v215;
        state.m_settings.m_routing.m_unisonMaster[1].m_present = v216;
        state.m_settings.m_routing.m_unisonMaster[1].m_value = v217;
        state.m_settings.m_routing.m_unisonMaster[2].m_present = v218;
        state.m_settings.m_routing.m_unisonMaster[2].m_value = v219;
        state.m_settings.m_routing.m_interrupts[0] = v220;
        state.m_settings.m_routing.m_interrupts[1] = v221;
        state.m_settings.m_routing.m_interrupts[2] = v222;
        state.m_settings.m_octaveOffset[0] = v223;
        state.m_settings.m_octaveOffset[1] = v224;
        state.m_settings.m_octaveOffset[2] = v225;
        state.m_settings.m_octaveOffset[3] = v226;
        state.m_settings.m_octaveOffset[4] = v227;
        state.m_settings.m_octaveOffset[5] = v228;
        state.m_settings.m_octaveOffset[6] = v229;
        state.m_settings.m_octaveOffset[7] = v230;
        state.m_settings.m_octaveOffset[8] = v231;
        const size_t v232 = std::get<3>(input.m_clock.m_sample.m_loops[0]);
        const size_t v233 = std::get<3>(input.m_clock.m_sample.m_loops[1]);
        const size_t v234 = std::get<3>(input.m_clock.m_sample.m_loops[2]);
        const size_t v235 = std::get<3>(input.m_clock.m_sample.m_loops[3]);
        const size_t v236 = std::get<3>(input.m_clock.m_sample.m_loops[4]);
        const size_t v237 = std::get<3>(input.m_clock.m_sample.m_loops[5]);
        state.m_change.m_time.m_period[0] = v232;
        state.m_change.m_time.m_period[1] = v233;
        state.m_change.m_time.m_period[2] = v234;
        state.m_change.m_time.m_period[3] = v235;
        state.m_change.m_time.m_period[4] = v236;
        state.m_change.m_time.m_period[5] = v237;
        state.m_change.m_time.m_rhythm[0].m_gates.m_size = v5;
        state.m_change.m_time.m_rhythm[0].m_gates.m_gate = v6;
        state.m_change.m_time.m_rhythm[0].m_reset.m_present = v3;
        state.m_change.m_time.m_rhythm[0].m_reset.m_value = v4;
        state.m_change.m_time.m_rhythm[1].m_gates.m_size = v12;
        state.m_change.m_time.m_rhythm[1].m_gates.m_gate = v13;
        state.m_change.m_time.m_rhythm[1].m_reset.m_present = v10;
        state.m_change.m_time.m_rhythm[1].m_reset.m_value = v11;
        state.m_change.m_time.m_rhythm[2].m_gates.m_size = v19;
        state.m_change.m_time.m_rhythm[2].m_gates.m_gate = v20;
        state.m_change.m_time.m_rhythm[2].m_reset.m_present = v17;
        state.m_change.m_time.m_rhythm[2].m_reset.m_value = v18;
        state.m_change.m_time.m_rhythm[3].m_gates.m_size = v26;
        state.m_change.m_time.m_rhythm[3].m_gates.m_gate = v27;
        state.m_change.m_time.m_rhythm[3].m_reset.m_present = v24;
        state.m_change.m_time.m_rhythm[3].m_reset.m_value = v25;
        state.m_change.m_time.m_rhythm[4].m_gates.m_size = v33;
        state.m_change.m_time.m_rhythm[4].m_gates.m_gate = v34;
        state.m_change.m_time.m_rhythm[4].m_reset.m_present = v31;
        state.m_change.m_time.m_rhythm[4].m_reset.m_value = v32;
        state.m_change.m_time.m_rhythm[5].m_gates.m_size = v40;
        state.m_change.m_time.m_rhythm[5].m_gates.m_gate = v41;
        state.m_change.m_time.m_rhythm[5].m_reset.m_present = v38;
        state.m_change.m_time.m_rhythm[5].m_reset.m_value = v39;
        state.m_change.m_currentTick = v44;
        state.m_change.m_previousTick.m_present = v47;
        state.m_change.m_previousTick.m_value = v48;
        const bool v238 = !v0;
        const bool v239 = (v238 == true);
        if (v239)
        {
            const std::uint8_t v240 = static_cast<std::uint8_t>(0);
            const std::uint8_t v241 = static_cast<std::uint8_t>(0);
            const std::uint8_t v242 = static_cast<std::uint8_t>(0);
            const std::uint8_t v243 = static_cast<std::uint8_t>(0);
            const std::uint8_t v244 = static_cast<std::uint8_t>(0);
            const std::uint8_t v245 = static_cast<std::uint8_t>(0);
            const std::uint8_t v246 = static_cast<std::uint8_t>(0);
            const std::uint8_t v247 = static_cast<std::uint8_t>(0);
            const std::uint8_t v248 = static_cast<std::uint8_t>(0);
            const std::uint8_t v249 = static_cast<std::uint8_t>(0);
            const std::uint8_t v250 = static_cast<std::uint8_t>(0);
            const std::uint8_t v251 = static_cast<std::uint8_t>(0);
            const std::uint8_t v252 = static_cast<std::uint8_t>(0);
            const std::uint8_t v253 = static_cast<std::uint8_t>(0);
            const std::uint8_t v254 = static_cast<std::uint8_t>(0);
            const std::uint8_t v255 = static_cast<std::uint8_t>(0);
            const std::uint8_t v256 = static_cast<std::uint8_t>(0);
            const std::uint8_t v257 = static_cast<std::uint8_t>(0);
            const std::uint8_t v258 = static_cast<std::uint8_t>(0);
            const std::uint8_t v259 = static_cast<std::uint8_t>(0);
            const std::uint8_t v260 = static_cast<std::uint8_t>(0);
            const std::uint8_t v261 = static_cast<std::uint8_t>(0);
            const std::uint8_t v262 = static_cast<std::uint8_t>(0);
            const std::uint8_t v263 = static_cast<std::uint8_t>(0);
            const std::uint8_t v264 = static_cast<std::uint8_t>(0);
            const std::uint8_t v265 = static_cast<std::uint8_t>(0);
            const std::uint8_t v266 = static_cast<std::uint8_t>(0);
            const std::uint8_t v267 = static_cast<std::uint8_t>(0);
            const std::uint8_t v268 = static_cast<std::uint8_t>(0);
            const std::uint8_t v269 = static_cast<std::uint8_t>(0);
            const std::uint8_t v270 = static_cast<std::uint8_t>(0);
            const std::uint8_t v271 = static_cast<std::uint8_t>(0);
            const std::uint8_t v272 = static_cast<std::uint8_t>(0);
            const std::uint8_t v273 = static_cast<std::uint8_t>(0);
            const std::uint8_t v274 = static_cast<std::uint8_t>(0);
            const std::uint8_t v275 = static_cast<std::uint8_t>(0);
            const std::uint8_t v276 = static_cast<std::uint8_t>(0);
            const std::uint8_t v277 = static_cast<std::uint8_t>(0);
            const std::uint8_t v278 = static_cast<std::uint8_t>(0);
            const std::uint8_t v279 = static_cast<std::uint8_t>(0);
            const std::uint8_t v280 = static_cast<std::uint8_t>(0);
            const std::uint8_t v281 = static_cast<std::uint8_t>(0);
            const std::uint8_t v282 = static_cast<std::uint8_t>(0);
            const std::uint8_t v283 = static_cast<std::uint8_t>(0);
            const std::uint8_t v284 = static_cast<std::uint8_t>(0);
            const std::uint8_t v285 = static_cast<std::uint8_t>(0);
            const std::uint8_t v286 = static_cast<std::uint8_t>(0);
            const std::uint8_t v287 = static_cast<std::uint8_t>(0);
            const std::uint8_t v288 = static_cast<std::uint8_t>(0);
            const std::uint8_t v289 = static_cast<std::uint8_t>(0);
            const std::uint8_t v290 = static_cast<std::uint8_t>(0);
            const std::uint8_t v291 = static_cast<std::uint8_t>(0);
            const std::uint8_t v292 = static_cast<std::uint8_t>(0);
            const std::uint8_t v293 = static_cast<std::uint8_t>(0);
            const size_t v294 = 1;
            const size_t v295 = 1;
            const std::int64_t v296 = static_cast<std::int64_t>(0LL);
            const double v297 = 0.0;
            const std::int64_t v298 = static_cast<std::int64_t>(0LL);
            const size_t v299 = 1;
            const size_t v300 = 1;
            const std::int64_t v301 = static_cast<std::int64_t>(0LL);
            const double v302 = 0.0;
            const std::int64_t v303 = static_cast<std::int64_t>(0LL);
            const size_t v304 = 1;
            const size_t v305 = 1;
            const std::int64_t v306 = static_cast<std::int64_t>(0LL);
            const double v307 = 0.0;
            const std::int64_t v308 = static_cast<std::int64_t>(0LL);
            const size_t v309 = 1;
            const size_t v310 = 1;
            const std::int64_t v311 = static_cast<std::int64_t>(0LL);
            const double v312 = 0.0;
            const std::int64_t v313 = static_cast<std::int64_t>(0LL);
            const size_t v314 = 1;
            const size_t v315 = 1;
            const std::int64_t v316 = static_cast<std::int64_t>(0LL);
            const double v317 = 0.0;
            const std::int64_t v318 = static_cast<std::int64_t>(0LL);
            const size_t v319 = 1;
            const size_t v320 = 1;
            const std::int64_t v321 = static_cast<std::int64_t>(0LL);
            const double v322 = 0.0;
            const std::int64_t v323 = static_cast<std::int64_t>(0LL);
            const size_t v324 = 1;
            const size_t v325 = 1;
            const std::int64_t v326 = static_cast<std::int64_t>(0LL);
            const double v327 = 0.0;
            const std::int64_t v328 = static_cast<std::int64_t>(0LL);
            const size_t v329 = 1;
            const size_t v330 = 1;
            const std::int64_t v331 = static_cast<std::int64_t>(0LL);
            const double v332 = 0.0;
            const std::int64_t v333 = static_cast<std::int64_t>(0LL);
            const size_t v334 = 1;
            const size_t v335 = 1;
            const std::int64_t v336 = static_cast<std::int64_t>(0LL);
            const double v337 = 0.0;
            const std::int64_t v338 = static_cast<std::int64_t>(0LL);
            const bool v339 = false;
            const double v340 = double{};
            const double v341 = double{};
            const bool v342 = false;
            const double v343 = double{};
            const double v344 = double{};
            const bool v345 = false;
            const double v346 = double{};
            const double v347 = double{};
            const bool v348 = false;
            const double v349 = double{};
            const double v350 = double{};
            const bool v351 = false;
            const double v352 = double{};
            const double v353 = double{};
            const bool v354 = false;
            const double v355 = double{};
            const double v356 = double{};
            const bool v357 = false;
            const double v358 = double{};
            const double v359 = double{};
            const bool v360 = false;
            const double v361 = double{};
            const double v362 = double{};
            const bool v363 = false;
            const double v364 = double{};
            const double v365 = double{};
            const bool v366 = false;
            const double v367 = double{};
            const double v368 = double{};
            const bool v369 = false;
            const double v370 = double{};
            const double v371 = double{};
            const bool v372 = false;
            const double v373 = double{};
            const double v374 = double{};
            const bool v375 = false;
            const double v376 = double{};
            const double v377 = double{};
            const bool v378 = false;
            const double v379 = double{};
            const double v380 = double{};
            const bool v381 = false;
            const double v382 = double{};
            const double v383 = double{};
            const bool v384 = false;
            const double v385 = double{};
            const double v386 = double{};
            const bool v387 = false;
            const double v388 = double{};
            const double v389 = double{};
            const bool v390 = false;
            const double v391 = double{};
            const double v392 = double{};
            const unsigned v393 = input.m_settings.m_matrix.m_operations[0].m_inputs[0];
            const unsigned v394 = input.m_settings.m_matrix.m_operations[0].m_inputs[1];
            const unsigned v395 = input.m_settings.m_matrix.m_operations[0].m_inputs[2];
            const unsigned v396 = input.m_settings.m_matrix.m_operations[0].m_inputs[3];
            const unsigned v397 = input.m_settings.m_matrix.m_operations[0].m_inputs[4];
            const unsigned v398 = input.m_settings.m_matrix.m_operations[0].m_inputs[5];
            const unsigned char v399 = input.m_settings.m_matrix.m_operations[0].m_rhs;
            const size_t v400 = input.m_settings.m_matrix.m_operations[0].m_target;
            const unsigned v401 = input.m_settings.m_matrix.m_operations[1].m_inputs[0];
            const unsigned v402 = input.m_settings.m_matrix.m_operations[1].m_inputs[1];
            const unsigned v403 = input.m_settings.m_matrix.m_operations[1].m_inputs[2];
            const unsigned v404 = input.m_settings.m_matrix.m_operations[1].m_inputs[3];
            const unsigned v405 = input.m_settings.m_matrix.m_operations[1].m_inputs[4];
            const unsigned v406 = input.m_settings.m_matrix.m_operations[1].m_inputs[5];
            const unsigned char v407 = input.m_settings.m_matrix.m_operations[1].m_rhs;
            const size_t v408 = input.m_settings.m_matrix.m_operations[1].m_target;
            const unsigned v409 = input.m_settings.m_matrix.m_operations[2].m_inputs[0];
            const unsigned v410 = input.m_settings.m_matrix.m_operations[2].m_inputs[1];
            const unsigned v411 = input.m_settings.m_matrix.m_operations[2].m_inputs[2];
            const unsigned v412 = input.m_settings.m_matrix.m_operations[2].m_inputs[3];
            const unsigned v413 = input.m_settings.m_matrix.m_operations[2].m_inputs[4];
            const unsigned v414 = input.m_settings.m_matrix.m_operations[2].m_inputs[5];
            const unsigned char v415 = input.m_settings.m_matrix.m_operations[2].m_rhs;
            const size_t v416 = input.m_settings.m_matrix.m_operations[2].m_target;
            const unsigned v417 = input.m_settings.m_matrix.m_operations[3].m_inputs[0];
            const unsigned v418 = input.m_settings.m_matrix.m_operations[3].m_inputs[1];
            const unsigned v419 = input.m_settings.m_matrix.m_operations[3].m_inputs[2];
            const unsigned v420 = input.m_settings.m_matrix.m_operations[3].m_inputs[3];
            const unsigned v421 = input.m_settings.m_matrix.m_operations[3].m_inputs[4];
            const unsigned v422 = input.m_settings.m_matrix.m_operations[3].m_inputs[5];
            const unsigned char v423 = input.m_settings.m_matrix.m_operations[3].m_rhs;
            const size_t v424 = input.m_settings.m_matrix.m_operations[3].m_target;
            const unsigned v425 = input.m_settings.m_matrix.m_operations[4].m_inputs[0];
            const unsigned v426 = input.m_settings.m_matrix.m_operations[4].m_inputs[1];
            const unsigned v427 = input.m_settings.m_matrix.m_operations[4].m_inputs[2];
            const unsigned v428 = input.m_settings.m_matrix.m_operations[4].m_inputs[3];
            const unsigned v429 = input.m_settings.m_matrix.m_operations[4].m_inputs[4];
            const unsigned v430 = input.m_settings.m_matrix.m_operations[4].m_inputs[5];
            const unsigned char v431 = input.m_settings.m_matrix.m_operations[4].m_rhs;
            const size_t v432 = input.m_settings.m_matrix.m_operations[4].m_target;
            const unsigned v433 = input.m_settings.m_matrix.m_operations[5].m_inputs[0];
            const unsigned v434 = input.m_settings.m_matrix.m_operations[5].m_inputs[1];
            const unsigned v435 = input.m_settings.m_matrix.m_operations[5].m_inputs[2];
            const unsigned v436 = input.m_settings.m_matrix.m_operations[5].m_inputs[3];
            const unsigned v437 = input.m_settings.m_matrix.m_operations[5].m_inputs[4];
            const unsigned v438 = input.m_settings.m_matrix.m_operations[5].m_inputs[5];
            const unsigned char v439 = input.m_settings.m_matrix.m_operations[5].m_rhs;
            const size_t v440 = input.m_settings.m_matrix.m_operations[5].m_target;
            const unsigned v441 = input.m_settings.m_matrix.m_intervals[0];
            const unsigned v442 = input.m_settings.m_matrix.m_intervals[1];
            const unsigned v443 = input.m_settings.m_matrix.m_intervals[2];
            const unsigned char v444 = input.m_settings.m_matrix.m_laneChooser[0].m_lens;
            const unsigned v445 = input.m_settings.m_matrix.m_laneChooser[0].m_baseStrategy;
            const unsigned v446 = input.m_settings.m_matrix.m_laneChooser[0].m_strategy;
            const unsigned char v447 = input.m_settings.m_matrix.m_laneChooser[1].m_lens;
            const unsigned v448 = input.m_settings.m_matrix.m_laneChooser[1].m_baseStrategy;
            const unsigned v449 = input.m_settings.m_matrix.m_laneChooser[1].m_strategy;
            const unsigned char v450 = input.m_settings.m_matrix.m_laneChooser[2].m_lens;
            const unsigned v451 = input.m_settings.m_matrix.m_laneChooser[2].m_baseStrategy;
            const unsigned v452 = input.m_settings.m_matrix.m_laneChooser[2].m_strategy;
            std::array<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, size_t, double>>, 64> v453;
            for (std::size_t v454 = 0; v454 < 64; ++v454)
            {
                std::array<std::tuple<bool, std::tuple<size_t, bool>>, 6> v455;
                for (std::size_t v456 = 0; v456 < 6; ++v456)
                {
                    const bool v457 = (input.m_settings.m_matrix.m_operations[v456].m_inputs[0] == 1u);
                    bool v458;
                    if (v457)
                    {
                        v458 = true;
                    }
                    else
                    {
                        v458 = false;
                    }

                    const bool v459 = !v458;
                    bool v480;
                    if (v459)
                    {
                        v480 = true;
                    }
                    else
                    {
                        const bool v460 = (input.m_settings.m_matrix.m_operations[v456].m_inputs[1] == 1u);
                        bool v461;
                        if (v460)
                        {
                            v461 = true;
                        }
                        else
                        {
                            v461 = false;
                        }

                        const bool v462 = !v461;
                        bool v479;
                        if (v462)
                        {
                            v479 = true;
                        }
                        else
                        {
                            const bool v463 = (input.m_settings.m_matrix.m_operations[v456].m_inputs[2] == 1u);
                            bool v464;
                            if (v463)
                            {
                                v464 = true;
                            }
                            else
                            {
                                v464 = false;
                            }

                            const bool v465 = !v464;
                            bool v478;
                            if (v465)
                            {
                                v478 = true;
                            }
                            else
                            {
                                const bool v466 = (input.m_settings.m_matrix.m_operations[v456].m_inputs[3] == 1u);
                                bool v467;
                                if (v466)
                                {
                                    v467 = true;
                                }
                                else
                                {
                                    v467 = false;
                                }

                                const bool v468 = !v467;
                                bool v477;
                                if (v468)
                                {
                                    v477 = true;
                                }
                                else
                                {
                                    const bool v469 = (input.m_settings.m_matrix.m_operations[v456].m_inputs[4] == 1u);
                                    bool v470;
                                    if (v469)
                                    {
                                        v470 = true;
                                    }
                                    else
                                    {
                                        v470 = false;
                                    }

                                    const bool v471 = !v470;
                                    bool v476;
                                    if (v471)
                                    {
                                        v476 = true;
                                    }
                                    else
                                    {
                                        const bool v472 = (input.m_settings.m_matrix.m_operations[v456].m_inputs[5] == 1u);
                                        bool v473;
                                        if (v472)
                                        {
                                            v473 = true;
                                        }
                                        else
                                        {
                                            v473 = false;
                                        }

                                        const bool v474 = !v473;
                                        bool v475;
                                        if (v474)
                                        {
                                            v475 = true;
                                        }
                                        else
                                        {
                                            v475 = false;
                                        }

                                        v476 = v475;
                                    }

                                    v477 = v476;
                                }

                                v478 = v477;
                            }

                            v479 = v478;
                        }

                        v480 = v479;
                    }

                    const bool v481 = (v480 == true);
                    bool v497;
                    size_t v498;
                    bool v499;
                    if (v481)
                    {
                        [[maybe_unused]] unsigned char loop_v482;
                        loop_v482 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v483 = 0; v483 < 6; ++v483)
                        {
                            bool v490;
                            if (input.m_settings.m_matrix.m_operations[v456].m_inputs[v483] == 0u)
                            {
                                const unsigned char v484 = static_cast<unsigned char>(v454);
                                const bool v485 = (((static_cast<unsigned long long>(v484) >> v483) & 1u) != 0);
                                const bool v486 = !v485;
                                v490 = v486;
                            }
                            else
                            {
                                bool v489;
                                if (input.m_settings.m_matrix.m_operations[v456].m_inputs[v483] == 1u)
                                {
                                    v489 = false;
                                }
                                else
                                {
                                    const unsigned char v487 = static_cast<unsigned char>(v454);
                                    const bool v488 = (((static_cast<unsigned long long>(v487) >> v483) & 1u) != 0);
                                    v489 = v488;
                                }

                                v490 = v489;
                            }

                            const bool v491 = (v490 == true);
                            unsigned char v495;
                            if (v491)
                            {
                                const size_t v492 = static_cast<size_t>(loop_v482);
                                const size_t v493 = (static_cast<size_t>(v492) + static_cast<size_t>(1));
                                const unsigned char v494 = static_cast<unsigned char>((static_cast<unsigned long long>(v493)) & 127ULL);
                                v495 = v494;
                            }
                            else
                            {
                                v495 = loop_v482;
                            }

                            loop_v482 = v495;
                        }

                        const size_t v496 = static_cast<size_t>(loop_v482);
                        v497 = true;
                        v498 = input.m_settings.m_matrix.m_operations[v456].m_target;
                        v499 = ((((input.m_settings.m_matrix.m_operations[v456].m_rhs) >> v496) & 1u) != 0);
                    }
                    else
                    {
                        v497 = false;
                        v498 = size_t{};
                        v499 = bool{};
                    }

                    std::get<0>(v455[v456]) = v497;
                    std::get<0>(std::get<1>(v455[v456])) = v498;
                    std::get<1>(std::get<1>(v455[v456])) = v499;
                }

                std::array<std::uint8_t, 3> v500;
                for (std::size_t v501 = 0; v501 < 3; ++v501)
                {
                    [[maybe_unused]] unsigned char loop_v502;
                    loop_v502 = static_cast<unsigned char>(0ULL);
                    for (std::size_t v503 = 0; v503 < 6; ++v503)
                    {
                        bool v507;
                        if (std::get<0>(v455[v503]))
                        {
                            const bool v504 = (std::get<0>(std::get<1>(v455[v503])) == v501);
                            bool v505;
                            if (v504)
                            {
                                v505 = true;
                            }
                            else
                            {
                                v505 = false;
                            }

                            bool v506;
                            if (v505)
                            {
                                v506 = std::get<1>(std::get<1>(v455[v503]));
                            }
                            else
                            {
                                v506 = false;
                            }

                            v507 = v506;
                        }
                        else
                        {
                            v507 = false;
                        }

                        const bool v508 = (v507 == true);
                        unsigned char v512;
                        if (v508)
                        {
                            const size_t v509 = static_cast<size_t>(loop_v502);
                            const size_t v510 = (static_cast<size_t>(v509) + static_cast<size_t>(1));
                            const unsigned char v511 = static_cast<unsigned char>((static_cast<unsigned long long>(v510)) & 127ULL);
                            v512 = v511;
                        }
                        else
                        {
                            v512 = loop_v502;
                        }

                        loop_v502 = v512;
                    }

                    const size_t v513 = static_cast<size_t>(loop_v502);
                    const std::uint8_t v514 = static_cast<std::uint8_t>(v513);
                    v500[v501] = v514;
                }

                std::array<std::uint8_t, 3> v515;
                for (std::size_t v516 = 0; v516 < 3; ++v516)
                {
                    [[maybe_unused]] unsigned char loop_v517;
                    loop_v517 = static_cast<unsigned char>(0ULL);
                    for (std::size_t v518 = 0; v518 < 6; ++v518)
                    {
                        bool v521;
                        if (std::get<0>(v455[v518]))
                        {
                            const bool v519 = (std::get<0>(std::get<1>(v455[v518])) == v516);
                            bool v520;
                            if (v519)
                            {
                                v520 = true;
                            }
                            else
                            {
                                v520 = false;
                            }

                            v521 = v520;
                        }
                        else
                        {
                            v521 = false;
                        }

                        const bool v522 = (v521 == true);
                        unsigned char v526;
                        if (v522)
                        {
                            const size_t v523 = static_cast<size_t>(loop_v517);
                            const size_t v524 = (static_cast<size_t>(v523) + static_cast<size_t>(1));
                            const unsigned char v525 = static_cast<unsigned char>((static_cast<unsigned long long>(v524)) & 127ULL);
                            v526 = v525;
                        }
                        else
                        {
                            v526 = loop_v517;
                        }

                        loop_v517 = v526;
                    }

                    const size_t v527 = static_cast<size_t>(loop_v517);
                    const std::uint8_t v528 = static_cast<std::uint8_t>(v527);
                    v515[v516] = v528;
                }

                unsigned v531;
                if (std::get<0>(v455[0]))
                {
                    const bool v529 = (std::get<1>(std::get<1>(v455[0])) == true);
                    unsigned v530;
                    if (v529)
                    {
                        v530 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[0]))];
                    }
                    else
                    {
                        v530 = 0u;
                    }

                    v531 = v530;
                }
                else
                {
                    v531 = 0u;
                }

                size_t v563;
                size_t v564;
                if (v531 == 0u)
                {
                    v563 = 1;
                    v564 = 1;
                }
                else
                {
                    size_t v559;
                    size_t v560;
                    if (v531 == 1u)
                    {
                        v559 = 1;
                        v560 = 1;
                    }
                    else
                    {
                        size_t v556;
                        size_t v557;
                        if (v531 == 2u)
                        {
                            v556 = 3;
                            v557 = 2;
                        }
                        else
                        {
                            size_t v553;
                            size_t v554;
                            if (v531 == 3u)
                            {
                                v553 = 5;
                                v554 = 4;
                            }
                            else
                            {
                                size_t v550;
                                size_t v551;
                                if (v531 == 4u)
                                {
                                    v550 = 4;
                                    v551 = 3;
                                }
                                else
                                {
                                    size_t v547;
                                    size_t v548;
                                    if (v531 == 5u)
                                    {
                                        v547 = 6;
                                        v548 = 5;
                                    }
                                    else
                                    {
                                        size_t v544;
                                        size_t v545;
                                        if (v531 == 6u)
                                        {
                                            v544 = 9;
                                            v545 = 8;
                                        }
                                        else
                                        {
                                            size_t v541;
                                            size_t v542;
                                            if (v531 == 7u)
                                            {
                                                v541 = 16;
                                                v542 = 15;
                                            }
                                            else
                                            {
                                                size_t v538;
                                                size_t v539;
                                                if (v531 == 8u)
                                                {
                                                    v538 = 7;
                                                    v539 = 4;
                                                }
                                                else
                                                {
                                                    size_t v535;
                                                    size_t v536;
                                                    if (v531 == 9u)
                                                    {
                                                        v535 = 11;
                                                        v536 = 8;
                                                    }
                                                    else
                                                    {
                                                        size_t v532;
                                                        size_t v533;
                                                        if (v531 == 10u)
                                                        {
                                                            v532 = 13;
                                                            v533 = 8;
                                                        }
                                                        else
                                                        {
                                                            v532 = 31;
                                                            v533 = 16;
                                                        }

                                                        v535 = v532;
                                                        v536 = v533;
                                                    }

                                                    v538 = v535;
                                                    v539 = v536;
                                                }

                                                v541 = v538;
                                                v542 = v539;
                                            }

                                            v544 = v541;
                                            v545 = v542;
                                        }

                                        v547 = v544;
                                        v548 = v545;
                                    }

                                    v550 = v547;
                                    v551 = v548;
                                }

                                v553 = v550;
                                v554 = v551;
                            }

                            v556 = v553;
                            v557 = v554;
                        }

                        v559 = v556;
                        v560 = v557;
                    }

                    v563 = v559;
                    v564 = v560;
                }

                unsigned v569;
                if (std::get<0>(v455[1]))
                {
                    const bool v567 = (std::get<1>(std::get<1>(v455[1])) == true);
                    unsigned v568;
                    if (v567)
                    {
                        v568 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[1]))];
                    }
                    else
                    {
                        v568 = 0u;
                    }

                    v569 = v568;
                }
                else
                {
                    v569 = 0u;
                }

                size_t v601;
                size_t v602;
                if (v569 == 0u)
                {
                    v601 = 1;
                    v602 = 1;
                }
                else
                {
                    size_t v597;
                    size_t v598;
                    if (v569 == 1u)
                    {
                        v597 = 1;
                        v598 = 1;
                    }
                    else
                    {
                        size_t v594;
                        size_t v595;
                        if (v569 == 2u)
                        {
                            v594 = 3;
                            v595 = 2;
                        }
                        else
                        {
                            size_t v591;
                            size_t v592;
                            if (v569 == 3u)
                            {
                                v591 = 5;
                                v592 = 4;
                            }
                            else
                            {
                                size_t v588;
                                size_t v589;
                                if (v569 == 4u)
                                {
                                    v588 = 4;
                                    v589 = 3;
                                }
                                else
                                {
                                    size_t v585;
                                    size_t v586;
                                    if (v569 == 5u)
                                    {
                                        v585 = 6;
                                        v586 = 5;
                                    }
                                    else
                                    {
                                        size_t v582;
                                        size_t v583;
                                        if (v569 == 6u)
                                        {
                                            v582 = 9;
                                            v583 = 8;
                                        }
                                        else
                                        {
                                            size_t v579;
                                            size_t v580;
                                            if (v569 == 7u)
                                            {
                                                v579 = 16;
                                                v580 = 15;
                                            }
                                            else
                                            {
                                                size_t v576;
                                                size_t v577;
                                                if (v569 == 8u)
                                                {
                                                    v576 = 7;
                                                    v577 = 4;
                                                }
                                                else
                                                {
                                                    size_t v573;
                                                    size_t v574;
                                                    if (v569 == 9u)
                                                    {
                                                        v573 = 11;
                                                        v574 = 8;
                                                    }
                                                    else
                                                    {
                                                        size_t v570;
                                                        size_t v571;
                                                        if (v569 == 10u)
                                                        {
                                                            v570 = 13;
                                                            v571 = 8;
                                                        }
                                                        else
                                                        {
                                                            v570 = 31;
                                                            v571 = 16;
                                                        }

                                                        v573 = v570;
                                                        v574 = v571;
                                                    }

                                                    v576 = v573;
                                                    v577 = v574;
                                                }

                                                v579 = v576;
                                                v580 = v577;
                                            }

                                            v582 = v579;
                                            v583 = v580;
                                        }

                                        v585 = v582;
                                        v586 = v583;
                                    }

                                    v588 = v585;
                                    v589 = v586;
                                }

                                v591 = v588;
                                v592 = v589;
                            }

                            v594 = v591;
                            v595 = v592;
                        }

                        v597 = v594;
                        v598 = v595;
                    }

                    v601 = v597;
                    v602 = v598;
                }

                const size_t v605 = (static_cast<size_t>(v563) * static_cast<size_t>(v601));
                const size_t v606 = (static_cast<size_t>(v564) * static_cast<size_t>(v602));
                const size_t v607 = (static_cast<size_t>(v606) + static_cast<size_t>(v606));
                unsigned v610;
                if (std::get<0>(v455[0]))
                {
                    const bool v608 = (std::get<1>(std::get<1>(v455[0])) == true);
                    unsigned v609;
                    if (v608)
                    {
                        v609 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[0]))];
                    }
                    else
                    {
                        v609 = 0u;
                    }

                    v610 = v609;
                }
                else
                {
                    v610 = 0u;
                }

                size_t v644;
                if (v610 == 0u)
                {
                    v644 = 0;
                }
                else
                {
                    size_t v640;
                    if (v610 == 1u)
                    {
                        v640 = 1;
                    }
                    else
                    {
                        if (v610 == 2u)
                        {
                        }
                        else
                        {
                            if (v610 == 3u)
                            {
                            }
                            else
                            {
                                if (v610 == 4u)
                                {
                                }
                                else
                                {
                                    if (v610 == 5u)
                                    {
                                    }
                                    else
                                    {
                                        if (v610 == 6u)
                                        {
                                        }
                                        else
                                        {
                                            if (v610 == 7u)
                                            {
                                            }
                                            else
                                            {
                                                if (v610 == 8u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v610 == 9u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v610 == 10u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                        }

                        v640 = 0;
                    }

                    v644 = v640;
                }

                unsigned v648;
                if (std::get<0>(v455[1]))
                {
                    const bool v646 = (std::get<1>(std::get<1>(v455[1])) == true);
                    unsigned v647;
                    if (v646)
                    {
                        v647 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[1]))];
                    }
                    else
                    {
                        v647 = 0u;
                    }

                    v648 = v647;
                }
                else
                {
                    v648 = 0u;
                }

                size_t v682;
                if (v648 == 0u)
                {
                    v682 = 0;
                }
                else
                {
                    size_t v678;
                    if (v648 == 1u)
                    {
                        v678 = 1;
                    }
                    else
                    {
                        if (v648 == 2u)
                        {
                        }
                        else
                        {
                            if (v648 == 3u)
                            {
                            }
                            else
                            {
                                if (v648 == 4u)
                                {
                                }
                                else
                                {
                                    if (v648 == 5u)
                                    {
                                    }
                                    else
                                    {
                                        if (v648 == 6u)
                                        {
                                        }
                                        else
                                        {
                                            if (v648 == 7u)
                                            {
                                            }
                                            else
                                            {
                                                if (v648 == 8u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v648 == 9u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v648 == 10u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                        }

                        v678 = 0;
                    }

                    v682 = v678;
                }

                const size_t v684 = (static_cast<size_t>(v644) + static_cast<size_t>(v682));
                unsigned v687;
                if (std::get<0>(v455[0]))
                {
                    const bool v685 = (std::get<1>(std::get<1>(v455[0])) == true);
                    unsigned v686;
                    if (v685)
                    {
                        v686 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[0]))];
                    }
                    else
                    {
                        v686 = 0u;
                    }

                    v687 = v686;
                }
                else
                {
                    v687 = 0u;
                }

                double v722;
                if (v687 == 0u)
                {
                    v722 = 0.0;
                }
                else
                {
                    double v718;
                    if (v687 == 1u)
                    {
                        v718 = 0.0;
                    }
                    else
                    {
                        double v714;
                        if (v687 == 2u)
                        {
                            v714 = 0x12b803473f7ad1p-53;
                        }
                        else
                        {
                            double v711;
                            if (v687 == 3u)
                            {
                                v711 = 0x149a784bcd1b8bp-54;
                            }
                            else
                            {
                                double v708;
                                if (v687 == 4u)
                                {
                                    v708 = 0x1a8ff971810a5ep-54;
                                }
                                else
                                {
                                    double v705;
                                    if (v687 == 5u)
                                    {
                                        v705 = 0x10d58e42b1da17p-54;
                                    }
                                    else
                                    {
                                        double v702;
                                        if (v687 == 6u)
                                        {
                                            v702 = 0x15c01a39fbd688p-55;
                                        }
                                        else
                                        {
                                            double v699;
                                            if (v687 == 7u)
                                            {
                                                v699 = 0x17d60496cfbb4cp-56;
                                            }
                                            else
                                            {
                                                double v696;
                                                if (v687 == 8u)
                                                {
                                                    v696 = 0x19d5d9fd5010b3p-53;
                                                }
                                                else
                                                {
                                                    double v693;
                                                    if (v687 == 9u)
                                                    {
                                                        v693 = 0x1d6753e032ea0fp-54;
                                                    }
                                                    else
                                                    {
                                                        double v690;
                                                        if (v687 == 10u)
                                                        {
                                                            v690 = 0x166a008e4788ccp-53;
                                                        }
                                                        else
                                                        {
                                                            v690 = 0x1e88c6b3626a73p-53;
                                                        }

                                                        v693 = v690;
                                                    }

                                                    v696 = v693;
                                                }

                                                v699 = v696;
                                            }

                                            v702 = v699;
                                        }

                                        v705 = v702;
                                    }

                                    v708 = v705;
                                }

                                v711 = v708;
                            }

                            v714 = v711;
                        }

                        v718 = v714;
                    }

                    v722 = v718;
                }

                unsigned v725;
                if (std::get<0>(v455[1]))
                {
                    const bool v723 = (std::get<1>(std::get<1>(v455[1])) == true);
                    unsigned v724;
                    if (v723)
                    {
                        v724 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[1]))];
                    }
                    else
                    {
                        v724 = 0u;
                    }

                    v725 = v724;
                }
                else
                {
                    v725 = 0u;
                }

                double v760;
                if (v725 == 0u)
                {
                    v760 = 0.0;
                }
                else
                {
                    double v756;
                    if (v725 == 1u)
                    {
                        v756 = 0.0;
                    }
                    else
                    {
                        double v752;
                        if (v725 == 2u)
                        {
                            v752 = 0x12b803473f7ad1p-53;
                        }
                        else
                        {
                            double v749;
                            if (v725 == 3u)
                            {
                                v749 = 0x149a784bcd1b8bp-54;
                            }
                            else
                            {
                                double v746;
                                if (v725 == 4u)
                                {
                                    v746 = 0x1a8ff971810a5ep-54;
                                }
                                else
                                {
                                    double v743;
                                    if (v725 == 5u)
                                    {
                                        v743 = 0x10d58e42b1da17p-54;
                                    }
                                    else
                                    {
                                        double v740;
                                        if (v725 == 6u)
                                        {
                                            v740 = 0x15c01a39fbd688p-55;
                                        }
                                        else
                                        {
                                            double v737;
                                            if (v725 == 7u)
                                            {
                                                v737 = 0x17d60496cfbb4cp-56;
                                            }
                                            else
                                            {
                                                double v734;
                                                if (v725 == 8u)
                                                {
                                                    v734 = 0x19d5d9fd5010b3p-53;
                                                }
                                                else
                                                {
                                                    double v731;
                                                    if (v725 == 9u)
                                                    {
                                                        v731 = 0x1d6753e032ea0fp-54;
                                                    }
                                                    else
                                                    {
                                                        double v728;
                                                        if (v725 == 10u)
                                                        {
                                                            v728 = 0x166a008e4788ccp-53;
                                                        }
                                                        else
                                                        {
                                                            v728 = 0x1e88c6b3626a73p-53;
                                                        }

                                                        v731 = v728;
                                                    }

                                                    v734 = v731;
                                                }

                                                v737 = v734;
                                            }

                                            v740 = v737;
                                        }

                                        v743 = v740;
                                    }

                                    v746 = v743;
                                }

                                v749 = v746;
                            }

                            v752 = v749;
                        }

                        v756 = v752;
                    }

                    v760 = v756;
                }

                const double v761 = (v722 + v760);
                const bool v762 = (v607 <= v605);
                size_t v769;
                size_t v770;
                double v771;
                if (v762)
                {
                    const size_t v763 = (static_cast<size_t>(v684) + static_cast<size_t>(1));
                    const bool v764 = (v605 == v607);
                    bool v765;
                    if (v764)
                    {
                        v765 = true;
                    }
                    else
                    {
                        v765 = false;
                    }

                    const bool v766 = (v765 == true);
                    double v768;
                    if (v766)
                    {
                        v768 = 0.0;
                    }
                    else
                    {
                        const double v767 = (v761 - 1.0);
                        v768 = v767;
                    }

                    v769 = v607;
                    v770 = v763;
                    v771 = v768;
                }
                else
                {
                    v769 = v606;
                    v770 = v684;
                    v771 = v761;
                }

                unsigned v774;
                if (std::get<0>(v455[2]))
                {
                    const bool v772 = (std::get<1>(std::get<1>(v455[2])) == true);
                    unsigned v773;
                    if (v772)
                    {
                        v773 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[2]))];
                    }
                    else
                    {
                        v773 = 0u;
                    }

                    v774 = v773;
                }
                else
                {
                    v774 = 0u;
                }

                size_t v806;
                size_t v807;
                if (v774 == 0u)
                {
                    v806 = 1;
                    v807 = 1;
                }
                else
                {
                    size_t v802;
                    size_t v803;
                    if (v774 == 1u)
                    {
                        v802 = 1;
                        v803 = 1;
                    }
                    else
                    {
                        size_t v799;
                        size_t v800;
                        if (v774 == 2u)
                        {
                            v799 = 3;
                            v800 = 2;
                        }
                        else
                        {
                            size_t v796;
                            size_t v797;
                            if (v774 == 3u)
                            {
                                v796 = 5;
                                v797 = 4;
                            }
                            else
                            {
                                size_t v793;
                                size_t v794;
                                if (v774 == 4u)
                                {
                                    v793 = 4;
                                    v794 = 3;
                                }
                                else
                                {
                                    size_t v790;
                                    size_t v791;
                                    if (v774 == 5u)
                                    {
                                        v790 = 6;
                                        v791 = 5;
                                    }
                                    else
                                    {
                                        size_t v787;
                                        size_t v788;
                                        if (v774 == 6u)
                                        {
                                            v787 = 9;
                                            v788 = 8;
                                        }
                                        else
                                        {
                                            size_t v784;
                                            size_t v785;
                                            if (v774 == 7u)
                                            {
                                                v784 = 16;
                                                v785 = 15;
                                            }
                                            else
                                            {
                                                size_t v781;
                                                size_t v782;
                                                if (v774 == 8u)
                                                {
                                                    v781 = 7;
                                                    v782 = 4;
                                                }
                                                else
                                                {
                                                    size_t v778;
                                                    size_t v779;
                                                    if (v774 == 9u)
                                                    {
                                                        v778 = 11;
                                                        v779 = 8;
                                                    }
                                                    else
                                                    {
                                                        size_t v775;
                                                        size_t v776;
                                                        if (v774 == 10u)
                                                        {
                                                            v775 = 13;
                                                            v776 = 8;
                                                        }
                                                        else
                                                        {
                                                            v775 = 31;
                                                            v776 = 16;
                                                        }

                                                        v778 = v775;
                                                        v779 = v776;
                                                    }

                                                    v781 = v778;
                                                    v782 = v779;
                                                }

                                                v784 = v781;
                                                v785 = v782;
                                            }

                                            v787 = v784;
                                            v788 = v785;
                                        }

                                        v790 = v787;
                                        v791 = v788;
                                    }

                                    v793 = v790;
                                    v794 = v791;
                                }

                                v796 = v793;
                                v797 = v794;
                            }

                            v799 = v796;
                            v800 = v797;
                        }

                        v802 = v799;
                        v803 = v800;
                    }

                    v806 = v802;
                    v807 = v803;
                }

                unsigned v812;
                if (std::get<0>(v455[3]))
                {
                    const bool v810 = (std::get<1>(std::get<1>(v455[3])) == true);
                    unsigned v811;
                    if (v810)
                    {
                        v811 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[3]))];
                    }
                    else
                    {
                        v811 = 0u;
                    }

                    v812 = v811;
                }
                else
                {
                    v812 = 0u;
                }

                size_t v844;
                size_t v845;
                if (v812 == 0u)
                {
                    v844 = 1;
                    v845 = 1;
                }
                else
                {
                    size_t v840;
                    size_t v841;
                    if (v812 == 1u)
                    {
                        v840 = 1;
                        v841 = 1;
                    }
                    else
                    {
                        size_t v837;
                        size_t v838;
                        if (v812 == 2u)
                        {
                            v837 = 3;
                            v838 = 2;
                        }
                        else
                        {
                            size_t v834;
                            size_t v835;
                            if (v812 == 3u)
                            {
                                v834 = 5;
                                v835 = 4;
                            }
                            else
                            {
                                size_t v831;
                                size_t v832;
                                if (v812 == 4u)
                                {
                                    v831 = 4;
                                    v832 = 3;
                                }
                                else
                                {
                                    size_t v828;
                                    size_t v829;
                                    if (v812 == 5u)
                                    {
                                        v828 = 6;
                                        v829 = 5;
                                    }
                                    else
                                    {
                                        size_t v825;
                                        size_t v826;
                                        if (v812 == 6u)
                                        {
                                            v825 = 9;
                                            v826 = 8;
                                        }
                                        else
                                        {
                                            size_t v822;
                                            size_t v823;
                                            if (v812 == 7u)
                                            {
                                                v822 = 16;
                                                v823 = 15;
                                            }
                                            else
                                            {
                                                size_t v819;
                                                size_t v820;
                                                if (v812 == 8u)
                                                {
                                                    v819 = 7;
                                                    v820 = 4;
                                                }
                                                else
                                                {
                                                    size_t v816;
                                                    size_t v817;
                                                    if (v812 == 9u)
                                                    {
                                                        v816 = 11;
                                                        v817 = 8;
                                                    }
                                                    else
                                                    {
                                                        size_t v813;
                                                        size_t v814;
                                                        if (v812 == 10u)
                                                        {
                                                            v813 = 13;
                                                            v814 = 8;
                                                        }
                                                        else
                                                        {
                                                            v813 = 31;
                                                            v814 = 16;
                                                        }

                                                        v816 = v813;
                                                        v817 = v814;
                                                    }

                                                    v819 = v816;
                                                    v820 = v817;
                                                }

                                                v822 = v819;
                                                v823 = v820;
                                            }

                                            v825 = v822;
                                            v826 = v823;
                                        }

                                        v828 = v825;
                                        v829 = v826;
                                    }

                                    v831 = v828;
                                    v832 = v829;
                                }

                                v834 = v831;
                                v835 = v832;
                            }

                            v837 = v834;
                            v838 = v835;
                        }

                        v840 = v837;
                        v841 = v838;
                    }

                    v844 = v840;
                    v845 = v841;
                }

                const size_t v848 = (static_cast<size_t>(v806) * static_cast<size_t>(v844));
                const size_t v849 = (static_cast<size_t>(v807) * static_cast<size_t>(v845));
                const size_t v850 = (static_cast<size_t>(v849) + static_cast<size_t>(v849));
                unsigned v853;
                if (std::get<0>(v455[2]))
                {
                    const bool v851 = (std::get<1>(std::get<1>(v455[2])) == true);
                    unsigned v852;
                    if (v851)
                    {
                        v852 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[2]))];
                    }
                    else
                    {
                        v852 = 0u;
                    }

                    v853 = v852;
                }
                else
                {
                    v853 = 0u;
                }

                size_t v887;
                if (v853 == 0u)
                {
                    v887 = 0;
                }
                else
                {
                    size_t v883;
                    if (v853 == 1u)
                    {
                        v883 = 1;
                    }
                    else
                    {
                        if (v853 == 2u)
                        {
                        }
                        else
                        {
                            if (v853 == 3u)
                            {
                            }
                            else
                            {
                                if (v853 == 4u)
                                {
                                }
                                else
                                {
                                    if (v853 == 5u)
                                    {
                                    }
                                    else
                                    {
                                        if (v853 == 6u)
                                        {
                                        }
                                        else
                                        {
                                            if (v853 == 7u)
                                            {
                                            }
                                            else
                                            {
                                                if (v853 == 8u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v853 == 9u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v853 == 10u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                        }

                        v883 = 0;
                    }

                    v887 = v883;
                }

                unsigned v891;
                if (std::get<0>(v455[3]))
                {
                    const bool v889 = (std::get<1>(std::get<1>(v455[3])) == true);
                    unsigned v890;
                    if (v889)
                    {
                        v890 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[3]))];
                    }
                    else
                    {
                        v890 = 0u;
                    }

                    v891 = v890;
                }
                else
                {
                    v891 = 0u;
                }

                size_t v925;
                if (v891 == 0u)
                {
                    v925 = 0;
                }
                else
                {
                    size_t v921;
                    if (v891 == 1u)
                    {
                        v921 = 1;
                    }
                    else
                    {
                        if (v891 == 2u)
                        {
                        }
                        else
                        {
                            if (v891 == 3u)
                            {
                            }
                            else
                            {
                                if (v891 == 4u)
                                {
                                }
                                else
                                {
                                    if (v891 == 5u)
                                    {
                                    }
                                    else
                                    {
                                        if (v891 == 6u)
                                        {
                                        }
                                        else
                                        {
                                            if (v891 == 7u)
                                            {
                                            }
                                            else
                                            {
                                                if (v891 == 8u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v891 == 9u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v891 == 10u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                        }

                        v921 = 0;
                    }

                    v925 = v921;
                }

                const size_t v927 = (static_cast<size_t>(v887) + static_cast<size_t>(v925));
                unsigned v930;
                if (std::get<0>(v455[2]))
                {
                    const bool v928 = (std::get<1>(std::get<1>(v455[2])) == true);
                    unsigned v929;
                    if (v928)
                    {
                        v929 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[2]))];
                    }
                    else
                    {
                        v929 = 0u;
                    }

                    v930 = v929;
                }
                else
                {
                    v930 = 0u;
                }

                double v965;
                if (v930 == 0u)
                {
                    v965 = 0.0;
                }
                else
                {
                    double v961;
                    if (v930 == 1u)
                    {
                        v961 = 0.0;
                    }
                    else
                    {
                        double v957;
                        if (v930 == 2u)
                        {
                            v957 = 0x12b803473f7ad1p-53;
                        }
                        else
                        {
                            double v954;
                            if (v930 == 3u)
                            {
                                v954 = 0x149a784bcd1b8bp-54;
                            }
                            else
                            {
                                double v951;
                                if (v930 == 4u)
                                {
                                    v951 = 0x1a8ff971810a5ep-54;
                                }
                                else
                                {
                                    double v948;
                                    if (v930 == 5u)
                                    {
                                        v948 = 0x10d58e42b1da17p-54;
                                    }
                                    else
                                    {
                                        double v945;
                                        if (v930 == 6u)
                                        {
                                            v945 = 0x15c01a39fbd688p-55;
                                        }
                                        else
                                        {
                                            double v942;
                                            if (v930 == 7u)
                                            {
                                                v942 = 0x17d60496cfbb4cp-56;
                                            }
                                            else
                                            {
                                                double v939;
                                                if (v930 == 8u)
                                                {
                                                    v939 = 0x19d5d9fd5010b3p-53;
                                                }
                                                else
                                                {
                                                    double v936;
                                                    if (v930 == 9u)
                                                    {
                                                        v936 = 0x1d6753e032ea0fp-54;
                                                    }
                                                    else
                                                    {
                                                        double v933;
                                                        if (v930 == 10u)
                                                        {
                                                            v933 = 0x166a008e4788ccp-53;
                                                        }
                                                        else
                                                        {
                                                            v933 = 0x1e88c6b3626a73p-53;
                                                        }

                                                        v936 = v933;
                                                    }

                                                    v939 = v936;
                                                }

                                                v942 = v939;
                                            }

                                            v945 = v942;
                                        }

                                        v948 = v945;
                                    }

                                    v951 = v948;
                                }

                                v954 = v951;
                            }

                            v957 = v954;
                        }

                        v961 = v957;
                    }

                    v965 = v961;
                }

                unsigned v968;
                if (std::get<0>(v455[3]))
                {
                    const bool v966 = (std::get<1>(std::get<1>(v455[3])) == true);
                    unsigned v967;
                    if (v966)
                    {
                        v967 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[3]))];
                    }
                    else
                    {
                        v967 = 0u;
                    }

                    v968 = v967;
                }
                else
                {
                    v968 = 0u;
                }

                double v1003;
                if (v968 == 0u)
                {
                    v1003 = 0.0;
                }
                else
                {
                    double v999;
                    if (v968 == 1u)
                    {
                        v999 = 0.0;
                    }
                    else
                    {
                        double v995;
                        if (v968 == 2u)
                        {
                            v995 = 0x12b803473f7ad1p-53;
                        }
                        else
                        {
                            double v992;
                            if (v968 == 3u)
                            {
                                v992 = 0x149a784bcd1b8bp-54;
                            }
                            else
                            {
                                double v989;
                                if (v968 == 4u)
                                {
                                    v989 = 0x1a8ff971810a5ep-54;
                                }
                                else
                                {
                                    double v986;
                                    if (v968 == 5u)
                                    {
                                        v986 = 0x10d58e42b1da17p-54;
                                    }
                                    else
                                    {
                                        double v983;
                                        if (v968 == 6u)
                                        {
                                            v983 = 0x15c01a39fbd688p-55;
                                        }
                                        else
                                        {
                                            double v980;
                                            if (v968 == 7u)
                                            {
                                                v980 = 0x17d60496cfbb4cp-56;
                                            }
                                            else
                                            {
                                                double v977;
                                                if (v968 == 8u)
                                                {
                                                    v977 = 0x19d5d9fd5010b3p-53;
                                                }
                                                else
                                                {
                                                    double v974;
                                                    if (v968 == 9u)
                                                    {
                                                        v974 = 0x1d6753e032ea0fp-54;
                                                    }
                                                    else
                                                    {
                                                        double v971;
                                                        if (v968 == 10u)
                                                        {
                                                            v971 = 0x166a008e4788ccp-53;
                                                        }
                                                        else
                                                        {
                                                            v971 = 0x1e88c6b3626a73p-53;
                                                        }

                                                        v974 = v971;
                                                    }

                                                    v977 = v974;
                                                }

                                                v980 = v977;
                                            }

                                            v983 = v980;
                                        }

                                        v986 = v983;
                                    }

                                    v989 = v986;
                                }

                                v992 = v989;
                            }

                            v995 = v992;
                        }

                        v999 = v995;
                    }

                    v1003 = v999;
                }

                const double v1004 = (v965 + v1003);
                const bool v1005 = (v850 <= v848);
                size_t v1012;
                size_t v1013;
                double v1014;
                if (v1005)
                {
                    const size_t v1006 = (static_cast<size_t>(v927) + static_cast<size_t>(1));
                    const bool v1007 = (v848 == v850);
                    bool v1008;
                    if (v1007)
                    {
                        v1008 = true;
                    }
                    else
                    {
                        v1008 = false;
                    }

                    const bool v1009 = (v1008 == true);
                    double v1011;
                    if (v1009)
                    {
                        v1011 = 0.0;
                    }
                    else
                    {
                        const double v1010 = (v1004 - 1.0);
                        v1011 = v1010;
                    }

                    v1012 = v850;
                    v1013 = v1006;
                    v1014 = v1011;
                }
                else
                {
                    v1012 = v849;
                    v1013 = v927;
                    v1014 = v1004;
                }

                unsigned v1017;
                if (std::get<0>(v455[4]))
                {
                    const bool v1015 = (std::get<1>(std::get<1>(v455[4])) == true);
                    unsigned v1016;
                    if (v1015)
                    {
                        v1016 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[4]))];
                    }
                    else
                    {
                        v1016 = 0u;
                    }

                    v1017 = v1016;
                }
                else
                {
                    v1017 = 0u;
                }

                size_t v1049;
                size_t v1050;
                if (v1017 == 0u)
                {
                    v1049 = 1;
                    v1050 = 1;
                }
                else
                {
                    size_t v1045;
                    size_t v1046;
                    if (v1017 == 1u)
                    {
                        v1045 = 1;
                        v1046 = 1;
                    }
                    else
                    {
                        size_t v1042;
                        size_t v1043;
                        if (v1017 == 2u)
                        {
                            v1042 = 3;
                            v1043 = 2;
                        }
                        else
                        {
                            size_t v1039;
                            size_t v1040;
                            if (v1017 == 3u)
                            {
                                v1039 = 5;
                                v1040 = 4;
                            }
                            else
                            {
                                size_t v1036;
                                size_t v1037;
                                if (v1017 == 4u)
                                {
                                    v1036 = 4;
                                    v1037 = 3;
                                }
                                else
                                {
                                    size_t v1033;
                                    size_t v1034;
                                    if (v1017 == 5u)
                                    {
                                        v1033 = 6;
                                        v1034 = 5;
                                    }
                                    else
                                    {
                                        size_t v1030;
                                        size_t v1031;
                                        if (v1017 == 6u)
                                        {
                                            v1030 = 9;
                                            v1031 = 8;
                                        }
                                        else
                                        {
                                            size_t v1027;
                                            size_t v1028;
                                            if (v1017 == 7u)
                                            {
                                                v1027 = 16;
                                                v1028 = 15;
                                            }
                                            else
                                            {
                                                size_t v1024;
                                                size_t v1025;
                                                if (v1017 == 8u)
                                                {
                                                    v1024 = 7;
                                                    v1025 = 4;
                                                }
                                                else
                                                {
                                                    size_t v1021;
                                                    size_t v1022;
                                                    if (v1017 == 9u)
                                                    {
                                                        v1021 = 11;
                                                        v1022 = 8;
                                                    }
                                                    else
                                                    {
                                                        size_t v1018;
                                                        size_t v1019;
                                                        if (v1017 == 10u)
                                                        {
                                                            v1018 = 13;
                                                            v1019 = 8;
                                                        }
                                                        else
                                                        {
                                                            v1018 = 31;
                                                            v1019 = 16;
                                                        }

                                                        v1021 = v1018;
                                                        v1022 = v1019;
                                                    }

                                                    v1024 = v1021;
                                                    v1025 = v1022;
                                                }

                                                v1027 = v1024;
                                                v1028 = v1025;
                                            }

                                            v1030 = v1027;
                                            v1031 = v1028;
                                        }

                                        v1033 = v1030;
                                        v1034 = v1031;
                                    }

                                    v1036 = v1033;
                                    v1037 = v1034;
                                }

                                v1039 = v1036;
                                v1040 = v1037;
                            }

                            v1042 = v1039;
                            v1043 = v1040;
                        }

                        v1045 = v1042;
                        v1046 = v1043;
                    }

                    v1049 = v1045;
                    v1050 = v1046;
                }

                unsigned v1055;
                if (std::get<0>(v455[5]))
                {
                    const bool v1053 = (std::get<1>(std::get<1>(v455[5])) == true);
                    unsigned v1054;
                    if (v1053)
                    {
                        v1054 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[5]))];
                    }
                    else
                    {
                        v1054 = 0u;
                    }

                    v1055 = v1054;
                }
                else
                {
                    v1055 = 0u;
                }

                size_t v1087;
                size_t v1088;
                if (v1055 == 0u)
                {
                    v1087 = 1;
                    v1088 = 1;
                }
                else
                {
                    size_t v1083;
                    size_t v1084;
                    if (v1055 == 1u)
                    {
                        v1083 = 1;
                        v1084 = 1;
                    }
                    else
                    {
                        size_t v1080;
                        size_t v1081;
                        if (v1055 == 2u)
                        {
                            v1080 = 3;
                            v1081 = 2;
                        }
                        else
                        {
                            size_t v1077;
                            size_t v1078;
                            if (v1055 == 3u)
                            {
                                v1077 = 5;
                                v1078 = 4;
                            }
                            else
                            {
                                size_t v1074;
                                size_t v1075;
                                if (v1055 == 4u)
                                {
                                    v1074 = 4;
                                    v1075 = 3;
                                }
                                else
                                {
                                    size_t v1071;
                                    size_t v1072;
                                    if (v1055 == 5u)
                                    {
                                        v1071 = 6;
                                        v1072 = 5;
                                    }
                                    else
                                    {
                                        size_t v1068;
                                        size_t v1069;
                                        if (v1055 == 6u)
                                        {
                                            v1068 = 9;
                                            v1069 = 8;
                                        }
                                        else
                                        {
                                            size_t v1065;
                                            size_t v1066;
                                            if (v1055 == 7u)
                                            {
                                                v1065 = 16;
                                                v1066 = 15;
                                            }
                                            else
                                            {
                                                size_t v1062;
                                                size_t v1063;
                                                if (v1055 == 8u)
                                                {
                                                    v1062 = 7;
                                                    v1063 = 4;
                                                }
                                                else
                                                {
                                                    size_t v1059;
                                                    size_t v1060;
                                                    if (v1055 == 9u)
                                                    {
                                                        v1059 = 11;
                                                        v1060 = 8;
                                                    }
                                                    else
                                                    {
                                                        size_t v1056;
                                                        size_t v1057;
                                                        if (v1055 == 10u)
                                                        {
                                                            v1056 = 13;
                                                            v1057 = 8;
                                                        }
                                                        else
                                                        {
                                                            v1056 = 31;
                                                            v1057 = 16;
                                                        }

                                                        v1059 = v1056;
                                                        v1060 = v1057;
                                                    }

                                                    v1062 = v1059;
                                                    v1063 = v1060;
                                                }

                                                v1065 = v1062;
                                                v1066 = v1063;
                                            }

                                            v1068 = v1065;
                                            v1069 = v1066;
                                        }

                                        v1071 = v1068;
                                        v1072 = v1069;
                                    }

                                    v1074 = v1071;
                                    v1075 = v1072;
                                }

                                v1077 = v1074;
                                v1078 = v1075;
                            }

                            v1080 = v1077;
                            v1081 = v1078;
                        }

                        v1083 = v1080;
                        v1084 = v1081;
                    }

                    v1087 = v1083;
                    v1088 = v1084;
                }

                const size_t v1091 = (static_cast<size_t>(v1049) * static_cast<size_t>(v1087));
                const size_t v1092 = (static_cast<size_t>(v1050) * static_cast<size_t>(v1088));
                const size_t v1093 = (static_cast<size_t>(v1092) + static_cast<size_t>(v1092));
                unsigned v1096;
                if (std::get<0>(v455[4]))
                {
                    const bool v1094 = (std::get<1>(std::get<1>(v455[4])) == true);
                    unsigned v1095;
                    if (v1094)
                    {
                        v1095 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[4]))];
                    }
                    else
                    {
                        v1095 = 0u;
                    }

                    v1096 = v1095;
                }
                else
                {
                    v1096 = 0u;
                }

                size_t v1130;
                if (v1096 == 0u)
                {
                    v1130 = 0;
                }
                else
                {
                    size_t v1126;
                    if (v1096 == 1u)
                    {
                        v1126 = 1;
                    }
                    else
                    {
                        if (v1096 == 2u)
                        {
                        }
                        else
                        {
                            if (v1096 == 3u)
                            {
                            }
                            else
                            {
                                if (v1096 == 4u)
                                {
                                }
                                else
                                {
                                    if (v1096 == 5u)
                                    {
                                    }
                                    else
                                    {
                                        if (v1096 == 6u)
                                        {
                                        }
                                        else
                                        {
                                            if (v1096 == 7u)
                                            {
                                            }
                                            else
                                            {
                                                if (v1096 == 8u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v1096 == 9u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v1096 == 10u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                        }

                        v1126 = 0;
                    }

                    v1130 = v1126;
                }

                unsigned v1134;
                if (std::get<0>(v455[5]))
                {
                    const bool v1132 = (std::get<1>(std::get<1>(v455[5])) == true);
                    unsigned v1133;
                    if (v1132)
                    {
                        v1133 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[5]))];
                    }
                    else
                    {
                        v1133 = 0u;
                    }

                    v1134 = v1133;
                }
                else
                {
                    v1134 = 0u;
                }

                size_t v1168;
                if (v1134 == 0u)
                {
                    v1168 = 0;
                }
                else
                {
                    size_t v1164;
                    if (v1134 == 1u)
                    {
                        v1164 = 1;
                    }
                    else
                    {
                        if (v1134 == 2u)
                        {
                        }
                        else
                        {
                            if (v1134 == 3u)
                            {
                            }
                            else
                            {
                                if (v1134 == 4u)
                                {
                                }
                                else
                                {
                                    if (v1134 == 5u)
                                    {
                                    }
                                    else
                                    {
                                        if (v1134 == 6u)
                                        {
                                        }
                                        else
                                        {
                                            if (v1134 == 7u)
                                            {
                                            }
                                            else
                                            {
                                                if (v1134 == 8u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v1134 == 9u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v1134 == 10u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                        }

                        v1164 = 0;
                    }

                    v1168 = v1164;
                }

                const size_t v1170 = (static_cast<size_t>(v1130) + static_cast<size_t>(v1168));
                unsigned v1173;
                if (std::get<0>(v455[4]))
                {
                    const bool v1171 = (std::get<1>(std::get<1>(v455[4])) == true);
                    unsigned v1172;
                    if (v1171)
                    {
                        v1172 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[4]))];
                    }
                    else
                    {
                        v1172 = 0u;
                    }

                    v1173 = v1172;
                }
                else
                {
                    v1173 = 0u;
                }

                double v1208;
                if (v1173 == 0u)
                {
                    v1208 = 0.0;
                }
                else
                {
                    double v1204;
                    if (v1173 == 1u)
                    {
                        v1204 = 0.0;
                    }
                    else
                    {
                        double v1200;
                        if (v1173 == 2u)
                        {
                            v1200 = 0x12b803473f7ad1p-53;
                        }
                        else
                        {
                            double v1197;
                            if (v1173 == 3u)
                            {
                                v1197 = 0x149a784bcd1b8bp-54;
                            }
                            else
                            {
                                double v1194;
                                if (v1173 == 4u)
                                {
                                    v1194 = 0x1a8ff971810a5ep-54;
                                }
                                else
                                {
                                    double v1191;
                                    if (v1173 == 5u)
                                    {
                                        v1191 = 0x10d58e42b1da17p-54;
                                    }
                                    else
                                    {
                                        double v1188;
                                        if (v1173 == 6u)
                                        {
                                            v1188 = 0x15c01a39fbd688p-55;
                                        }
                                        else
                                        {
                                            double v1185;
                                            if (v1173 == 7u)
                                            {
                                                v1185 = 0x17d60496cfbb4cp-56;
                                            }
                                            else
                                            {
                                                double v1182;
                                                if (v1173 == 8u)
                                                {
                                                    v1182 = 0x19d5d9fd5010b3p-53;
                                                }
                                                else
                                                {
                                                    double v1179;
                                                    if (v1173 == 9u)
                                                    {
                                                        v1179 = 0x1d6753e032ea0fp-54;
                                                    }
                                                    else
                                                    {
                                                        double v1176;
                                                        if (v1173 == 10u)
                                                        {
                                                            v1176 = 0x166a008e4788ccp-53;
                                                        }
                                                        else
                                                        {
                                                            v1176 = 0x1e88c6b3626a73p-53;
                                                        }

                                                        v1179 = v1176;
                                                    }

                                                    v1182 = v1179;
                                                }

                                                v1185 = v1182;
                                            }

                                            v1188 = v1185;
                                        }

                                        v1191 = v1188;
                                    }

                                    v1194 = v1191;
                                }

                                v1197 = v1194;
                            }

                            v1200 = v1197;
                        }

                        v1204 = v1200;
                    }

                    v1208 = v1204;
                }

                unsigned v1211;
                if (std::get<0>(v455[5]))
                {
                    const bool v1209 = (std::get<1>(std::get<1>(v455[5])) == true);
                    unsigned v1210;
                    if (v1209)
                    {
                        v1210 = input.m_settings.m_matrix.m_intervals[std::get<0>(std::get<1>(v455[5]))];
                    }
                    else
                    {
                        v1210 = 0u;
                    }

                    v1211 = v1210;
                }
                else
                {
                    v1211 = 0u;
                }

                double v1246;
                if (v1211 == 0u)
                {
                    v1246 = 0.0;
                }
                else
                {
                    double v1242;
                    if (v1211 == 1u)
                    {
                        v1242 = 0.0;
                    }
                    else
                    {
                        double v1238;
                        if (v1211 == 2u)
                        {
                            v1238 = 0x12b803473f7ad1p-53;
                        }
                        else
                        {
                            double v1235;
                            if (v1211 == 3u)
                            {
                                v1235 = 0x149a784bcd1b8bp-54;
                            }
                            else
                            {
                                double v1232;
                                if (v1211 == 4u)
                                {
                                    v1232 = 0x1a8ff971810a5ep-54;
                                }
                                else
                                {
                                    double v1229;
                                    if (v1211 == 5u)
                                    {
                                        v1229 = 0x10d58e42b1da17p-54;
                                    }
                                    else
                                    {
                                        double v1226;
                                        if (v1211 == 6u)
                                        {
                                            v1226 = 0x15c01a39fbd688p-55;
                                        }
                                        else
                                        {
                                            double v1223;
                                            if (v1211 == 7u)
                                            {
                                                v1223 = 0x17d60496cfbb4cp-56;
                                            }
                                            else
                                            {
                                                double v1220;
                                                if (v1211 == 8u)
                                                {
                                                    v1220 = 0x19d5d9fd5010b3p-53;
                                                }
                                                else
                                                {
                                                    double v1217;
                                                    if (v1211 == 9u)
                                                    {
                                                        v1217 = 0x1d6753e032ea0fp-54;
                                                    }
                                                    else
                                                    {
                                                        double v1214;
                                                        if (v1211 == 10u)
                                                        {
                                                            v1214 = 0x166a008e4788ccp-53;
                                                        }
                                                        else
                                                        {
                                                            v1214 = 0x1e88c6b3626a73p-53;
                                                        }

                                                        v1217 = v1214;
                                                    }

                                                    v1220 = v1217;
                                                }

                                                v1223 = v1220;
                                            }

                                            v1226 = v1223;
                                        }

                                        v1229 = v1226;
                                    }

                                    v1232 = v1229;
                                }

                                v1235 = v1232;
                            }

                            v1238 = v1235;
                        }

                        v1242 = v1238;
                    }

                    v1246 = v1242;
                }

                const double v1247 = (v1208 + v1246);
                const bool v1248 = (v1093 <= v1091);
                size_t v1255;
                size_t v1256;
                double v1257;
                if (v1248)
                {
                    const size_t v1249 = (static_cast<size_t>(v1170) + static_cast<size_t>(1));
                    const bool v1250 = (v1091 == v1093);
                    bool v1251;
                    if (v1250)
                    {
                        v1251 = true;
                    }
                    else
                    {
                        v1251 = false;
                    }

                    const bool v1252 = (v1251 == true);
                    double v1254;
                    if (v1252)
                    {
                        v1254 = 0.0;
                    }
                    else
                    {
                        const double v1253 = (v1247 - 1.0);
                        v1254 = v1253;
                    }

                    v1255 = v1093;
                    v1256 = v1249;
                    v1257 = v1254;
                }
                else
                {
                    v1255 = v1092;
                    v1256 = v1170;
                    v1257 = v1247;
                }

                const size_t v1258 = (static_cast<size_t>(v605) * static_cast<size_t>(v848));
                const size_t v1259 = (static_cast<size_t>(v769) * static_cast<size_t>(v1012));
                const size_t v1260 = (static_cast<size_t>(v1259) + static_cast<size_t>(v1259));
                const bool v1263 = (v1260 <= v1258);
                size_t v1270;
                if (v1263)
                {
                    const bool v1265 = (v1258 == v1260);
                    bool v1266;
                    if (v1265)
                    {
                        v1266 = true;
                    }
                    else
                    {
                        v1266 = false;
                    }

                    const bool v1267 = (v1266 == true);
                    if (v1267)
                    {
                    }
                    else
                    {
                    }

                    v1270 = v1260;
                }
                else
                {
                    v1270 = v1259;
                }

                const size_t v1273 = (static_cast<size_t>(v1258) * static_cast<size_t>(v1091));
                const size_t v1274 = (static_cast<size_t>(v1270) * static_cast<size_t>(v1255));
                const size_t v1275 = (static_cast<size_t>(v1274) + static_cast<size_t>(v1274));
                const size_t v1276 = (static_cast<size_t>(v605) * static_cast<size_t>(v848));
                const size_t v1277 = (static_cast<size_t>(v769) * static_cast<size_t>(v1012));
                const size_t v1278 = (static_cast<size_t>(v1277) + static_cast<size_t>(v1277));
                const size_t v1279 = (static_cast<size_t>(v770) + static_cast<size_t>(v1013));
                const bool v1281 = (v1278 <= v1276);
                size_t v1289;
                if (v1281)
                {
                    const size_t v1282 = (static_cast<size_t>(v1279) + static_cast<size_t>(1));
                    const bool v1283 = (v1276 == v1278);
                    bool v1284;
                    if (v1283)
                    {
                        v1284 = true;
                    }
                    else
                    {
                        v1284 = false;
                    }

                    const bool v1285 = (v1284 == true);
                    if (v1285)
                    {
                    }
                    else
                    {
                    }

                    v1289 = v1282;
                }
                else
                {
                    v1289 = v1279;
                }

                const size_t v1291 = (static_cast<size_t>(v1289) + static_cast<size_t>(v1256));
                const size_t v1292 = (static_cast<size_t>(v605) * static_cast<size_t>(v848));
                const size_t v1293 = (static_cast<size_t>(v769) * static_cast<size_t>(v1012));
                const size_t v1294 = (static_cast<size_t>(v1293) + static_cast<size_t>(v1293));
                const double v1296 = (v771 + v1014);
                const bool v1297 = (v1294 <= v1292);
                double v1306;
                if (v1297)
                {
                    const bool v1299 = (v1292 == v1294);
                    bool v1300;
                    if (v1299)
                    {
                        v1300 = true;
                    }
                    else
                    {
                        v1300 = false;
                    }

                    const bool v1301 = (v1300 == true);
                    double v1303;
                    if (v1301)
                    {
                        v1303 = 0.0;
                    }
                    else
                    {
                        const double v1302 = (v1296 - 1.0);
                        v1303 = v1302;
                    }

                    v1306 = v1303;
                }
                else
                {
                    v1306 = v1296;
                }

                const double v1307 = (v1306 + v1257);
                const bool v1308 = (v1275 <= v1273);
                size_t v1315;
                size_t v1316;
                double v1317;
                if (v1308)
                {
                    const size_t v1309 = (static_cast<size_t>(v1291) + static_cast<size_t>(1));
                    const bool v1310 = (v1273 == v1275);
                    bool v1311;
                    if (v1310)
                    {
                        v1311 = true;
                    }
                    else
                    {
                        v1311 = false;
                    }

                    const bool v1312 = (v1311 == true);
                    double v1314;
                    if (v1312)
                    {
                        v1314 = 0.0;
                    }
                    else
                    {
                        const double v1313 = (v1307 - 1.0);
                        v1314 = v1313;
                    }

                    v1315 = v1275;
                    v1316 = v1309;
                    v1317 = v1314;
                }
                else
                {
                    v1315 = v1274;
                    v1316 = v1291;
                    v1317 = v1307;
                }

                std::get<0>(std::get<0>(v453[v454]))[0] = v500[0];
                std::get<0>(std::get<0>(v453[v454]))[1] = v500[1];
                std::get<0>(std::get<0>(v453[v454]))[2] = v500[2];
                std::get<1>(std::get<0>(v453[v454]))[0] = v515[0];
                std::get<1>(std::get<0>(v453[v454]))[1] = v515[1];
                std::get<1>(std::get<0>(v453[v454]))[2] = v515[2];
                std::get<0>(std::get<0>(std::get<1>(v453[v454]))) = v1273;
                std::get<1>(std::get<0>(std::get<1>(v453[v454]))) = v1315;
                std::get<1>(std::get<1>(v453[v454])) = v1316;
                std::get<2>(std::get<1>(v453[v454])) = v1317;
            }

            const size_t v1318 = (static_cast<size_t>(0) / static_cast<size_t>(3));
            const size_t v1319 = (static_cast<size_t>(1) / static_cast<size_t>(3));
            const size_t v1320 = (static_cast<size_t>(2) / static_cast<size_t>(3));
            const size_t v1321 = (static_cast<size_t>(3) / static_cast<size_t>(3));
            const size_t v1322 = (static_cast<size_t>(4) / static_cast<size_t>(3));
            const size_t v1323 = (static_cast<size_t>(5) / static_cast<size_t>(3));
            const size_t v1324 = (static_cast<size_t>(6) / static_cast<size_t>(3));
            const size_t v1325 = (static_cast<size_t>(7) / static_cast<size_t>(3));
            const size_t v1326 = (static_cast<size_t>(8) / static_cast<size_t>(3));
            const unsigned char v1327 = input.m_settings.m_matrix.m_laneChooser[v1318].m_lens;
            const unsigned v1328 = input.m_settings.m_matrix.m_laneChooser[v1318].m_baseStrategy;
            const unsigned v1329 = input.m_settings.m_matrix.m_laneChooser[v1318].m_strategy;
            const unsigned char v1330 = input.m_settings.m_matrix.m_laneChooser[v1319].m_lens;
            const unsigned v1331 = input.m_settings.m_matrix.m_laneChooser[v1319].m_baseStrategy;
            const unsigned v1332 = input.m_settings.m_matrix.m_laneChooser[v1319].m_strategy;
            const unsigned char v1333 = input.m_settings.m_matrix.m_laneChooser[v1320].m_lens;
            const unsigned v1334 = input.m_settings.m_matrix.m_laneChooser[v1320].m_baseStrategy;
            const unsigned v1335 = input.m_settings.m_matrix.m_laneChooser[v1320].m_strategy;
            const unsigned char v1336 = input.m_settings.m_matrix.m_laneChooser[v1321].m_lens;
            const unsigned v1337 = input.m_settings.m_matrix.m_laneChooser[v1321].m_baseStrategy;
            const unsigned v1338 = input.m_settings.m_matrix.m_laneChooser[v1321].m_strategy;
            const unsigned char v1339 = input.m_settings.m_matrix.m_laneChooser[v1322].m_lens;
            const unsigned v1340 = input.m_settings.m_matrix.m_laneChooser[v1322].m_baseStrategy;
            const unsigned v1341 = input.m_settings.m_matrix.m_laneChooser[v1322].m_strategy;
            const unsigned char v1342 = input.m_settings.m_matrix.m_laneChooser[v1323].m_lens;
            const unsigned v1343 = input.m_settings.m_matrix.m_laneChooser[v1323].m_baseStrategy;
            const unsigned v1344 = input.m_settings.m_matrix.m_laneChooser[v1323].m_strategy;
            const unsigned char v1345 = input.m_settings.m_matrix.m_laneChooser[v1324].m_lens;
            const unsigned v1346 = input.m_settings.m_matrix.m_laneChooser[v1324].m_baseStrategy;
            const unsigned v1347 = input.m_settings.m_matrix.m_laneChooser[v1324].m_strategy;
            const unsigned char v1348 = input.m_settings.m_matrix.m_laneChooser[v1325].m_lens;
            const unsigned v1349 = input.m_settings.m_matrix.m_laneChooser[v1325].m_baseStrategy;
            const unsigned v1350 = input.m_settings.m_matrix.m_laneChooser[v1325].m_strategy;
            const unsigned char v1351 = input.m_settings.m_matrix.m_laneChooser[v1326].m_lens;
            const unsigned v1352 = input.m_settings.m_matrix.m_laneChooser[v1326].m_baseStrategy;
            const unsigned v1353 = input.m_settings.m_matrix.m_laneChooser[v1326].m_strategy;
            std::array<size_t, 64> v1354;
            for (std::size_t v1355 = 0; v1355 < 64; ++v1355)
            {
                v1354[v1355] = v1355;
            }

            [[maybe_unused]] std::array<size_t, 64> loop_v1356;
            loop_v1356 = v1354;
            for (std::size_t v1357 = 0; v1357 < 64; ++v1357)
            {
                [[maybe_unused]] unsigned char loop_v1358;
                loop_v1358 = static_cast<unsigned char>(0ULL);
                for (std::size_t v1359 = 0; v1359 < 64; ++v1359)
                {
                    const bool v1360 = (v1359 < v1357);
                    bool v1388;
                    if (v1360)
                    {
                        const std::int64_t v1361 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v453[v1357])));
                        const std::int64_t v1362 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v453[v1359])));
                        const bool v1363 = (v1361 == v1362);
                        bool v1364;
                        if (v1363)
                        {
                            v1364 = true;
                        }
                        else
                        {
                            v1364 = false;
                        }

                        bool v1373;
                        if (v1364)
                        {
                            const size_t v1365 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(v453[v1357])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(v453[v1359])))));
                            const size_t v1366 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(v453[v1359])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(v453[v1357])))));
                            const bool v1367 = (v1365 < v1366);
                            bool v1368;
                            if (v1367)
                            {
                                v1368 = true;
                            }
                            else
                            {
                                v1368 = false;
                            }

                            v1373 = v1368;
                        }
                        else
                        {
                            const std::int64_t v1369 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v453[v1357])));
                            const std::int64_t v1370 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v453[v1359])));
                            const bool v1371 = (v1369 < v1370);
                            bool v1372;
                            if (v1371)
                            {
                                v1372 = true;
                            }
                            else
                            {
                                v1372 = false;
                            }

                            v1373 = v1372;
                        }

                        const bool v1374 = !v1373;
                        v1388 = v1374;
                    }
                    else
                    {
                        const std::int64_t v1375 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v453[v1359])));
                        const std::int64_t v1376 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v453[v1357])));
                        const bool v1377 = (v1375 == v1376);
                        bool v1378;
                        if (v1377)
                        {
                            v1378 = true;
                        }
                        else
                        {
                            v1378 = false;
                        }

                        bool v1387;
                        if (v1378)
                        {
                            const size_t v1379 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(v453[v1359])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(v453[v1357])))));
                            const size_t v1380 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(v453[v1357])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(v453[v1359])))));
                            const bool v1381 = (v1379 < v1380);
                            bool v1382;
                            if (v1381)
                            {
                                v1382 = true;
                            }
                            else
                            {
                                v1382 = false;
                            }

                            v1387 = v1382;
                        }
                        else
                        {
                            const std::int64_t v1383 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v453[v1359])));
                            const std::int64_t v1384 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v453[v1357])));
                            const bool v1385 = (v1383 < v1384);
                            bool v1386;
                            if (v1385)
                            {
                                v1386 = true;
                            }
                            else
                            {
                                v1386 = false;
                            }

                            v1387 = v1386;
                        }

                        v1388 = v1387;
                    }

                    const bool v1389 = (v1388 == true);
                    unsigned char v1393;
                    if (v1389)
                    {
                        const size_t v1390 = static_cast<size_t>(loop_v1358);
                        const size_t v1391 = (static_cast<size_t>(v1390) + static_cast<size_t>(1));
                        const unsigned char v1392 = static_cast<unsigned char>((static_cast<unsigned long long>(v1391)) & 127ULL);
                        v1393 = v1392;
                    }
                    else
                    {
                        v1393 = loop_v1358;
                    }

                    loop_v1358 = v1393;
                }

                const size_t v1394 = static_cast<size_t>(loop_v1358);
                loop_v1356[v1394] = v1357;
            }

            const std::array<size_t, 64> v1395 = loop_v1356;
            state.m_core.m_logic.m_snd.m_entries = v453;
            state.m_core.m_logic.m_snd.m_chooser[0].m_lens = v1327;
            state.m_core.m_logic.m_snd.m_chooser[0].m_baseStrategy = v1328;
            state.m_core.m_logic.m_snd.m_chooser[0].m_strategy = v1329;
            state.m_core.m_logic.m_snd.m_chooser[1].m_lens = v1330;
            state.m_core.m_logic.m_snd.m_chooser[1].m_baseStrategy = v1331;
            state.m_core.m_logic.m_snd.m_chooser[1].m_strategy = v1332;
            state.m_core.m_logic.m_snd.m_chooser[2].m_lens = v1333;
            state.m_core.m_logic.m_snd.m_chooser[2].m_baseStrategy = v1334;
            state.m_core.m_logic.m_snd.m_chooser[2].m_strategy = v1335;
            state.m_core.m_logic.m_snd.m_chooser[3].m_lens = v1336;
            state.m_core.m_logic.m_snd.m_chooser[3].m_baseStrategy = v1337;
            state.m_core.m_logic.m_snd.m_chooser[3].m_strategy = v1338;
            state.m_core.m_logic.m_snd.m_chooser[4].m_lens = v1339;
            state.m_core.m_logic.m_snd.m_chooser[4].m_baseStrategy = v1340;
            state.m_core.m_logic.m_snd.m_chooser[4].m_strategy = v1341;
            state.m_core.m_logic.m_snd.m_chooser[5].m_lens = v1342;
            state.m_core.m_logic.m_snd.m_chooser[5].m_baseStrategy = v1343;
            state.m_core.m_logic.m_snd.m_chooser[5].m_strategy = v1344;
            state.m_core.m_logic.m_snd.m_chooser[6].m_lens = v1345;
            state.m_core.m_logic.m_snd.m_chooser[6].m_baseStrategy = v1346;
            state.m_core.m_logic.m_snd.m_chooser[6].m_strategy = v1347;
            state.m_core.m_logic.m_snd.m_chooser[7].m_lens = v1348;
            state.m_core.m_logic.m_snd.m_chooser[7].m_baseStrategy = v1349;
            state.m_core.m_logic.m_snd.m_chooser[7].m_strategy = v1350;
            state.m_core.m_logic.m_snd.m_chooser[8].m_lens = v1351;
            state.m_core.m_logic.m_snd.m_chooser[8].m_baseStrategy = v1352;
            state.m_core.m_logic.m_snd.m_chooser[8].m_strategy = v1353;
            state.m_core.m_logic.m_snd.m_pitchOrder = v1395;
            state.m_core.m_logic.m_fst.m_operations[0].m_inputs[0] = v393;
            state.m_core.m_logic.m_fst.m_operations[0].m_inputs[1] = v394;
            state.m_core.m_logic.m_fst.m_operations[0].m_inputs[2] = v395;
            state.m_core.m_logic.m_fst.m_operations[0].m_inputs[3] = v396;
            state.m_core.m_logic.m_fst.m_operations[0].m_inputs[4] = v397;
            state.m_core.m_logic.m_fst.m_operations[0].m_inputs[5] = v398;
            state.m_core.m_logic.m_fst.m_operations[0].m_rhs = v399;
            state.m_core.m_logic.m_fst.m_operations[0].m_target = v400;
            state.m_core.m_logic.m_fst.m_operations[1].m_inputs[0] = v401;
            state.m_core.m_logic.m_fst.m_operations[1].m_inputs[1] = v402;
            state.m_core.m_logic.m_fst.m_operations[1].m_inputs[2] = v403;
            state.m_core.m_logic.m_fst.m_operations[1].m_inputs[3] = v404;
            state.m_core.m_logic.m_fst.m_operations[1].m_inputs[4] = v405;
            state.m_core.m_logic.m_fst.m_operations[1].m_inputs[5] = v406;
            state.m_core.m_logic.m_fst.m_operations[1].m_rhs = v407;
            state.m_core.m_logic.m_fst.m_operations[1].m_target = v408;
            state.m_core.m_logic.m_fst.m_operations[2].m_inputs[0] = v409;
            state.m_core.m_logic.m_fst.m_operations[2].m_inputs[1] = v410;
            state.m_core.m_logic.m_fst.m_operations[2].m_inputs[2] = v411;
            state.m_core.m_logic.m_fst.m_operations[2].m_inputs[3] = v412;
            state.m_core.m_logic.m_fst.m_operations[2].m_inputs[4] = v413;
            state.m_core.m_logic.m_fst.m_operations[2].m_inputs[5] = v414;
            state.m_core.m_logic.m_fst.m_operations[2].m_rhs = v415;
            state.m_core.m_logic.m_fst.m_operations[2].m_target = v416;
            state.m_core.m_logic.m_fst.m_operations[3].m_inputs[0] = v417;
            state.m_core.m_logic.m_fst.m_operations[3].m_inputs[1] = v418;
            state.m_core.m_logic.m_fst.m_operations[3].m_inputs[2] = v419;
            state.m_core.m_logic.m_fst.m_operations[3].m_inputs[3] = v420;
            state.m_core.m_logic.m_fst.m_operations[3].m_inputs[4] = v421;
            state.m_core.m_logic.m_fst.m_operations[3].m_inputs[5] = v422;
            state.m_core.m_logic.m_fst.m_operations[3].m_rhs = v423;
            state.m_core.m_logic.m_fst.m_operations[3].m_target = v424;
            state.m_core.m_logic.m_fst.m_operations[4].m_inputs[0] = v425;
            state.m_core.m_logic.m_fst.m_operations[4].m_inputs[1] = v426;
            state.m_core.m_logic.m_fst.m_operations[4].m_inputs[2] = v427;
            state.m_core.m_logic.m_fst.m_operations[4].m_inputs[3] = v428;
            state.m_core.m_logic.m_fst.m_operations[4].m_inputs[4] = v429;
            state.m_core.m_logic.m_fst.m_operations[4].m_inputs[5] = v430;
            state.m_core.m_logic.m_fst.m_operations[4].m_rhs = v431;
            state.m_core.m_logic.m_fst.m_operations[4].m_target = v432;
            state.m_core.m_logic.m_fst.m_operations[5].m_inputs[0] = v433;
            state.m_core.m_logic.m_fst.m_operations[5].m_inputs[1] = v434;
            state.m_core.m_logic.m_fst.m_operations[5].m_inputs[2] = v435;
            state.m_core.m_logic.m_fst.m_operations[5].m_inputs[3] = v436;
            state.m_core.m_logic.m_fst.m_operations[5].m_inputs[4] = v437;
            state.m_core.m_logic.m_fst.m_operations[5].m_inputs[5] = v438;
            state.m_core.m_logic.m_fst.m_operations[5].m_rhs = v439;
            state.m_core.m_logic.m_fst.m_operations[5].m_target = v440;
            state.m_core.m_logic.m_fst.m_intervals[0] = v441;
            state.m_core.m_logic.m_fst.m_intervals[1] = v442;
            state.m_core.m_logic.m_fst.m_intervals[2] = v443;
            state.m_core.m_logic.m_fst.m_laneChooser[0].m_lens = v444;
            state.m_core.m_logic.m_fst.m_laneChooser[0].m_baseStrategy = v445;
            state.m_core.m_logic.m_fst.m_laneChooser[0].m_strategy = v446;
            state.m_core.m_logic.m_fst.m_laneChooser[1].m_lens = v447;
            state.m_core.m_logic.m_fst.m_laneChooser[1].m_baseStrategy = v448;
            state.m_core.m_logic.m_fst.m_laneChooser[1].m_strategy = v449;
            state.m_core.m_logic.m_fst.m_laneChooser[2].m_lens = v450;
            state.m_core.m_logic.m_fst.m_laneChooser[2].m_baseStrategy = v451;
            state.m_core.m_logic.m_fst.m_laneChooser[2].m_strategy = v452;
            state.m_core.m_heldNote[0].m_pitch.m_selectedSection.m_high[0] = v240;
            state.m_core.m_heldNote[0].m_pitch.m_selectedSection.m_high[1] = v241;
            state.m_core.m_heldNote[0].m_pitch.m_selectedSection.m_high[2] = v242;
            state.m_core.m_heldNote[0].m_pitch.m_selectedSection.m_total[0] = v243;
            state.m_core.m_heldNote[0].m_pitch.m_selectedSection.m_total[1] = v244;
            state.m_core.m_heldNote[0].m_pitch.m_selectedSection.m_total[2] = v245;
            state.m_core.m_heldNote[0].m_pitch.m_value.m_fraction.m_numerator = v294;
            state.m_core.m_heldNote[0].m_pitch.m_value.m_fraction.m_denominator = v295;
            state.m_core.m_heldNote[0].m_pitch.m_value.m_octave = v296;
            state.m_core.m_heldNote[0].m_pitch.m_value.m_fractionOctaves = v297;
            state.m_core.m_heldNote[0].m_octave = v298;
            state.m_core.m_heldNote[1].m_pitch.m_selectedSection.m_high[0] = v246;
            state.m_core.m_heldNote[1].m_pitch.m_selectedSection.m_high[1] = v247;
            state.m_core.m_heldNote[1].m_pitch.m_selectedSection.m_high[2] = v248;
            state.m_core.m_heldNote[1].m_pitch.m_selectedSection.m_total[0] = v249;
            state.m_core.m_heldNote[1].m_pitch.m_selectedSection.m_total[1] = v250;
            state.m_core.m_heldNote[1].m_pitch.m_selectedSection.m_total[2] = v251;
            state.m_core.m_heldNote[1].m_pitch.m_value.m_fraction.m_numerator = v299;
            state.m_core.m_heldNote[1].m_pitch.m_value.m_fraction.m_denominator = v300;
            state.m_core.m_heldNote[1].m_pitch.m_value.m_octave = v301;
            state.m_core.m_heldNote[1].m_pitch.m_value.m_fractionOctaves = v302;
            state.m_core.m_heldNote[1].m_octave = v303;
            state.m_core.m_heldNote[2].m_pitch.m_selectedSection.m_high[0] = v252;
            state.m_core.m_heldNote[2].m_pitch.m_selectedSection.m_high[1] = v253;
            state.m_core.m_heldNote[2].m_pitch.m_selectedSection.m_high[2] = v254;
            state.m_core.m_heldNote[2].m_pitch.m_selectedSection.m_total[0] = v255;
            state.m_core.m_heldNote[2].m_pitch.m_selectedSection.m_total[1] = v256;
            state.m_core.m_heldNote[2].m_pitch.m_selectedSection.m_total[2] = v257;
            state.m_core.m_heldNote[2].m_pitch.m_value.m_fraction.m_numerator = v304;
            state.m_core.m_heldNote[2].m_pitch.m_value.m_fraction.m_denominator = v305;
            state.m_core.m_heldNote[2].m_pitch.m_value.m_octave = v306;
            state.m_core.m_heldNote[2].m_pitch.m_value.m_fractionOctaves = v307;
            state.m_core.m_heldNote[2].m_octave = v308;
            state.m_core.m_heldNote[3].m_pitch.m_selectedSection.m_high[0] = v258;
            state.m_core.m_heldNote[3].m_pitch.m_selectedSection.m_high[1] = v259;
            state.m_core.m_heldNote[3].m_pitch.m_selectedSection.m_high[2] = v260;
            state.m_core.m_heldNote[3].m_pitch.m_selectedSection.m_total[0] = v261;
            state.m_core.m_heldNote[3].m_pitch.m_selectedSection.m_total[1] = v262;
            state.m_core.m_heldNote[3].m_pitch.m_selectedSection.m_total[2] = v263;
            state.m_core.m_heldNote[3].m_pitch.m_value.m_fraction.m_numerator = v309;
            state.m_core.m_heldNote[3].m_pitch.m_value.m_fraction.m_denominator = v310;
            state.m_core.m_heldNote[3].m_pitch.m_value.m_octave = v311;
            state.m_core.m_heldNote[3].m_pitch.m_value.m_fractionOctaves = v312;
            state.m_core.m_heldNote[3].m_octave = v313;
            state.m_core.m_heldNote[4].m_pitch.m_selectedSection.m_high[0] = v264;
            state.m_core.m_heldNote[4].m_pitch.m_selectedSection.m_high[1] = v265;
            state.m_core.m_heldNote[4].m_pitch.m_selectedSection.m_high[2] = v266;
            state.m_core.m_heldNote[4].m_pitch.m_selectedSection.m_total[0] = v267;
            state.m_core.m_heldNote[4].m_pitch.m_selectedSection.m_total[1] = v268;
            state.m_core.m_heldNote[4].m_pitch.m_selectedSection.m_total[2] = v269;
            state.m_core.m_heldNote[4].m_pitch.m_value.m_fraction.m_numerator = v314;
            state.m_core.m_heldNote[4].m_pitch.m_value.m_fraction.m_denominator = v315;
            state.m_core.m_heldNote[4].m_pitch.m_value.m_octave = v316;
            state.m_core.m_heldNote[4].m_pitch.m_value.m_fractionOctaves = v317;
            state.m_core.m_heldNote[4].m_octave = v318;
            state.m_core.m_heldNote[5].m_pitch.m_selectedSection.m_high[0] = v270;
            state.m_core.m_heldNote[5].m_pitch.m_selectedSection.m_high[1] = v271;
            state.m_core.m_heldNote[5].m_pitch.m_selectedSection.m_high[2] = v272;
            state.m_core.m_heldNote[5].m_pitch.m_selectedSection.m_total[0] = v273;
            state.m_core.m_heldNote[5].m_pitch.m_selectedSection.m_total[1] = v274;
            state.m_core.m_heldNote[5].m_pitch.m_selectedSection.m_total[2] = v275;
            state.m_core.m_heldNote[5].m_pitch.m_value.m_fraction.m_numerator = v319;
            state.m_core.m_heldNote[5].m_pitch.m_value.m_fraction.m_denominator = v320;
            state.m_core.m_heldNote[5].m_pitch.m_value.m_octave = v321;
            state.m_core.m_heldNote[5].m_pitch.m_value.m_fractionOctaves = v322;
            state.m_core.m_heldNote[5].m_octave = v323;
            state.m_core.m_heldNote[6].m_pitch.m_selectedSection.m_high[0] = v276;
            state.m_core.m_heldNote[6].m_pitch.m_selectedSection.m_high[1] = v277;
            state.m_core.m_heldNote[6].m_pitch.m_selectedSection.m_high[2] = v278;
            state.m_core.m_heldNote[6].m_pitch.m_selectedSection.m_total[0] = v279;
            state.m_core.m_heldNote[6].m_pitch.m_selectedSection.m_total[1] = v280;
            state.m_core.m_heldNote[6].m_pitch.m_selectedSection.m_total[2] = v281;
            state.m_core.m_heldNote[6].m_pitch.m_value.m_fraction.m_numerator = v324;
            state.m_core.m_heldNote[6].m_pitch.m_value.m_fraction.m_denominator = v325;
            state.m_core.m_heldNote[6].m_pitch.m_value.m_octave = v326;
            state.m_core.m_heldNote[6].m_pitch.m_value.m_fractionOctaves = v327;
            state.m_core.m_heldNote[6].m_octave = v328;
            state.m_core.m_heldNote[7].m_pitch.m_selectedSection.m_high[0] = v282;
            state.m_core.m_heldNote[7].m_pitch.m_selectedSection.m_high[1] = v283;
            state.m_core.m_heldNote[7].m_pitch.m_selectedSection.m_high[2] = v284;
            state.m_core.m_heldNote[7].m_pitch.m_selectedSection.m_total[0] = v285;
            state.m_core.m_heldNote[7].m_pitch.m_selectedSection.m_total[1] = v286;
            state.m_core.m_heldNote[7].m_pitch.m_selectedSection.m_total[2] = v287;
            state.m_core.m_heldNote[7].m_pitch.m_value.m_fraction.m_numerator = v329;
            state.m_core.m_heldNote[7].m_pitch.m_value.m_fraction.m_denominator = v330;
            state.m_core.m_heldNote[7].m_pitch.m_value.m_octave = v331;
            state.m_core.m_heldNote[7].m_pitch.m_value.m_fractionOctaves = v332;
            state.m_core.m_heldNote[7].m_octave = v333;
            state.m_core.m_heldNote[8].m_pitch.m_selectedSection.m_high[0] = v288;
            state.m_core.m_heldNote[8].m_pitch.m_selectedSection.m_high[1] = v289;
            state.m_core.m_heldNote[8].m_pitch.m_selectedSection.m_high[2] = v290;
            state.m_core.m_heldNote[8].m_pitch.m_selectedSection.m_total[0] = v291;
            state.m_core.m_heldNote[8].m_pitch.m_selectedSection.m_total[1] = v292;
            state.m_core.m_heldNote[8].m_pitch.m_selectedSection.m_total[2] = v293;
            state.m_core.m_heldNote[8].m_pitch.m_value.m_fraction.m_numerator = v334;
            state.m_core.m_heldNote[8].m_pitch.m_value.m_fraction.m_denominator = v335;
            state.m_core.m_heldNote[8].m_pitch.m_value.m_octave = v336;
            state.m_core.m_heldNote[8].m_pitch.m_value.m_fractionOctaves = v337;
            state.m_core.m_heldNote[8].m_octave = v338;
            state.m_core.m_gateBounds[0].m_present = v339;
            state.m_core.m_gateBounds[0].m_value.m_start = v340;
            state.m_core.m_gateBounds[0].m_value.m_endExclusive = v341;
            state.m_core.m_gateBounds[1].m_present = v342;
            state.m_core.m_gateBounds[1].m_value.m_start = v343;
            state.m_core.m_gateBounds[1].m_value.m_endExclusive = v344;
            state.m_core.m_gateBounds[2].m_present = v345;
            state.m_core.m_gateBounds[2].m_value.m_start = v346;
            state.m_core.m_gateBounds[2].m_value.m_endExclusive = v347;
            state.m_core.m_gateBounds[3].m_present = v348;
            state.m_core.m_gateBounds[3].m_value.m_start = v349;
            state.m_core.m_gateBounds[3].m_value.m_endExclusive = v350;
            state.m_core.m_gateBounds[4].m_present = v351;
            state.m_core.m_gateBounds[4].m_value.m_start = v352;
            state.m_core.m_gateBounds[4].m_value.m_endExclusive = v353;
            state.m_core.m_gateBounds[5].m_present = v354;
            state.m_core.m_gateBounds[5].m_value.m_start = v355;
            state.m_core.m_gateBounds[5].m_value.m_endExclusive = v356;
            state.m_core.m_gateBounds[6].m_present = v357;
            state.m_core.m_gateBounds[6].m_value.m_start = v358;
            state.m_core.m_gateBounds[6].m_value.m_endExclusive = v359;
            state.m_core.m_gateBounds[7].m_present = v360;
            state.m_core.m_gateBounds[7].m_value.m_start = v361;
            state.m_core.m_gateBounds[7].m_value.m_endExclusive = v362;
            state.m_core.m_gateBounds[8].m_present = v363;
            state.m_core.m_gateBounds[8].m_value.m_start = v364;
            state.m_core.m_gateBounds[8].m_value.m_endExclusive = v365;
            state.m_core.m_preGateBounds[0].m_present = v366;
            state.m_core.m_preGateBounds[0].m_value.m_start = v367;
            state.m_core.m_preGateBounds[0].m_value.m_endExclusive = v368;
            state.m_core.m_preGateBounds[1].m_present = v369;
            state.m_core.m_preGateBounds[1].m_value.m_start = v370;
            state.m_core.m_preGateBounds[1].m_value.m_endExclusive = v371;
            state.m_core.m_preGateBounds[2].m_present = v372;
            state.m_core.m_preGateBounds[2].m_value.m_start = v373;
            state.m_core.m_preGateBounds[2].m_value.m_endExclusive = v374;
            state.m_core.m_preGateBounds[3].m_present = v375;
            state.m_core.m_preGateBounds[3].m_value.m_start = v376;
            state.m_core.m_preGateBounds[3].m_value.m_endExclusive = v377;
            state.m_core.m_preGateBounds[4].m_present = v378;
            state.m_core.m_preGateBounds[4].m_value.m_start = v379;
            state.m_core.m_preGateBounds[4].m_value.m_endExclusive = v380;
            state.m_core.m_preGateBounds[5].m_present = v381;
            state.m_core.m_preGateBounds[5].m_value.m_start = v382;
            state.m_core.m_preGateBounds[5].m_value.m_endExclusive = v383;
            state.m_core.m_preGateBounds[6].m_present = v384;
            state.m_core.m_preGateBounds[6].m_value.m_start = v385;
            state.m_core.m_preGateBounds[6].m_value.m_endExclusive = v386;
            state.m_core.m_preGateBounds[7].m_present = v387;
            state.m_core.m_preGateBounds[7].m_value.m_start = v388;
            state.m_core.m_preGateBounds[7].m_value.m_endExclusive = v389;
            state.m_core.m_preGateBounds[8].m_present = v390;
            state.m_core.m_preGateBounds[8].m_value.m_start = v391;
            state.m_core.m_preGateBounds[8].m_value.m_endExclusive = v392;
            const bool v1396 = (input.m_running == true);
            bool v1458;
            double v1459;
            unsigned char v1460;
            if (v1396)
            {
                bool v1455;
                double v1456;
                unsigned char v1457;
                if (input.m_clock.m_sample.m_turnaroundPhase.m_present)
                {
                    const bool v1439 = state.m_packet.m_controls.m_transportRunning;
                    const bool v1440 = (v1439 == true);
                    bool v1452;
                    double v1453;
                    unsigned char v1454;
                    if (v1440)
                    {
                        unsigned char v1441{};
                        for (std::size_t v1442 = 0; v1442 < 3; ++v1442)
                        {
                            const bool v1446 = state.m_packet.m_controls.m_ahd[v1442].m_events.m_voiceCellCrossed;
                            v1441 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1446) << v1442);
                        }

                        v1452 = true;
                        v1453 = input.m_clock.m_sample.m_turnaroundPhase.m_value;
                        v1454 = v1441;
                    }
                    else
                    {
                        v1452 = false;
                        v1453 = double{};
                        v1454 = static_cast<unsigned char>(0);
                    }

                    v1455 = v1452;
                    v1456 = v1453;
                    v1457 = v1454;
                }
                else
                {
                    v1455 = false;
                    v1456 = double{};
                    v1457 = static_cast<unsigned char>(0);
                }

                v1458 = v1455;
                v1459 = v1456;
                v1460 = v1457;
            }
            else
            {
                v1458 = false;
                v1459 = double{};
                v1460 = static_cast<unsigned char>(0);
            }

            NonagonProcess::Input v1461;
            v1461.m_settings.m_matrix.m_operations[0].m_inputs[0] = input.m_settings.m_matrix.m_operations[0].m_inputs[0];
            v1461.m_settings.m_matrix.m_operations[0].m_inputs[1] = input.m_settings.m_matrix.m_operations[0].m_inputs[1];
            v1461.m_settings.m_matrix.m_operations[0].m_inputs[2] = input.m_settings.m_matrix.m_operations[0].m_inputs[2];
            v1461.m_settings.m_matrix.m_operations[0].m_inputs[3] = input.m_settings.m_matrix.m_operations[0].m_inputs[3];
            v1461.m_settings.m_matrix.m_operations[0].m_inputs[4] = input.m_settings.m_matrix.m_operations[0].m_inputs[4];
            v1461.m_settings.m_matrix.m_operations[0].m_inputs[5] = input.m_settings.m_matrix.m_operations[0].m_inputs[5];
            v1461.m_settings.m_matrix.m_operations[0].m_rhs = input.m_settings.m_matrix.m_operations[0].m_rhs;
            v1461.m_settings.m_matrix.m_operations[0].m_target = input.m_settings.m_matrix.m_operations[0].m_target;
            v1461.m_settings.m_matrix.m_operations[1].m_inputs[0] = input.m_settings.m_matrix.m_operations[1].m_inputs[0];
            v1461.m_settings.m_matrix.m_operations[1].m_inputs[1] = input.m_settings.m_matrix.m_operations[1].m_inputs[1];
            v1461.m_settings.m_matrix.m_operations[1].m_inputs[2] = input.m_settings.m_matrix.m_operations[1].m_inputs[2];
            v1461.m_settings.m_matrix.m_operations[1].m_inputs[3] = input.m_settings.m_matrix.m_operations[1].m_inputs[3];
            v1461.m_settings.m_matrix.m_operations[1].m_inputs[4] = input.m_settings.m_matrix.m_operations[1].m_inputs[4];
            v1461.m_settings.m_matrix.m_operations[1].m_inputs[5] = input.m_settings.m_matrix.m_operations[1].m_inputs[5];
            v1461.m_settings.m_matrix.m_operations[1].m_rhs = input.m_settings.m_matrix.m_operations[1].m_rhs;
            v1461.m_settings.m_matrix.m_operations[1].m_target = input.m_settings.m_matrix.m_operations[1].m_target;
            v1461.m_settings.m_matrix.m_operations[2].m_inputs[0] = input.m_settings.m_matrix.m_operations[2].m_inputs[0];
            v1461.m_settings.m_matrix.m_operations[2].m_inputs[1] = input.m_settings.m_matrix.m_operations[2].m_inputs[1];
            v1461.m_settings.m_matrix.m_operations[2].m_inputs[2] = input.m_settings.m_matrix.m_operations[2].m_inputs[2];
            v1461.m_settings.m_matrix.m_operations[2].m_inputs[3] = input.m_settings.m_matrix.m_operations[2].m_inputs[3];
            v1461.m_settings.m_matrix.m_operations[2].m_inputs[4] = input.m_settings.m_matrix.m_operations[2].m_inputs[4];
            v1461.m_settings.m_matrix.m_operations[2].m_inputs[5] = input.m_settings.m_matrix.m_operations[2].m_inputs[5];
            v1461.m_settings.m_matrix.m_operations[2].m_rhs = input.m_settings.m_matrix.m_operations[2].m_rhs;
            v1461.m_settings.m_matrix.m_operations[2].m_target = input.m_settings.m_matrix.m_operations[2].m_target;
            v1461.m_settings.m_matrix.m_operations[3].m_inputs[0] = input.m_settings.m_matrix.m_operations[3].m_inputs[0];
            v1461.m_settings.m_matrix.m_operations[3].m_inputs[1] = input.m_settings.m_matrix.m_operations[3].m_inputs[1];
            v1461.m_settings.m_matrix.m_operations[3].m_inputs[2] = input.m_settings.m_matrix.m_operations[3].m_inputs[2];
            v1461.m_settings.m_matrix.m_operations[3].m_inputs[3] = input.m_settings.m_matrix.m_operations[3].m_inputs[3];
            v1461.m_settings.m_matrix.m_operations[3].m_inputs[4] = input.m_settings.m_matrix.m_operations[3].m_inputs[4];
            v1461.m_settings.m_matrix.m_operations[3].m_inputs[5] = input.m_settings.m_matrix.m_operations[3].m_inputs[5];
            v1461.m_settings.m_matrix.m_operations[3].m_rhs = input.m_settings.m_matrix.m_operations[3].m_rhs;
            v1461.m_settings.m_matrix.m_operations[3].m_target = input.m_settings.m_matrix.m_operations[3].m_target;
            v1461.m_settings.m_matrix.m_operations[4].m_inputs[0] = input.m_settings.m_matrix.m_operations[4].m_inputs[0];
            v1461.m_settings.m_matrix.m_operations[4].m_inputs[1] = input.m_settings.m_matrix.m_operations[4].m_inputs[1];
            v1461.m_settings.m_matrix.m_operations[4].m_inputs[2] = input.m_settings.m_matrix.m_operations[4].m_inputs[2];
            v1461.m_settings.m_matrix.m_operations[4].m_inputs[3] = input.m_settings.m_matrix.m_operations[4].m_inputs[3];
            v1461.m_settings.m_matrix.m_operations[4].m_inputs[4] = input.m_settings.m_matrix.m_operations[4].m_inputs[4];
            v1461.m_settings.m_matrix.m_operations[4].m_inputs[5] = input.m_settings.m_matrix.m_operations[4].m_inputs[5];
            v1461.m_settings.m_matrix.m_operations[4].m_rhs = input.m_settings.m_matrix.m_operations[4].m_rhs;
            v1461.m_settings.m_matrix.m_operations[4].m_target = input.m_settings.m_matrix.m_operations[4].m_target;
            v1461.m_settings.m_matrix.m_operations[5].m_inputs[0] = input.m_settings.m_matrix.m_operations[5].m_inputs[0];
            v1461.m_settings.m_matrix.m_operations[5].m_inputs[1] = input.m_settings.m_matrix.m_operations[5].m_inputs[1];
            v1461.m_settings.m_matrix.m_operations[5].m_inputs[2] = input.m_settings.m_matrix.m_operations[5].m_inputs[2];
            v1461.m_settings.m_matrix.m_operations[5].m_inputs[3] = input.m_settings.m_matrix.m_operations[5].m_inputs[3];
            v1461.m_settings.m_matrix.m_operations[5].m_inputs[4] = input.m_settings.m_matrix.m_operations[5].m_inputs[4];
            v1461.m_settings.m_matrix.m_operations[5].m_inputs[5] = input.m_settings.m_matrix.m_operations[5].m_inputs[5];
            v1461.m_settings.m_matrix.m_operations[5].m_rhs = input.m_settings.m_matrix.m_operations[5].m_rhs;
            v1461.m_settings.m_matrix.m_operations[5].m_target = input.m_settings.m_matrix.m_operations[5].m_target;
            v1461.m_settings.m_matrix.m_intervals[0] = input.m_settings.m_matrix.m_intervals[0];
            v1461.m_settings.m_matrix.m_intervals[1] = input.m_settings.m_matrix.m_intervals[1];
            v1461.m_settings.m_matrix.m_intervals[2] = input.m_settings.m_matrix.m_intervals[2];
            v1461.m_settings.m_matrix.m_laneChooser[0].m_lens = input.m_settings.m_matrix.m_laneChooser[0].m_lens;
            v1461.m_settings.m_matrix.m_laneChooser[0].m_baseStrategy = input.m_settings.m_matrix.m_laneChooser[0].m_baseStrategy;
            v1461.m_settings.m_matrix.m_laneChooser[0].m_strategy = input.m_settings.m_matrix.m_laneChooser[0].m_strategy;
            v1461.m_settings.m_matrix.m_laneChooser[1].m_lens = input.m_settings.m_matrix.m_laneChooser[1].m_lens;
            v1461.m_settings.m_matrix.m_laneChooser[1].m_baseStrategy = input.m_settings.m_matrix.m_laneChooser[1].m_baseStrategy;
            v1461.m_settings.m_matrix.m_laneChooser[1].m_strategy = input.m_settings.m_matrix.m_laneChooser[1].m_strategy;
            v1461.m_settings.m_matrix.m_laneChooser[2].m_lens = input.m_settings.m_matrix.m_laneChooser[2].m_lens;
            v1461.m_settings.m_matrix.m_laneChooser[2].m_baseStrategy = input.m_settings.m_matrix.m_laneChooser[2].m_baseStrategy;
            v1461.m_settings.m_matrix.m_laneChooser[2].m_strategy = input.m_settings.m_matrix.m_laneChooser[2].m_strategy;
            v1461.m_settings.m_arp.m_settings[0].m_offset = input.m_settings.m_arp.m_settings[0].m_offset;
            v1461.m_settings.m_arp.m_settings[0].m_interval = input.m_settings.m_arp.m_settings[0].m_interval;
            v1461.m_settings.m_arp.m_settings[0].m_pageInterval = input.m_settings.m_arp.m_settings[0].m_pageInterval;
            v1461.m_settings.m_arp.m_settings[0].m_min = input.m_settings.m_arp.m_settings[0].m_min;
            v1461.m_settings.m_arp.m_settings[0].m_max = input.m_settings.m_arp.m_settings[0].m_max;
            v1461.m_settings.m_arp.m_settings[0].m_invert = input.m_settings.m_arp.m_settings[0].m_invert;
            v1461.m_settings.m_arp.m_settings[0].m_retro = input.m_settings.m_arp.m_settings[0].m_retro;
            v1461.m_settings.m_arp.m_settings[0].m_cycle = input.m_settings.m_arp.m_settings[0].m_cycle;
            v1461.m_settings.m_arp.m_settings[0].m_rhythm.m_size = input.m_settings.m_arp.m_settings[0].m_rhythm.m_size;
            v1461.m_settings.m_arp.m_settings[0].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[0].m_rhythm.m_gate;
            v1461.m_settings.m_arp.m_settings[1].m_offset = input.m_settings.m_arp.m_settings[1].m_offset;
            v1461.m_settings.m_arp.m_settings[1].m_interval = input.m_settings.m_arp.m_settings[1].m_interval;
            v1461.m_settings.m_arp.m_settings[1].m_pageInterval = input.m_settings.m_arp.m_settings[1].m_pageInterval;
            v1461.m_settings.m_arp.m_settings[1].m_min = input.m_settings.m_arp.m_settings[1].m_min;
            v1461.m_settings.m_arp.m_settings[1].m_max = input.m_settings.m_arp.m_settings[1].m_max;
            v1461.m_settings.m_arp.m_settings[1].m_invert = input.m_settings.m_arp.m_settings[1].m_invert;
            v1461.m_settings.m_arp.m_settings[1].m_retro = input.m_settings.m_arp.m_settings[1].m_retro;
            v1461.m_settings.m_arp.m_settings[1].m_cycle = input.m_settings.m_arp.m_settings[1].m_cycle;
            v1461.m_settings.m_arp.m_settings[1].m_rhythm.m_size = input.m_settings.m_arp.m_settings[1].m_rhythm.m_size;
            v1461.m_settings.m_arp.m_settings[1].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[1].m_rhythm.m_gate;
            v1461.m_settings.m_arp.m_settings[2].m_offset = input.m_settings.m_arp.m_settings[2].m_offset;
            v1461.m_settings.m_arp.m_settings[2].m_interval = input.m_settings.m_arp.m_settings[2].m_interval;
            v1461.m_settings.m_arp.m_settings[2].m_pageInterval = input.m_settings.m_arp.m_settings[2].m_pageInterval;
            v1461.m_settings.m_arp.m_settings[2].m_min = input.m_settings.m_arp.m_settings[2].m_min;
            v1461.m_settings.m_arp.m_settings[2].m_max = input.m_settings.m_arp.m_settings[2].m_max;
            v1461.m_settings.m_arp.m_settings[2].m_invert = input.m_settings.m_arp.m_settings[2].m_invert;
            v1461.m_settings.m_arp.m_settings[2].m_retro = input.m_settings.m_arp.m_settings[2].m_retro;
            v1461.m_settings.m_arp.m_settings[2].m_cycle = input.m_settings.m_arp.m_settings[2].m_cycle;
            v1461.m_settings.m_arp.m_settings[2].m_rhythm.m_size = input.m_settings.m_arp.m_settings[2].m_rhythm.m_size;
            v1461.m_settings.m_arp.m_settings[2].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[2].m_rhythm.m_gate;
            v1461.m_settings.m_arp.m_settings[3].m_offset = input.m_settings.m_arp.m_settings[3].m_offset;
            v1461.m_settings.m_arp.m_settings[3].m_interval = input.m_settings.m_arp.m_settings[3].m_interval;
            v1461.m_settings.m_arp.m_settings[3].m_pageInterval = input.m_settings.m_arp.m_settings[3].m_pageInterval;
            v1461.m_settings.m_arp.m_settings[3].m_min = input.m_settings.m_arp.m_settings[3].m_min;
            v1461.m_settings.m_arp.m_settings[3].m_max = input.m_settings.m_arp.m_settings[3].m_max;
            v1461.m_settings.m_arp.m_settings[3].m_invert = input.m_settings.m_arp.m_settings[3].m_invert;
            v1461.m_settings.m_arp.m_settings[3].m_retro = input.m_settings.m_arp.m_settings[3].m_retro;
            v1461.m_settings.m_arp.m_settings[3].m_cycle = input.m_settings.m_arp.m_settings[3].m_cycle;
            v1461.m_settings.m_arp.m_settings[3].m_rhythm.m_size = input.m_settings.m_arp.m_settings[3].m_rhythm.m_size;
            v1461.m_settings.m_arp.m_settings[3].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[3].m_rhythm.m_gate;
            v1461.m_settings.m_arp.m_settings[4].m_offset = input.m_settings.m_arp.m_settings[4].m_offset;
            v1461.m_settings.m_arp.m_settings[4].m_interval = input.m_settings.m_arp.m_settings[4].m_interval;
            v1461.m_settings.m_arp.m_settings[4].m_pageInterval = input.m_settings.m_arp.m_settings[4].m_pageInterval;
            v1461.m_settings.m_arp.m_settings[4].m_min = input.m_settings.m_arp.m_settings[4].m_min;
            v1461.m_settings.m_arp.m_settings[4].m_max = input.m_settings.m_arp.m_settings[4].m_max;
            v1461.m_settings.m_arp.m_settings[4].m_invert = input.m_settings.m_arp.m_settings[4].m_invert;
            v1461.m_settings.m_arp.m_settings[4].m_retro = input.m_settings.m_arp.m_settings[4].m_retro;
            v1461.m_settings.m_arp.m_settings[4].m_cycle = input.m_settings.m_arp.m_settings[4].m_cycle;
            v1461.m_settings.m_arp.m_settings[4].m_rhythm.m_size = input.m_settings.m_arp.m_settings[4].m_rhythm.m_size;
            v1461.m_settings.m_arp.m_settings[4].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[4].m_rhythm.m_gate;
            v1461.m_settings.m_arp.m_settings[5].m_offset = input.m_settings.m_arp.m_settings[5].m_offset;
            v1461.m_settings.m_arp.m_settings[5].m_interval = input.m_settings.m_arp.m_settings[5].m_interval;
            v1461.m_settings.m_arp.m_settings[5].m_pageInterval = input.m_settings.m_arp.m_settings[5].m_pageInterval;
            v1461.m_settings.m_arp.m_settings[5].m_min = input.m_settings.m_arp.m_settings[5].m_min;
            v1461.m_settings.m_arp.m_settings[5].m_max = input.m_settings.m_arp.m_settings[5].m_max;
            v1461.m_settings.m_arp.m_settings[5].m_invert = input.m_settings.m_arp.m_settings[5].m_invert;
            v1461.m_settings.m_arp.m_settings[5].m_retro = input.m_settings.m_arp.m_settings[5].m_retro;
            v1461.m_settings.m_arp.m_settings[5].m_cycle = input.m_settings.m_arp.m_settings[5].m_cycle;
            v1461.m_settings.m_arp.m_settings[5].m_rhythm.m_size = input.m_settings.m_arp.m_settings[5].m_rhythm.m_size;
            v1461.m_settings.m_arp.m_settings[5].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[5].m_rhythm.m_gate;
            v1461.m_settings.m_arp.m_settings[6].m_offset = input.m_settings.m_arp.m_settings[6].m_offset;
            v1461.m_settings.m_arp.m_settings[6].m_interval = input.m_settings.m_arp.m_settings[6].m_interval;
            v1461.m_settings.m_arp.m_settings[6].m_pageInterval = input.m_settings.m_arp.m_settings[6].m_pageInterval;
            v1461.m_settings.m_arp.m_settings[6].m_min = input.m_settings.m_arp.m_settings[6].m_min;
            v1461.m_settings.m_arp.m_settings[6].m_max = input.m_settings.m_arp.m_settings[6].m_max;
            v1461.m_settings.m_arp.m_settings[6].m_invert = input.m_settings.m_arp.m_settings[6].m_invert;
            v1461.m_settings.m_arp.m_settings[6].m_retro = input.m_settings.m_arp.m_settings[6].m_retro;
            v1461.m_settings.m_arp.m_settings[6].m_cycle = input.m_settings.m_arp.m_settings[6].m_cycle;
            v1461.m_settings.m_arp.m_settings[6].m_rhythm.m_size = input.m_settings.m_arp.m_settings[6].m_rhythm.m_size;
            v1461.m_settings.m_arp.m_settings[6].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[6].m_rhythm.m_gate;
            v1461.m_settings.m_arp.m_settings[7].m_offset = input.m_settings.m_arp.m_settings[7].m_offset;
            v1461.m_settings.m_arp.m_settings[7].m_interval = input.m_settings.m_arp.m_settings[7].m_interval;
            v1461.m_settings.m_arp.m_settings[7].m_pageInterval = input.m_settings.m_arp.m_settings[7].m_pageInterval;
            v1461.m_settings.m_arp.m_settings[7].m_min = input.m_settings.m_arp.m_settings[7].m_min;
            v1461.m_settings.m_arp.m_settings[7].m_max = input.m_settings.m_arp.m_settings[7].m_max;
            v1461.m_settings.m_arp.m_settings[7].m_invert = input.m_settings.m_arp.m_settings[7].m_invert;
            v1461.m_settings.m_arp.m_settings[7].m_retro = input.m_settings.m_arp.m_settings[7].m_retro;
            v1461.m_settings.m_arp.m_settings[7].m_cycle = input.m_settings.m_arp.m_settings[7].m_cycle;
            v1461.m_settings.m_arp.m_settings[7].m_rhythm.m_size = input.m_settings.m_arp.m_settings[7].m_rhythm.m_size;
            v1461.m_settings.m_arp.m_settings[7].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[7].m_rhythm.m_gate;
            v1461.m_settings.m_arp.m_settings[8].m_offset = input.m_settings.m_arp.m_settings[8].m_offset;
            v1461.m_settings.m_arp.m_settings[8].m_interval = input.m_settings.m_arp.m_settings[8].m_interval;
            v1461.m_settings.m_arp.m_settings[8].m_pageInterval = input.m_settings.m_arp.m_settings[8].m_pageInterval;
            v1461.m_settings.m_arp.m_settings[8].m_min = input.m_settings.m_arp.m_settings[8].m_min;
            v1461.m_settings.m_arp.m_settings[8].m_max = input.m_settings.m_arp.m_settings[8].m_max;
            v1461.m_settings.m_arp.m_settings[8].m_invert = input.m_settings.m_arp.m_settings[8].m_invert;
            v1461.m_settings.m_arp.m_settings[8].m_retro = input.m_settings.m_arp.m_settings[8].m_retro;
            v1461.m_settings.m_arp.m_settings[8].m_cycle = input.m_settings.m_arp.m_settings[8].m_cycle;
            v1461.m_settings.m_arp.m_settings[8].m_rhythm.m_size = input.m_settings.m_arp.m_settings[8].m_rhythm.m_size;
            v1461.m_settings.m_arp.m_settings[8].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[8].m_rhythm.m_gate;
            v1461.m_settings.m_arp.m_clock[0].m_present = input.m_settings.m_arp.m_clock[0].m_present;
            v1461.m_settings.m_arp.m_clock[0].m_value = input.m_settings.m_arp.m_clock[0].m_value;
            v1461.m_settings.m_arp.m_clock[1].m_present = input.m_settings.m_arp.m_clock[1].m_present;
            v1461.m_settings.m_arp.m_clock[1].m_value = input.m_settings.m_arp.m_clock[1].m_value;
            v1461.m_settings.m_arp.m_clock[2].m_present = input.m_settings.m_arp.m_clock[2].m_present;
            v1461.m_settings.m_arp.m_clock[2].m_value = input.m_settings.m_arp.m_clock[2].m_value;
            v1461.m_settings.m_arp.m_reset[0].m_present = input.m_settings.m_arp.m_reset[0].m_present;
            v1461.m_settings.m_arp.m_reset[0].m_value = input.m_settings.m_arp.m_reset[0].m_value;
            v1461.m_settings.m_arp.m_reset[1].m_present = input.m_settings.m_arp.m_reset[1].m_present;
            v1461.m_settings.m_arp.m_reset[1].m_value = input.m_settings.m_arp.m_reset[1].m_value;
            v1461.m_settings.m_arp.m_reset[2].m_present = input.m_settings.m_arp.m_reset[2].m_present;
            v1461.m_settings.m_arp.m_reset[2].m_value = input.m_settings.m_arp.m_reset[2].m_value;
            v1461.m_settings.m_routing.m_onPitchChange = input.m_settings.m_routing.m_onPitchChange;
            v1461.m_settings.m_routing.m_onSubTrigger = input.m_settings.m_routing.m_onSubTrigger;
            v1461.m_settings.m_routing.m_muted = input.m_settings.m_routing.m_muted;
            v1461.m_settings.m_routing.m_unisonMaster[0].m_present = input.m_settings.m_routing.m_unisonMaster[0].m_present;
            v1461.m_settings.m_routing.m_unisonMaster[0].m_value = input.m_settings.m_routing.m_unisonMaster[0].m_value;
            v1461.m_settings.m_routing.m_unisonMaster[1].m_present = input.m_settings.m_routing.m_unisonMaster[1].m_present;
            v1461.m_settings.m_routing.m_unisonMaster[1].m_value = input.m_settings.m_routing.m_unisonMaster[1].m_value;
            v1461.m_settings.m_routing.m_unisonMaster[2].m_present = input.m_settings.m_routing.m_unisonMaster[2].m_present;
            v1461.m_settings.m_routing.m_unisonMaster[2].m_value = input.m_settings.m_routing.m_unisonMaster[2].m_value;
            v1461.m_settings.m_routing.m_interrupts[0] = input.m_settings.m_routing.m_interrupts[0];
            v1461.m_settings.m_routing.m_interrupts[1] = input.m_settings.m_routing.m_interrupts[1];
            v1461.m_settings.m_routing.m_interrupts[2] = input.m_settings.m_routing.m_interrupts[2];
            v1461.m_settings.m_octaveOffset[0] = input.m_settings.m_octaveOffset[0];
            v1461.m_settings.m_octaveOffset[1] = input.m_settings.m_octaveOffset[1];
            v1461.m_settings.m_octaveOffset[2] = input.m_settings.m_octaveOffset[2];
            v1461.m_settings.m_octaveOffset[3] = input.m_settings.m_octaveOffset[3];
            v1461.m_settings.m_octaveOffset[4] = input.m_settings.m_octaveOffset[4];
            v1461.m_settings.m_octaveOffset[5] = input.m_settings.m_octaveOffset[5];
            v1461.m_settings.m_octaveOffset[6] = input.m_settings.m_octaveOffset[6];
            v1461.m_settings.m_octaveOffset[7] = input.m_settings.m_octaveOffset[7];
            v1461.m_settings.m_octaveOffset[8] = input.m_settings.m_octaveOffset[8];
            v1461.m_anyChange = true;
            v1461.m_change.m_time.m_period[0] = std::get<3>(input.m_clock.m_sample.m_loops[0]);
            v1461.m_change.m_time.m_period[1] = std::get<3>(input.m_clock.m_sample.m_loops[1]);
            v1461.m_change.m_time.m_period[2] = std::get<3>(input.m_clock.m_sample.m_loops[2]);
            v1461.m_change.m_time.m_period[3] = std::get<3>(input.m_clock.m_sample.m_loops[3]);
            v1461.m_change.m_time.m_period[4] = std::get<3>(input.m_clock.m_sample.m_loops[4]);
            v1461.m_change.m_time.m_period[5] = std::get<3>(input.m_clock.m_sample.m_loops[5]);
            v1461.m_change.m_time.m_rhythm[0].m_gates.m_size = v5;
            v1461.m_change.m_time.m_rhythm[0].m_gates.m_gate = v6;
            v1461.m_change.m_time.m_rhythm[0].m_reset.m_present = v3;
            v1461.m_change.m_time.m_rhythm[0].m_reset.m_value = v4;
            v1461.m_change.m_time.m_rhythm[1].m_gates.m_size = v12;
            v1461.m_change.m_time.m_rhythm[1].m_gates.m_gate = v13;
            v1461.m_change.m_time.m_rhythm[1].m_reset.m_present = v10;
            v1461.m_change.m_time.m_rhythm[1].m_reset.m_value = v11;
            v1461.m_change.m_time.m_rhythm[2].m_gates.m_size = v19;
            v1461.m_change.m_time.m_rhythm[2].m_gates.m_gate = v20;
            v1461.m_change.m_time.m_rhythm[2].m_reset.m_present = v17;
            v1461.m_change.m_time.m_rhythm[2].m_reset.m_value = v18;
            v1461.m_change.m_time.m_rhythm[3].m_gates.m_size = v26;
            v1461.m_change.m_time.m_rhythm[3].m_gates.m_gate = v27;
            v1461.m_change.m_time.m_rhythm[3].m_reset.m_present = v24;
            v1461.m_change.m_time.m_rhythm[3].m_reset.m_value = v25;
            v1461.m_change.m_time.m_rhythm[4].m_gates.m_size = v33;
            v1461.m_change.m_time.m_rhythm[4].m_gates.m_gate = v34;
            v1461.m_change.m_time.m_rhythm[4].m_reset.m_present = v31;
            v1461.m_change.m_time.m_rhythm[4].m_reset.m_value = v32;
            v1461.m_change.m_time.m_rhythm[5].m_gates.m_size = v40;
            v1461.m_change.m_time.m_rhythm[5].m_gates.m_gate = v41;
            v1461.m_change.m_time.m_rhythm[5].m_reset.m_present = v38;
            v1461.m_change.m_time.m_rhythm[5].m_reset.m_value = v39;
            v1461.m_change.m_currentTick = v44;
            v1461.m_change.m_previousTick.m_present = v47;
            v1461.m_change.m_previousTick.m_value = v48;
            v1461.m_sample.m_modulatedPhase = input.m_clock.m_sample.m_modulatedPhase;
            v1461.m_sample.m_deltas.m_deltaPhase = input.m_clock.m_sample.m_modulatedPhaseIncrement;
            v1461.m_sample.m_deltas.m_releaseDelta = input.m_clock.m_nominalIncrement;
            v1461.m_sample.m_transportRunning = input.m_running;
            v1461.m_sample.m_clockRunning = input.m_clock.m_sample.m_running;
            v1461.m_sample.m_started = input.m_clock.m_sample.m_started;
            v1461.m_sample.m_turnaround.m_present = v1458;
            v1461.m_sample.m_turnaround.m_value.m_phase = v1459;
            v1461.m_sample.m_turnaround.m_value.m_previousCrossing = v1460;
            [[maybe_unused]] const auto v1462 = NonagonProcess::Process(state.m_core, v1461);
            const bool v1463 = v1462.m_change.m_present;
            const unsigned short v1464 = v1462.m_change.m_value.m_noteStarted;
            const bool v1465 = v1462.m_change.m_value.m_crossings[0].m_present;
            const double v1466 = v1462.m_change.m_value.m_crossings[0].m_value.m_phase;
            const unsigned v1467 = v1462.m_change.m_value.m_crossings[0].m_value.m_direction;
            const bool v1468 = v1462.m_change.m_value.m_crossings[1].m_present;
            const double v1469 = v1462.m_change.m_value.m_crossings[1].m_value.m_phase;
            const unsigned v1470 = v1462.m_change.m_value.m_crossings[1].m_value.m_direction;
            const bool v1471 = v1462.m_change.m_value.m_crossings[2].m_present;
            const double v1472 = v1462.m_change.m_value.m_crossings[2].m_value.m_phase;
            const unsigned v1473 = v1462.m_change.m_value.m_crossings[2].m_value.m_direction;
            const bool v1474 = v1462.m_change.m_value.m_started;
            const unsigned short v1475 = v1462.m_controls.m_gate;
            const unsigned short v1476 = v1462.m_controls.m_preGate;
            const unsigned char v1477 = v1462.m_controls.m_ahd[0].m_events.m_trigger;
            const unsigned char v1478 = v1462.m_controls.m_ahd[0].m_events.m_release;
            const double v1479 = v1462.m_controls.m_ahd[0].m_events.m_holdFactor;
            const bool v1480 = v1462.m_controls.m_ahd[0].m_events.m_voiceCellCrossed;
            const double v1481 = v1462.m_controls.m_ahd[0].m_events.m_subsampleTrigger;
            const double v1482 = v1462.m_controls.m_ahd[0].m_deltas.m_deltaPhase;
            const double v1483 = v1462.m_controls.m_ahd[0].m_deltas.m_releaseDelta;
            const bool v1484 = v1462.m_controls.m_ahd[0].m_turnaroundPhase.m_present;
            const double v1485 = v1462.m_controls.m_ahd[0].m_turnaroundPhase.m_value;
            const unsigned char v1486 = v1462.m_controls.m_ahd[1].m_events.m_trigger;
            const unsigned char v1487 = v1462.m_controls.m_ahd[1].m_events.m_release;
            const double v1488 = v1462.m_controls.m_ahd[1].m_events.m_holdFactor;
            const bool v1489 = v1462.m_controls.m_ahd[1].m_events.m_voiceCellCrossed;
            const double v1490 = v1462.m_controls.m_ahd[1].m_events.m_subsampleTrigger;
            const double v1491 = v1462.m_controls.m_ahd[1].m_deltas.m_deltaPhase;
            const double v1492 = v1462.m_controls.m_ahd[1].m_deltas.m_releaseDelta;
            const bool v1493 = v1462.m_controls.m_ahd[1].m_turnaroundPhase.m_present;
            const double v1494 = v1462.m_controls.m_ahd[1].m_turnaroundPhase.m_value;
            const unsigned char v1495 = v1462.m_controls.m_ahd[2].m_events.m_trigger;
            const unsigned char v1496 = v1462.m_controls.m_ahd[2].m_events.m_release;
            const double v1497 = v1462.m_controls.m_ahd[2].m_events.m_holdFactor;
            const bool v1498 = v1462.m_controls.m_ahd[2].m_events.m_voiceCellCrossed;
            const double v1499 = v1462.m_controls.m_ahd[2].m_events.m_subsampleTrigger;
            const double v1500 = v1462.m_controls.m_ahd[2].m_deltas.m_deltaPhase;
            const double v1501 = v1462.m_controls.m_ahd[2].m_deltas.m_releaseDelta;
            const bool v1502 = v1462.m_controls.m_ahd[2].m_turnaroundPhase.m_present;
            const double v1503 = v1462.m_controls.m_ahd[2].m_turnaroundPhase.m_value;
            const double v1504 = v1462.m_controls.m_phase;
            const bool v1505 = v1462.m_controls.m_transportRunning;
            const bool v1506 = true;
            const bool v1507 = input.m_running;
            const bool v1508 = true;
            state.m_packet.m_change.m_present = v1463;
            state.m_packet.m_change.m_value.m_noteStarted = v1464;
            state.m_packet.m_change.m_value.m_crossings[0].m_present = v1465;
            state.m_packet.m_change.m_value.m_crossings[0].m_value.m_phase = v1466;
            state.m_packet.m_change.m_value.m_crossings[0].m_value.m_direction = v1467;
            state.m_packet.m_change.m_value.m_crossings[1].m_present = v1468;
            state.m_packet.m_change.m_value.m_crossings[1].m_value.m_phase = v1469;
            state.m_packet.m_change.m_value.m_crossings[1].m_value.m_direction = v1470;
            state.m_packet.m_change.m_value.m_crossings[2].m_present = v1471;
            state.m_packet.m_change.m_value.m_crossings[2].m_value.m_phase = v1472;
            state.m_packet.m_change.m_value.m_crossings[2].m_value.m_direction = v1473;
            state.m_packet.m_change.m_value.m_started = v1474;
            state.m_packet.m_controls.m_gate = v1475;
            state.m_packet.m_controls.m_preGate = v1476;
            state.m_packet.m_controls.m_ahd[0].m_events.m_trigger = v1477;
            state.m_packet.m_controls.m_ahd[0].m_events.m_release = v1478;
            state.m_packet.m_controls.m_ahd[0].m_events.m_holdFactor = v1479;
            state.m_packet.m_controls.m_ahd[0].m_events.m_voiceCellCrossed = v1480;
            state.m_packet.m_controls.m_ahd[0].m_events.m_subsampleTrigger = v1481;
            state.m_packet.m_controls.m_ahd[0].m_deltas.m_deltaPhase = v1482;
            state.m_packet.m_controls.m_ahd[0].m_deltas.m_releaseDelta = v1483;
            state.m_packet.m_controls.m_ahd[0].m_turnaroundPhase.m_present = v1484;
            state.m_packet.m_controls.m_ahd[0].m_turnaroundPhase.m_value = v1485;
            state.m_packet.m_controls.m_ahd[1].m_events.m_trigger = v1486;
            state.m_packet.m_controls.m_ahd[1].m_events.m_release = v1487;
            state.m_packet.m_controls.m_ahd[1].m_events.m_holdFactor = v1488;
            state.m_packet.m_controls.m_ahd[1].m_events.m_voiceCellCrossed = v1489;
            state.m_packet.m_controls.m_ahd[1].m_events.m_subsampleTrigger = v1490;
            state.m_packet.m_controls.m_ahd[1].m_deltas.m_deltaPhase = v1491;
            state.m_packet.m_controls.m_ahd[1].m_deltas.m_releaseDelta = v1492;
            state.m_packet.m_controls.m_ahd[1].m_turnaroundPhase.m_present = v1493;
            state.m_packet.m_controls.m_ahd[1].m_turnaroundPhase.m_value = v1494;
            state.m_packet.m_controls.m_ahd[2].m_events.m_trigger = v1495;
            state.m_packet.m_controls.m_ahd[2].m_events.m_release = v1496;
            state.m_packet.m_controls.m_ahd[2].m_events.m_holdFactor = v1497;
            state.m_packet.m_controls.m_ahd[2].m_events.m_voiceCellCrossed = v1498;
            state.m_packet.m_controls.m_ahd[2].m_events.m_subsampleTrigger = v1499;
            state.m_packet.m_controls.m_ahd[2].m_deltas.m_deltaPhase = v1500;
            state.m_packet.m_controls.m_ahd[2].m_deltas.m_releaseDelta = v1501;
            state.m_packet.m_controls.m_ahd[2].m_turnaroundPhase.m_present = v1502;
            state.m_packet.m_controls.m_ahd[2].m_turnaroundPhase.m_value = v1503;
            state.m_packet.m_controls.m_phase = v1504;
            state.m_packet.m_controls.m_transportRunning = v1505;
            state.m_initialized = v1506;
            state.m_running = v1507;
            state.m_changed = v1508;
            if (v1462.m_change.m_present)
            {
                struct loop_v1509_Type
                {
                };

                [[maybe_unused]] loop_v1509_Type loop_v1509;
                for (std::size_t v1510 = 0; v1510 < 9; ++v1510)
                {
                    const bool v1511 = (((((v1462.m_change.m_value.m_noteStarted) >> v1510) & 1u) != 0) == true);
                    if (v1511)
                    {
                        const double v1512 = static_cast<double>(state.m_core.m_heldNote[v1510].m_pitch.m_value.m_octave);
                        const double v1513 = (v1512 + state.m_core.m_heldNote[v1510].m_pitch.m_value.m_fractionOctaves);
                        const double v1514 = static_cast<double>(state.m_core.m_heldNote[v1510].m_octave);
                        const double v1515 = (v1513 + v1514);
                        const std::uint8_t v1516 = static_cast<std::uint8_t>(0);
                        const bool v1517 = (state.m_core.m_heldNote[v1510].m_pitch.m_selectedSection.m_total[0] == v1516);
                        bool v1518;
                        if (v1517)
                        {
                            v1518 = true;
                        }
                        else
                        {
                            v1518 = false;
                        }

                        const bool v1519 = (v1518 == true);
                        double v1525;
                        if (v1519)
                        {
                            v1525 = 0.0;
                        }
                        else
                        {
                            const size_t v1520 = static_cast<size_t>(state.m_core.m_heldNote[v1510].m_pitch.m_selectedSection.m_high[0]);
                            const double v1521 = static_cast<double>(v1520);
                            const size_t v1522 = static_cast<size_t>(state.m_core.m_heldNote[v1510].m_pitch.m_selectedSection.m_total[0]);
                            const double v1523 = static_cast<double>(v1522);
                            const double v1524 = (v1521 / v1523);
                            v1525 = v1524;
                        }

                        const std::uint8_t v1526 = static_cast<std::uint8_t>(0);
                        const bool v1527 = (state.m_core.m_heldNote[v1510].m_pitch.m_selectedSection.m_total[1] == v1526);
                        bool v1528;
                        if (v1527)
                        {
                            v1528 = true;
                        }
                        else
                        {
                            v1528 = false;
                        }

                        const bool v1529 = (v1528 == true);
                        double v1535;
                        if (v1529)
                        {
                            v1535 = 0.0;
                        }
                        else
                        {
                            const size_t v1530 = static_cast<size_t>(state.m_core.m_heldNote[v1510].m_pitch.m_selectedSection.m_high[1]);
                            const double v1531 = static_cast<double>(v1530);
                            const size_t v1532 = static_cast<size_t>(state.m_core.m_heldNote[v1510].m_pitch.m_selectedSection.m_total[1]);
                            const double v1533 = static_cast<double>(v1532);
                            const double v1534 = (v1531 / v1533);
                            v1535 = v1534;
                        }

                        const std::uint8_t v1536 = static_cast<std::uint8_t>(0);
                        const bool v1537 = (state.m_core.m_heldNote[v1510].m_pitch.m_selectedSection.m_total[2] == v1536);
                        bool v1538;
                        if (v1537)
                        {
                            v1538 = true;
                        }
                        else
                        {
                            v1538 = false;
                        }

                        const bool v1539 = (v1538 == true);
                        double v1545;
                        if (v1539)
                        {
                            v1545 = 0.0;
                        }
                        else
                        {
                            const size_t v1540 = static_cast<size_t>(state.m_core.m_heldNote[v1510].m_pitch.m_selectedSection.m_high[2]);
                            const double v1541 = static_cast<double>(v1540);
                            const size_t v1542 = static_cast<size_t>(state.m_core.m_heldNote[v1510].m_pitch.m_selectedSection.m_total[2]);
                            const double v1543 = static_cast<double>(v1542);
                            const double v1544 = (v1541 / v1543);
                            v1545 = v1544;
                        }

                        const float v1546 = static_cast<float>(v1515);
                        state.m_notes.m_voltPerOct[v1510] = v1546;
                        const float v1547 = static_cast<float>(v1525);
                        const float v1548 = static_cast<float>(v1535);
                        const float v1549 = static_cast<float>(v1545);
                        state.m_notes.m_extraTimbre[v1510][0] = v1547;
                        state.m_notes.m_extraTimbre[v1510][1] = v1548;
                        state.m_notes.m_extraTimbre[v1510][2] = v1549;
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
        else
        {
            const bool v1550 = (input.m_running == true);
            bool v1612;
            double v1613;
            unsigned char v1614;
            if (v1550)
            {
                bool v1609;
                double v1610;
                unsigned char v1611;
                if (input.m_clock.m_sample.m_turnaroundPhase.m_present)
                {
                    const bool v1593 = state.m_packet.m_controls.m_transportRunning;
                    const bool v1594 = (v1593 == true);
                    bool v1606;
                    double v1607;
                    unsigned char v1608;
                    if (v1594)
                    {
                        unsigned char v1595{};
                        for (std::size_t v1596 = 0; v1596 < 3; ++v1596)
                        {
                            const bool v1600 = state.m_packet.m_controls.m_ahd[v1596].m_events.m_voiceCellCrossed;
                            v1595 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1600) << v1596);
                        }

                        v1606 = true;
                        v1607 = input.m_clock.m_sample.m_turnaroundPhase.m_value;
                        v1608 = v1595;
                    }
                    else
                    {
                        v1606 = false;
                        v1607 = double{};
                        v1608 = static_cast<unsigned char>(0);
                    }

                    v1609 = v1606;
                    v1610 = v1607;
                    v1611 = v1608;
                }
                else
                {
                    v1609 = false;
                    v1610 = double{};
                    v1611 = static_cast<unsigned char>(0);
                }

                v1612 = v1609;
                v1613 = v1610;
                v1614 = v1611;
            }
            else
            {
                v1612 = false;
                v1613 = double{};
                v1614 = static_cast<unsigned char>(0);
            }

            NonagonProcess::Input v1615;
            v1615.m_settings.m_matrix.m_operations[0].m_inputs[0] = input.m_settings.m_matrix.m_operations[0].m_inputs[0];
            v1615.m_settings.m_matrix.m_operations[0].m_inputs[1] = input.m_settings.m_matrix.m_operations[0].m_inputs[1];
            v1615.m_settings.m_matrix.m_operations[0].m_inputs[2] = input.m_settings.m_matrix.m_operations[0].m_inputs[2];
            v1615.m_settings.m_matrix.m_operations[0].m_inputs[3] = input.m_settings.m_matrix.m_operations[0].m_inputs[3];
            v1615.m_settings.m_matrix.m_operations[0].m_inputs[4] = input.m_settings.m_matrix.m_operations[0].m_inputs[4];
            v1615.m_settings.m_matrix.m_operations[0].m_inputs[5] = input.m_settings.m_matrix.m_operations[0].m_inputs[5];
            v1615.m_settings.m_matrix.m_operations[0].m_rhs = input.m_settings.m_matrix.m_operations[0].m_rhs;
            v1615.m_settings.m_matrix.m_operations[0].m_target = input.m_settings.m_matrix.m_operations[0].m_target;
            v1615.m_settings.m_matrix.m_operations[1].m_inputs[0] = input.m_settings.m_matrix.m_operations[1].m_inputs[0];
            v1615.m_settings.m_matrix.m_operations[1].m_inputs[1] = input.m_settings.m_matrix.m_operations[1].m_inputs[1];
            v1615.m_settings.m_matrix.m_operations[1].m_inputs[2] = input.m_settings.m_matrix.m_operations[1].m_inputs[2];
            v1615.m_settings.m_matrix.m_operations[1].m_inputs[3] = input.m_settings.m_matrix.m_operations[1].m_inputs[3];
            v1615.m_settings.m_matrix.m_operations[1].m_inputs[4] = input.m_settings.m_matrix.m_operations[1].m_inputs[4];
            v1615.m_settings.m_matrix.m_operations[1].m_inputs[5] = input.m_settings.m_matrix.m_operations[1].m_inputs[5];
            v1615.m_settings.m_matrix.m_operations[1].m_rhs = input.m_settings.m_matrix.m_operations[1].m_rhs;
            v1615.m_settings.m_matrix.m_operations[1].m_target = input.m_settings.m_matrix.m_operations[1].m_target;
            v1615.m_settings.m_matrix.m_operations[2].m_inputs[0] = input.m_settings.m_matrix.m_operations[2].m_inputs[0];
            v1615.m_settings.m_matrix.m_operations[2].m_inputs[1] = input.m_settings.m_matrix.m_operations[2].m_inputs[1];
            v1615.m_settings.m_matrix.m_operations[2].m_inputs[2] = input.m_settings.m_matrix.m_operations[2].m_inputs[2];
            v1615.m_settings.m_matrix.m_operations[2].m_inputs[3] = input.m_settings.m_matrix.m_operations[2].m_inputs[3];
            v1615.m_settings.m_matrix.m_operations[2].m_inputs[4] = input.m_settings.m_matrix.m_operations[2].m_inputs[4];
            v1615.m_settings.m_matrix.m_operations[2].m_inputs[5] = input.m_settings.m_matrix.m_operations[2].m_inputs[5];
            v1615.m_settings.m_matrix.m_operations[2].m_rhs = input.m_settings.m_matrix.m_operations[2].m_rhs;
            v1615.m_settings.m_matrix.m_operations[2].m_target = input.m_settings.m_matrix.m_operations[2].m_target;
            v1615.m_settings.m_matrix.m_operations[3].m_inputs[0] = input.m_settings.m_matrix.m_operations[3].m_inputs[0];
            v1615.m_settings.m_matrix.m_operations[3].m_inputs[1] = input.m_settings.m_matrix.m_operations[3].m_inputs[1];
            v1615.m_settings.m_matrix.m_operations[3].m_inputs[2] = input.m_settings.m_matrix.m_operations[3].m_inputs[2];
            v1615.m_settings.m_matrix.m_operations[3].m_inputs[3] = input.m_settings.m_matrix.m_operations[3].m_inputs[3];
            v1615.m_settings.m_matrix.m_operations[3].m_inputs[4] = input.m_settings.m_matrix.m_operations[3].m_inputs[4];
            v1615.m_settings.m_matrix.m_operations[3].m_inputs[5] = input.m_settings.m_matrix.m_operations[3].m_inputs[5];
            v1615.m_settings.m_matrix.m_operations[3].m_rhs = input.m_settings.m_matrix.m_operations[3].m_rhs;
            v1615.m_settings.m_matrix.m_operations[3].m_target = input.m_settings.m_matrix.m_operations[3].m_target;
            v1615.m_settings.m_matrix.m_operations[4].m_inputs[0] = input.m_settings.m_matrix.m_operations[4].m_inputs[0];
            v1615.m_settings.m_matrix.m_operations[4].m_inputs[1] = input.m_settings.m_matrix.m_operations[4].m_inputs[1];
            v1615.m_settings.m_matrix.m_operations[4].m_inputs[2] = input.m_settings.m_matrix.m_operations[4].m_inputs[2];
            v1615.m_settings.m_matrix.m_operations[4].m_inputs[3] = input.m_settings.m_matrix.m_operations[4].m_inputs[3];
            v1615.m_settings.m_matrix.m_operations[4].m_inputs[4] = input.m_settings.m_matrix.m_operations[4].m_inputs[4];
            v1615.m_settings.m_matrix.m_operations[4].m_inputs[5] = input.m_settings.m_matrix.m_operations[4].m_inputs[5];
            v1615.m_settings.m_matrix.m_operations[4].m_rhs = input.m_settings.m_matrix.m_operations[4].m_rhs;
            v1615.m_settings.m_matrix.m_operations[4].m_target = input.m_settings.m_matrix.m_operations[4].m_target;
            v1615.m_settings.m_matrix.m_operations[5].m_inputs[0] = input.m_settings.m_matrix.m_operations[5].m_inputs[0];
            v1615.m_settings.m_matrix.m_operations[5].m_inputs[1] = input.m_settings.m_matrix.m_operations[5].m_inputs[1];
            v1615.m_settings.m_matrix.m_operations[5].m_inputs[2] = input.m_settings.m_matrix.m_operations[5].m_inputs[2];
            v1615.m_settings.m_matrix.m_operations[5].m_inputs[3] = input.m_settings.m_matrix.m_operations[5].m_inputs[3];
            v1615.m_settings.m_matrix.m_operations[5].m_inputs[4] = input.m_settings.m_matrix.m_operations[5].m_inputs[4];
            v1615.m_settings.m_matrix.m_operations[5].m_inputs[5] = input.m_settings.m_matrix.m_operations[5].m_inputs[5];
            v1615.m_settings.m_matrix.m_operations[5].m_rhs = input.m_settings.m_matrix.m_operations[5].m_rhs;
            v1615.m_settings.m_matrix.m_operations[5].m_target = input.m_settings.m_matrix.m_operations[5].m_target;
            v1615.m_settings.m_matrix.m_intervals[0] = input.m_settings.m_matrix.m_intervals[0];
            v1615.m_settings.m_matrix.m_intervals[1] = input.m_settings.m_matrix.m_intervals[1];
            v1615.m_settings.m_matrix.m_intervals[2] = input.m_settings.m_matrix.m_intervals[2];
            v1615.m_settings.m_matrix.m_laneChooser[0].m_lens = input.m_settings.m_matrix.m_laneChooser[0].m_lens;
            v1615.m_settings.m_matrix.m_laneChooser[0].m_baseStrategy = input.m_settings.m_matrix.m_laneChooser[0].m_baseStrategy;
            v1615.m_settings.m_matrix.m_laneChooser[0].m_strategy = input.m_settings.m_matrix.m_laneChooser[0].m_strategy;
            v1615.m_settings.m_matrix.m_laneChooser[1].m_lens = input.m_settings.m_matrix.m_laneChooser[1].m_lens;
            v1615.m_settings.m_matrix.m_laneChooser[1].m_baseStrategy = input.m_settings.m_matrix.m_laneChooser[1].m_baseStrategy;
            v1615.m_settings.m_matrix.m_laneChooser[1].m_strategy = input.m_settings.m_matrix.m_laneChooser[1].m_strategy;
            v1615.m_settings.m_matrix.m_laneChooser[2].m_lens = input.m_settings.m_matrix.m_laneChooser[2].m_lens;
            v1615.m_settings.m_matrix.m_laneChooser[2].m_baseStrategy = input.m_settings.m_matrix.m_laneChooser[2].m_baseStrategy;
            v1615.m_settings.m_matrix.m_laneChooser[2].m_strategy = input.m_settings.m_matrix.m_laneChooser[2].m_strategy;
            v1615.m_settings.m_arp.m_settings[0].m_offset = input.m_settings.m_arp.m_settings[0].m_offset;
            v1615.m_settings.m_arp.m_settings[0].m_interval = input.m_settings.m_arp.m_settings[0].m_interval;
            v1615.m_settings.m_arp.m_settings[0].m_pageInterval = input.m_settings.m_arp.m_settings[0].m_pageInterval;
            v1615.m_settings.m_arp.m_settings[0].m_min = input.m_settings.m_arp.m_settings[0].m_min;
            v1615.m_settings.m_arp.m_settings[0].m_max = input.m_settings.m_arp.m_settings[0].m_max;
            v1615.m_settings.m_arp.m_settings[0].m_invert = input.m_settings.m_arp.m_settings[0].m_invert;
            v1615.m_settings.m_arp.m_settings[0].m_retro = input.m_settings.m_arp.m_settings[0].m_retro;
            v1615.m_settings.m_arp.m_settings[0].m_cycle = input.m_settings.m_arp.m_settings[0].m_cycle;
            v1615.m_settings.m_arp.m_settings[0].m_rhythm.m_size = input.m_settings.m_arp.m_settings[0].m_rhythm.m_size;
            v1615.m_settings.m_arp.m_settings[0].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[0].m_rhythm.m_gate;
            v1615.m_settings.m_arp.m_settings[1].m_offset = input.m_settings.m_arp.m_settings[1].m_offset;
            v1615.m_settings.m_arp.m_settings[1].m_interval = input.m_settings.m_arp.m_settings[1].m_interval;
            v1615.m_settings.m_arp.m_settings[1].m_pageInterval = input.m_settings.m_arp.m_settings[1].m_pageInterval;
            v1615.m_settings.m_arp.m_settings[1].m_min = input.m_settings.m_arp.m_settings[1].m_min;
            v1615.m_settings.m_arp.m_settings[1].m_max = input.m_settings.m_arp.m_settings[1].m_max;
            v1615.m_settings.m_arp.m_settings[1].m_invert = input.m_settings.m_arp.m_settings[1].m_invert;
            v1615.m_settings.m_arp.m_settings[1].m_retro = input.m_settings.m_arp.m_settings[1].m_retro;
            v1615.m_settings.m_arp.m_settings[1].m_cycle = input.m_settings.m_arp.m_settings[1].m_cycle;
            v1615.m_settings.m_arp.m_settings[1].m_rhythm.m_size = input.m_settings.m_arp.m_settings[1].m_rhythm.m_size;
            v1615.m_settings.m_arp.m_settings[1].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[1].m_rhythm.m_gate;
            v1615.m_settings.m_arp.m_settings[2].m_offset = input.m_settings.m_arp.m_settings[2].m_offset;
            v1615.m_settings.m_arp.m_settings[2].m_interval = input.m_settings.m_arp.m_settings[2].m_interval;
            v1615.m_settings.m_arp.m_settings[2].m_pageInterval = input.m_settings.m_arp.m_settings[2].m_pageInterval;
            v1615.m_settings.m_arp.m_settings[2].m_min = input.m_settings.m_arp.m_settings[2].m_min;
            v1615.m_settings.m_arp.m_settings[2].m_max = input.m_settings.m_arp.m_settings[2].m_max;
            v1615.m_settings.m_arp.m_settings[2].m_invert = input.m_settings.m_arp.m_settings[2].m_invert;
            v1615.m_settings.m_arp.m_settings[2].m_retro = input.m_settings.m_arp.m_settings[2].m_retro;
            v1615.m_settings.m_arp.m_settings[2].m_cycle = input.m_settings.m_arp.m_settings[2].m_cycle;
            v1615.m_settings.m_arp.m_settings[2].m_rhythm.m_size = input.m_settings.m_arp.m_settings[2].m_rhythm.m_size;
            v1615.m_settings.m_arp.m_settings[2].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[2].m_rhythm.m_gate;
            v1615.m_settings.m_arp.m_settings[3].m_offset = input.m_settings.m_arp.m_settings[3].m_offset;
            v1615.m_settings.m_arp.m_settings[3].m_interval = input.m_settings.m_arp.m_settings[3].m_interval;
            v1615.m_settings.m_arp.m_settings[3].m_pageInterval = input.m_settings.m_arp.m_settings[3].m_pageInterval;
            v1615.m_settings.m_arp.m_settings[3].m_min = input.m_settings.m_arp.m_settings[3].m_min;
            v1615.m_settings.m_arp.m_settings[3].m_max = input.m_settings.m_arp.m_settings[3].m_max;
            v1615.m_settings.m_arp.m_settings[3].m_invert = input.m_settings.m_arp.m_settings[3].m_invert;
            v1615.m_settings.m_arp.m_settings[3].m_retro = input.m_settings.m_arp.m_settings[3].m_retro;
            v1615.m_settings.m_arp.m_settings[3].m_cycle = input.m_settings.m_arp.m_settings[3].m_cycle;
            v1615.m_settings.m_arp.m_settings[3].m_rhythm.m_size = input.m_settings.m_arp.m_settings[3].m_rhythm.m_size;
            v1615.m_settings.m_arp.m_settings[3].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[3].m_rhythm.m_gate;
            v1615.m_settings.m_arp.m_settings[4].m_offset = input.m_settings.m_arp.m_settings[4].m_offset;
            v1615.m_settings.m_arp.m_settings[4].m_interval = input.m_settings.m_arp.m_settings[4].m_interval;
            v1615.m_settings.m_arp.m_settings[4].m_pageInterval = input.m_settings.m_arp.m_settings[4].m_pageInterval;
            v1615.m_settings.m_arp.m_settings[4].m_min = input.m_settings.m_arp.m_settings[4].m_min;
            v1615.m_settings.m_arp.m_settings[4].m_max = input.m_settings.m_arp.m_settings[4].m_max;
            v1615.m_settings.m_arp.m_settings[4].m_invert = input.m_settings.m_arp.m_settings[4].m_invert;
            v1615.m_settings.m_arp.m_settings[4].m_retro = input.m_settings.m_arp.m_settings[4].m_retro;
            v1615.m_settings.m_arp.m_settings[4].m_cycle = input.m_settings.m_arp.m_settings[4].m_cycle;
            v1615.m_settings.m_arp.m_settings[4].m_rhythm.m_size = input.m_settings.m_arp.m_settings[4].m_rhythm.m_size;
            v1615.m_settings.m_arp.m_settings[4].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[4].m_rhythm.m_gate;
            v1615.m_settings.m_arp.m_settings[5].m_offset = input.m_settings.m_arp.m_settings[5].m_offset;
            v1615.m_settings.m_arp.m_settings[5].m_interval = input.m_settings.m_arp.m_settings[5].m_interval;
            v1615.m_settings.m_arp.m_settings[5].m_pageInterval = input.m_settings.m_arp.m_settings[5].m_pageInterval;
            v1615.m_settings.m_arp.m_settings[5].m_min = input.m_settings.m_arp.m_settings[5].m_min;
            v1615.m_settings.m_arp.m_settings[5].m_max = input.m_settings.m_arp.m_settings[5].m_max;
            v1615.m_settings.m_arp.m_settings[5].m_invert = input.m_settings.m_arp.m_settings[5].m_invert;
            v1615.m_settings.m_arp.m_settings[5].m_retro = input.m_settings.m_arp.m_settings[5].m_retro;
            v1615.m_settings.m_arp.m_settings[5].m_cycle = input.m_settings.m_arp.m_settings[5].m_cycle;
            v1615.m_settings.m_arp.m_settings[5].m_rhythm.m_size = input.m_settings.m_arp.m_settings[5].m_rhythm.m_size;
            v1615.m_settings.m_arp.m_settings[5].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[5].m_rhythm.m_gate;
            v1615.m_settings.m_arp.m_settings[6].m_offset = input.m_settings.m_arp.m_settings[6].m_offset;
            v1615.m_settings.m_arp.m_settings[6].m_interval = input.m_settings.m_arp.m_settings[6].m_interval;
            v1615.m_settings.m_arp.m_settings[6].m_pageInterval = input.m_settings.m_arp.m_settings[6].m_pageInterval;
            v1615.m_settings.m_arp.m_settings[6].m_min = input.m_settings.m_arp.m_settings[6].m_min;
            v1615.m_settings.m_arp.m_settings[6].m_max = input.m_settings.m_arp.m_settings[6].m_max;
            v1615.m_settings.m_arp.m_settings[6].m_invert = input.m_settings.m_arp.m_settings[6].m_invert;
            v1615.m_settings.m_arp.m_settings[6].m_retro = input.m_settings.m_arp.m_settings[6].m_retro;
            v1615.m_settings.m_arp.m_settings[6].m_cycle = input.m_settings.m_arp.m_settings[6].m_cycle;
            v1615.m_settings.m_arp.m_settings[6].m_rhythm.m_size = input.m_settings.m_arp.m_settings[6].m_rhythm.m_size;
            v1615.m_settings.m_arp.m_settings[6].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[6].m_rhythm.m_gate;
            v1615.m_settings.m_arp.m_settings[7].m_offset = input.m_settings.m_arp.m_settings[7].m_offset;
            v1615.m_settings.m_arp.m_settings[7].m_interval = input.m_settings.m_arp.m_settings[7].m_interval;
            v1615.m_settings.m_arp.m_settings[7].m_pageInterval = input.m_settings.m_arp.m_settings[7].m_pageInterval;
            v1615.m_settings.m_arp.m_settings[7].m_min = input.m_settings.m_arp.m_settings[7].m_min;
            v1615.m_settings.m_arp.m_settings[7].m_max = input.m_settings.m_arp.m_settings[7].m_max;
            v1615.m_settings.m_arp.m_settings[7].m_invert = input.m_settings.m_arp.m_settings[7].m_invert;
            v1615.m_settings.m_arp.m_settings[7].m_retro = input.m_settings.m_arp.m_settings[7].m_retro;
            v1615.m_settings.m_arp.m_settings[7].m_cycle = input.m_settings.m_arp.m_settings[7].m_cycle;
            v1615.m_settings.m_arp.m_settings[7].m_rhythm.m_size = input.m_settings.m_arp.m_settings[7].m_rhythm.m_size;
            v1615.m_settings.m_arp.m_settings[7].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[7].m_rhythm.m_gate;
            v1615.m_settings.m_arp.m_settings[8].m_offset = input.m_settings.m_arp.m_settings[8].m_offset;
            v1615.m_settings.m_arp.m_settings[8].m_interval = input.m_settings.m_arp.m_settings[8].m_interval;
            v1615.m_settings.m_arp.m_settings[8].m_pageInterval = input.m_settings.m_arp.m_settings[8].m_pageInterval;
            v1615.m_settings.m_arp.m_settings[8].m_min = input.m_settings.m_arp.m_settings[8].m_min;
            v1615.m_settings.m_arp.m_settings[8].m_max = input.m_settings.m_arp.m_settings[8].m_max;
            v1615.m_settings.m_arp.m_settings[8].m_invert = input.m_settings.m_arp.m_settings[8].m_invert;
            v1615.m_settings.m_arp.m_settings[8].m_retro = input.m_settings.m_arp.m_settings[8].m_retro;
            v1615.m_settings.m_arp.m_settings[8].m_cycle = input.m_settings.m_arp.m_settings[8].m_cycle;
            v1615.m_settings.m_arp.m_settings[8].m_rhythm.m_size = input.m_settings.m_arp.m_settings[8].m_rhythm.m_size;
            v1615.m_settings.m_arp.m_settings[8].m_rhythm.m_gate = input.m_settings.m_arp.m_settings[8].m_rhythm.m_gate;
            v1615.m_settings.m_arp.m_clock[0].m_present = input.m_settings.m_arp.m_clock[0].m_present;
            v1615.m_settings.m_arp.m_clock[0].m_value = input.m_settings.m_arp.m_clock[0].m_value;
            v1615.m_settings.m_arp.m_clock[1].m_present = input.m_settings.m_arp.m_clock[1].m_present;
            v1615.m_settings.m_arp.m_clock[1].m_value = input.m_settings.m_arp.m_clock[1].m_value;
            v1615.m_settings.m_arp.m_clock[2].m_present = input.m_settings.m_arp.m_clock[2].m_present;
            v1615.m_settings.m_arp.m_clock[2].m_value = input.m_settings.m_arp.m_clock[2].m_value;
            v1615.m_settings.m_arp.m_reset[0].m_present = input.m_settings.m_arp.m_reset[0].m_present;
            v1615.m_settings.m_arp.m_reset[0].m_value = input.m_settings.m_arp.m_reset[0].m_value;
            v1615.m_settings.m_arp.m_reset[1].m_present = input.m_settings.m_arp.m_reset[1].m_present;
            v1615.m_settings.m_arp.m_reset[1].m_value = input.m_settings.m_arp.m_reset[1].m_value;
            v1615.m_settings.m_arp.m_reset[2].m_present = input.m_settings.m_arp.m_reset[2].m_present;
            v1615.m_settings.m_arp.m_reset[2].m_value = input.m_settings.m_arp.m_reset[2].m_value;
            v1615.m_settings.m_routing.m_onPitchChange = input.m_settings.m_routing.m_onPitchChange;
            v1615.m_settings.m_routing.m_onSubTrigger = input.m_settings.m_routing.m_onSubTrigger;
            v1615.m_settings.m_routing.m_muted = input.m_settings.m_routing.m_muted;
            v1615.m_settings.m_routing.m_unisonMaster[0].m_present = input.m_settings.m_routing.m_unisonMaster[0].m_present;
            v1615.m_settings.m_routing.m_unisonMaster[0].m_value = input.m_settings.m_routing.m_unisonMaster[0].m_value;
            v1615.m_settings.m_routing.m_unisonMaster[1].m_present = input.m_settings.m_routing.m_unisonMaster[1].m_present;
            v1615.m_settings.m_routing.m_unisonMaster[1].m_value = input.m_settings.m_routing.m_unisonMaster[1].m_value;
            v1615.m_settings.m_routing.m_unisonMaster[2].m_present = input.m_settings.m_routing.m_unisonMaster[2].m_present;
            v1615.m_settings.m_routing.m_unisonMaster[2].m_value = input.m_settings.m_routing.m_unisonMaster[2].m_value;
            v1615.m_settings.m_routing.m_interrupts[0] = input.m_settings.m_routing.m_interrupts[0];
            v1615.m_settings.m_routing.m_interrupts[1] = input.m_settings.m_routing.m_interrupts[1];
            v1615.m_settings.m_routing.m_interrupts[2] = input.m_settings.m_routing.m_interrupts[2];
            v1615.m_settings.m_octaveOffset[0] = input.m_settings.m_octaveOffset[0];
            v1615.m_settings.m_octaveOffset[1] = input.m_settings.m_octaveOffset[1];
            v1615.m_settings.m_octaveOffset[2] = input.m_settings.m_octaveOffset[2];
            v1615.m_settings.m_octaveOffset[3] = input.m_settings.m_octaveOffset[3];
            v1615.m_settings.m_octaveOffset[4] = input.m_settings.m_octaveOffset[4];
            v1615.m_settings.m_octaveOffset[5] = input.m_settings.m_octaveOffset[5];
            v1615.m_settings.m_octaveOffset[6] = input.m_settings.m_octaveOffset[6];
            v1615.m_settings.m_octaveOffset[7] = input.m_settings.m_octaveOffset[7];
            v1615.m_settings.m_octaveOffset[8] = input.m_settings.m_octaveOffset[8];
            v1615.m_anyChange = true;
            v1615.m_change.m_time.m_period[0] = std::get<3>(input.m_clock.m_sample.m_loops[0]);
            v1615.m_change.m_time.m_period[1] = std::get<3>(input.m_clock.m_sample.m_loops[1]);
            v1615.m_change.m_time.m_period[2] = std::get<3>(input.m_clock.m_sample.m_loops[2]);
            v1615.m_change.m_time.m_period[3] = std::get<3>(input.m_clock.m_sample.m_loops[3]);
            v1615.m_change.m_time.m_period[4] = std::get<3>(input.m_clock.m_sample.m_loops[4]);
            v1615.m_change.m_time.m_period[5] = std::get<3>(input.m_clock.m_sample.m_loops[5]);
            v1615.m_change.m_time.m_rhythm[0].m_gates.m_size = v5;
            v1615.m_change.m_time.m_rhythm[0].m_gates.m_gate = v6;
            v1615.m_change.m_time.m_rhythm[0].m_reset.m_present = v3;
            v1615.m_change.m_time.m_rhythm[0].m_reset.m_value = v4;
            v1615.m_change.m_time.m_rhythm[1].m_gates.m_size = v12;
            v1615.m_change.m_time.m_rhythm[1].m_gates.m_gate = v13;
            v1615.m_change.m_time.m_rhythm[1].m_reset.m_present = v10;
            v1615.m_change.m_time.m_rhythm[1].m_reset.m_value = v11;
            v1615.m_change.m_time.m_rhythm[2].m_gates.m_size = v19;
            v1615.m_change.m_time.m_rhythm[2].m_gates.m_gate = v20;
            v1615.m_change.m_time.m_rhythm[2].m_reset.m_present = v17;
            v1615.m_change.m_time.m_rhythm[2].m_reset.m_value = v18;
            v1615.m_change.m_time.m_rhythm[3].m_gates.m_size = v26;
            v1615.m_change.m_time.m_rhythm[3].m_gates.m_gate = v27;
            v1615.m_change.m_time.m_rhythm[3].m_reset.m_present = v24;
            v1615.m_change.m_time.m_rhythm[3].m_reset.m_value = v25;
            v1615.m_change.m_time.m_rhythm[4].m_gates.m_size = v33;
            v1615.m_change.m_time.m_rhythm[4].m_gates.m_gate = v34;
            v1615.m_change.m_time.m_rhythm[4].m_reset.m_present = v31;
            v1615.m_change.m_time.m_rhythm[4].m_reset.m_value = v32;
            v1615.m_change.m_time.m_rhythm[5].m_gates.m_size = v40;
            v1615.m_change.m_time.m_rhythm[5].m_gates.m_gate = v41;
            v1615.m_change.m_time.m_rhythm[5].m_reset.m_present = v38;
            v1615.m_change.m_time.m_rhythm[5].m_reset.m_value = v39;
            v1615.m_change.m_currentTick = v44;
            v1615.m_change.m_previousTick.m_present = v47;
            v1615.m_change.m_previousTick.m_value = v48;
            v1615.m_sample.m_modulatedPhase = input.m_clock.m_sample.m_modulatedPhase;
            v1615.m_sample.m_deltas.m_deltaPhase = input.m_clock.m_sample.m_modulatedPhaseIncrement;
            v1615.m_sample.m_deltas.m_releaseDelta = input.m_clock.m_nominalIncrement;
            v1615.m_sample.m_transportRunning = input.m_running;
            v1615.m_sample.m_clockRunning = input.m_clock.m_sample.m_running;
            v1615.m_sample.m_started = input.m_clock.m_sample.m_started;
            v1615.m_sample.m_turnaround.m_present = v1612;
            v1615.m_sample.m_turnaround.m_value.m_phase = v1613;
            v1615.m_sample.m_turnaround.m_value.m_previousCrossing = v1614;
            [[maybe_unused]] const auto v1616 = NonagonProcess::Process(state.m_core, v1615);
            const bool v1617 = v1616.m_change.m_present;
            const unsigned short v1618 = v1616.m_change.m_value.m_noteStarted;
            const bool v1619 = v1616.m_change.m_value.m_crossings[0].m_present;
            const double v1620 = v1616.m_change.m_value.m_crossings[0].m_value.m_phase;
            const unsigned v1621 = v1616.m_change.m_value.m_crossings[0].m_value.m_direction;
            const bool v1622 = v1616.m_change.m_value.m_crossings[1].m_present;
            const double v1623 = v1616.m_change.m_value.m_crossings[1].m_value.m_phase;
            const unsigned v1624 = v1616.m_change.m_value.m_crossings[1].m_value.m_direction;
            const bool v1625 = v1616.m_change.m_value.m_crossings[2].m_present;
            const double v1626 = v1616.m_change.m_value.m_crossings[2].m_value.m_phase;
            const unsigned v1627 = v1616.m_change.m_value.m_crossings[2].m_value.m_direction;
            const bool v1628 = v1616.m_change.m_value.m_started;
            const unsigned short v1629 = v1616.m_controls.m_gate;
            const unsigned short v1630 = v1616.m_controls.m_preGate;
            const unsigned char v1631 = v1616.m_controls.m_ahd[0].m_events.m_trigger;
            const unsigned char v1632 = v1616.m_controls.m_ahd[0].m_events.m_release;
            const double v1633 = v1616.m_controls.m_ahd[0].m_events.m_holdFactor;
            const bool v1634 = v1616.m_controls.m_ahd[0].m_events.m_voiceCellCrossed;
            const double v1635 = v1616.m_controls.m_ahd[0].m_events.m_subsampleTrigger;
            const double v1636 = v1616.m_controls.m_ahd[0].m_deltas.m_deltaPhase;
            const double v1637 = v1616.m_controls.m_ahd[0].m_deltas.m_releaseDelta;
            const bool v1638 = v1616.m_controls.m_ahd[0].m_turnaroundPhase.m_present;
            const double v1639 = v1616.m_controls.m_ahd[0].m_turnaroundPhase.m_value;
            const unsigned char v1640 = v1616.m_controls.m_ahd[1].m_events.m_trigger;
            const unsigned char v1641 = v1616.m_controls.m_ahd[1].m_events.m_release;
            const double v1642 = v1616.m_controls.m_ahd[1].m_events.m_holdFactor;
            const bool v1643 = v1616.m_controls.m_ahd[1].m_events.m_voiceCellCrossed;
            const double v1644 = v1616.m_controls.m_ahd[1].m_events.m_subsampleTrigger;
            const double v1645 = v1616.m_controls.m_ahd[1].m_deltas.m_deltaPhase;
            const double v1646 = v1616.m_controls.m_ahd[1].m_deltas.m_releaseDelta;
            const bool v1647 = v1616.m_controls.m_ahd[1].m_turnaroundPhase.m_present;
            const double v1648 = v1616.m_controls.m_ahd[1].m_turnaroundPhase.m_value;
            const unsigned char v1649 = v1616.m_controls.m_ahd[2].m_events.m_trigger;
            const unsigned char v1650 = v1616.m_controls.m_ahd[2].m_events.m_release;
            const double v1651 = v1616.m_controls.m_ahd[2].m_events.m_holdFactor;
            const bool v1652 = v1616.m_controls.m_ahd[2].m_events.m_voiceCellCrossed;
            const double v1653 = v1616.m_controls.m_ahd[2].m_events.m_subsampleTrigger;
            const double v1654 = v1616.m_controls.m_ahd[2].m_deltas.m_deltaPhase;
            const double v1655 = v1616.m_controls.m_ahd[2].m_deltas.m_releaseDelta;
            const bool v1656 = v1616.m_controls.m_ahd[2].m_turnaroundPhase.m_present;
            const double v1657 = v1616.m_controls.m_ahd[2].m_turnaroundPhase.m_value;
            const double v1658 = v1616.m_controls.m_phase;
            const bool v1659 = v1616.m_controls.m_transportRunning;
            const bool v1660 = true;
            const bool v1661 = input.m_running;
            const bool v1662 = true;
            state.m_packet.m_change.m_present = v1617;
            state.m_packet.m_change.m_value.m_noteStarted = v1618;
            state.m_packet.m_change.m_value.m_crossings[0].m_present = v1619;
            state.m_packet.m_change.m_value.m_crossings[0].m_value.m_phase = v1620;
            state.m_packet.m_change.m_value.m_crossings[0].m_value.m_direction = v1621;
            state.m_packet.m_change.m_value.m_crossings[1].m_present = v1622;
            state.m_packet.m_change.m_value.m_crossings[1].m_value.m_phase = v1623;
            state.m_packet.m_change.m_value.m_crossings[1].m_value.m_direction = v1624;
            state.m_packet.m_change.m_value.m_crossings[2].m_present = v1625;
            state.m_packet.m_change.m_value.m_crossings[2].m_value.m_phase = v1626;
            state.m_packet.m_change.m_value.m_crossings[2].m_value.m_direction = v1627;
            state.m_packet.m_change.m_value.m_started = v1628;
            state.m_packet.m_controls.m_gate = v1629;
            state.m_packet.m_controls.m_preGate = v1630;
            state.m_packet.m_controls.m_ahd[0].m_events.m_trigger = v1631;
            state.m_packet.m_controls.m_ahd[0].m_events.m_release = v1632;
            state.m_packet.m_controls.m_ahd[0].m_events.m_holdFactor = v1633;
            state.m_packet.m_controls.m_ahd[0].m_events.m_voiceCellCrossed = v1634;
            state.m_packet.m_controls.m_ahd[0].m_events.m_subsampleTrigger = v1635;
            state.m_packet.m_controls.m_ahd[0].m_deltas.m_deltaPhase = v1636;
            state.m_packet.m_controls.m_ahd[0].m_deltas.m_releaseDelta = v1637;
            state.m_packet.m_controls.m_ahd[0].m_turnaroundPhase.m_present = v1638;
            state.m_packet.m_controls.m_ahd[0].m_turnaroundPhase.m_value = v1639;
            state.m_packet.m_controls.m_ahd[1].m_events.m_trigger = v1640;
            state.m_packet.m_controls.m_ahd[1].m_events.m_release = v1641;
            state.m_packet.m_controls.m_ahd[1].m_events.m_holdFactor = v1642;
            state.m_packet.m_controls.m_ahd[1].m_events.m_voiceCellCrossed = v1643;
            state.m_packet.m_controls.m_ahd[1].m_events.m_subsampleTrigger = v1644;
            state.m_packet.m_controls.m_ahd[1].m_deltas.m_deltaPhase = v1645;
            state.m_packet.m_controls.m_ahd[1].m_deltas.m_releaseDelta = v1646;
            state.m_packet.m_controls.m_ahd[1].m_turnaroundPhase.m_present = v1647;
            state.m_packet.m_controls.m_ahd[1].m_turnaroundPhase.m_value = v1648;
            state.m_packet.m_controls.m_ahd[2].m_events.m_trigger = v1649;
            state.m_packet.m_controls.m_ahd[2].m_events.m_release = v1650;
            state.m_packet.m_controls.m_ahd[2].m_events.m_holdFactor = v1651;
            state.m_packet.m_controls.m_ahd[2].m_events.m_voiceCellCrossed = v1652;
            state.m_packet.m_controls.m_ahd[2].m_events.m_subsampleTrigger = v1653;
            state.m_packet.m_controls.m_ahd[2].m_deltas.m_deltaPhase = v1654;
            state.m_packet.m_controls.m_ahd[2].m_deltas.m_releaseDelta = v1655;
            state.m_packet.m_controls.m_ahd[2].m_turnaroundPhase.m_present = v1656;
            state.m_packet.m_controls.m_ahd[2].m_turnaroundPhase.m_value = v1657;
            state.m_packet.m_controls.m_phase = v1658;
            state.m_packet.m_controls.m_transportRunning = v1659;
            state.m_initialized = v1660;
            state.m_running = v1661;
            state.m_changed = v1662;
            if (v1616.m_change.m_present)
            {
                struct loop_v1663_Type
                {
                };

                [[maybe_unused]] loop_v1663_Type loop_v1663;
                for (std::size_t v1664 = 0; v1664 < 9; ++v1664)
                {
                    const bool v1665 = (((((v1616.m_change.m_value.m_noteStarted) >> v1664) & 1u) != 0) == true);
                    if (v1665)
                    {
                        const double v1666 = static_cast<double>(state.m_core.m_heldNote[v1664].m_pitch.m_value.m_octave);
                        const double v1667 = (v1666 + state.m_core.m_heldNote[v1664].m_pitch.m_value.m_fractionOctaves);
                        const double v1668 = static_cast<double>(state.m_core.m_heldNote[v1664].m_octave);
                        const double v1669 = (v1667 + v1668);
                        const std::uint8_t v1670 = static_cast<std::uint8_t>(0);
                        const bool v1671 = (state.m_core.m_heldNote[v1664].m_pitch.m_selectedSection.m_total[0] == v1670);
                        bool v1672;
                        if (v1671)
                        {
                            v1672 = true;
                        }
                        else
                        {
                            v1672 = false;
                        }

                        const bool v1673 = (v1672 == true);
                        double v1679;
                        if (v1673)
                        {
                            v1679 = 0.0;
                        }
                        else
                        {
                            const size_t v1674 = static_cast<size_t>(state.m_core.m_heldNote[v1664].m_pitch.m_selectedSection.m_high[0]);
                            const double v1675 = static_cast<double>(v1674);
                            const size_t v1676 = static_cast<size_t>(state.m_core.m_heldNote[v1664].m_pitch.m_selectedSection.m_total[0]);
                            const double v1677 = static_cast<double>(v1676);
                            const double v1678 = (v1675 / v1677);
                            v1679 = v1678;
                        }

                        const std::uint8_t v1680 = static_cast<std::uint8_t>(0);
                        const bool v1681 = (state.m_core.m_heldNote[v1664].m_pitch.m_selectedSection.m_total[1] == v1680);
                        bool v1682;
                        if (v1681)
                        {
                            v1682 = true;
                        }
                        else
                        {
                            v1682 = false;
                        }

                        const bool v1683 = (v1682 == true);
                        double v1689;
                        if (v1683)
                        {
                            v1689 = 0.0;
                        }
                        else
                        {
                            const size_t v1684 = static_cast<size_t>(state.m_core.m_heldNote[v1664].m_pitch.m_selectedSection.m_high[1]);
                            const double v1685 = static_cast<double>(v1684);
                            const size_t v1686 = static_cast<size_t>(state.m_core.m_heldNote[v1664].m_pitch.m_selectedSection.m_total[1]);
                            const double v1687 = static_cast<double>(v1686);
                            const double v1688 = (v1685 / v1687);
                            v1689 = v1688;
                        }

                        const std::uint8_t v1690 = static_cast<std::uint8_t>(0);
                        const bool v1691 = (state.m_core.m_heldNote[v1664].m_pitch.m_selectedSection.m_total[2] == v1690);
                        bool v1692;
                        if (v1691)
                        {
                            v1692 = true;
                        }
                        else
                        {
                            v1692 = false;
                        }

                        const bool v1693 = (v1692 == true);
                        double v1699;
                        if (v1693)
                        {
                            v1699 = 0.0;
                        }
                        else
                        {
                            const size_t v1694 = static_cast<size_t>(state.m_core.m_heldNote[v1664].m_pitch.m_selectedSection.m_high[2]);
                            const double v1695 = static_cast<double>(v1694);
                            const size_t v1696 = static_cast<size_t>(state.m_core.m_heldNote[v1664].m_pitch.m_selectedSection.m_total[2]);
                            const double v1697 = static_cast<double>(v1696);
                            const double v1698 = (v1695 / v1697);
                            v1699 = v1698;
                        }

                        const float v1700 = static_cast<float>(v1669);
                        state.m_notes.m_voltPerOct[v1664] = v1700;
                        const float v1701 = static_cast<float>(v1679);
                        const float v1702 = static_cast<float>(v1689);
                        const float v1703 = static_cast<float>(v1699);
                        state.m_notes.m_extraTimbre[v1664][0] = v1701;
                        state.m_notes.m_extraTimbre[v1664][1] = v1702;
                        state.m_notes.m_extraTimbre[v1664][2] = v1703;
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

    }

};
