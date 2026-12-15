#pragma once

// Generated from SmartGridOne.Nonagon.process. Do not edit.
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

#include "TimeWarpInverter.hpp"
#include "TheoryOfTimeStep.hpp"
#include "NonagonInit.hpp"
#include "NonagonProcess.hpp"
#include "TheoryOfTimeSetSettings.hpp"
#include "NonagonClockStep.hpp"
#include "NonagonSequencerStep.hpp"
#include "NonagonSequencerSteady.hpp"
struct NonagonModule
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        struct
        {
            struct
            {
                TheoryOfTimeStep::State m_clock;
                struct
                {
                    NonagonInit::Output m_core;
                    NonagonProcess::Output m_packet;
                    decltype(NonagonProcess::Input::m_settings) m_settings;
                    decltype(NonagonProcess::Input::m_change) m_change;
                    bool m_initialized;
                    bool m_running;
                    bool m_changed;
                    struct
                    {
                        std::array<float, 9> m_voltPerOct;
                        std::array<std::array<float, 3>, 9> m_extraTimbre;
                    } m_notes;

                } m_sequencer;

                struct
                {
                    struct
                    {
                        std::int64_t m_samplesSinceLastClock;
                        size_t m_ticksOffset;
                        double m_freqOut;
                        unsigned m_mode;
                    } m_processor;

                } m_externalClock;

            } m_core;

            struct
            {
                float m_frequency;
                struct
                {
                    float m_skew;
                    float m_mult;
                    float m_shape;
                    float m_center;
                    float m_slope;
                    float m_depth;
                } m_clock;

                struct m_arps_Element
                {
                    float m_height;
                    float m_overlap;
                    float m_offset;
                    float m_interval;
                    float m_pageInterval;
                };

                std::array<m_arps_Element, 9> m_arps;
            } m_spec;

        } m_processor;

        struct
        {
            float m_previous;
            float m_mapped;
        } m_tempo;

    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2, typename Borrowed3, typename Borrowed4, typename Borrowed5>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            struct
            {
                bool m_running;
                bool m_restart;
                struct
                {
                    bool m_present;
                    double m_value;
                } m_externalFrequency{};

                struct
                {
                    bool m_present;
                    double m_value;
                } m_seedPhase{};

                double m_engineSample;
            } m_transport;

            struct
            {
                bool m_present;
                struct
                {
                    bool m_clockTick;
                    size_t m_switchPosition;
                } m_value;

            } m_externalClock{};

            struct
            {
                const Borrowed1& m_value;
            } m_requested;

            struct
            {
                struct
                {
                    const Borrowed2& m_value;
                } m_matrix;

                struct
                {
                    const Borrowed3& m_value;
                } m_arps;

                struct
                {
                    const Borrowed4& m_value;
                } m_routing;

                struct
                {
                    const Borrowed5& m_value;
                } m_octaves;

            } m_settings;

            bool m_hostFrame;
            float m_minFrequency;
        } m_live;

    };

    struct Output
    {
        struct
        {
            bool m_start;
            bool m_stop;
            bool m_clock;
        } m_midi;

        bool m_running;
        bool m_restart;
        double m_previousPhase;
        double m_frequency;
        struct
        {
            double m_masterPhase;
            std::array<double, 6> m_cycleRatios;
            float m_minWaveMultLimit;
            std::array<float, 6> m_waveMultLimits;
        } m_polyXFader;

    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2, typename Borrowed3, typename Borrowed4, typename Borrowed5>
    static Output Process(State& state, [[maybe_unused]] const Input<EncoderReader, Borrowed1, Borrowed2, Borrowed3, Borrowed4, Borrowed5>& input)
    {
        const bool v0 = (state.m_tempo.m_previous == input.m_encoders.m_getValue[372][0]);
        const bool v1 = !v0;
        const bool v2 = (v1 == true);
        float v8;
        if (v2)
        {
            const float v3 = (input.m_encoders.m_getValue[372][0] * 0x800000p-20f);
            const float v4 = MultiChannelNumber<float, 1>::Splat(v3).Exp2()[0];
            const float v5 = (v4 * input.m_live.m_minFrequency);
            const float v6 = input.m_encoders.m_getValue[372][0];
            state.m_tempo.m_previous = v6;
            state.m_tempo.m_mapped = v5;
            v8 = v5;
        }
        else
        {
            const float v7 = state.m_tempo.m_mapped;
            v8 = v7;
        }

        const size_t v9 = (static_cast<size_t>(0) / static_cast<size_t>(3));
        const size_t v10 = (static_cast<size_t>(0) % static_cast<size_t>(3));
        const size_t v11 = (static_cast<size_t>(144) + static_cast<size_t>(v9));
        const size_t v12 = (static_cast<size_t>(147) + static_cast<size_t>(v9));
        const size_t v13 = (static_cast<size_t>(150) + static_cast<size_t>(v9));
        const size_t v14 = (static_cast<size_t>(153) + static_cast<size_t>(v9));
        const size_t v15 = (static_cast<size_t>(156) + static_cast<size_t>(v9));
        const size_t v16 = (static_cast<size_t>(1) / static_cast<size_t>(3));
        const size_t v17 = (static_cast<size_t>(1) % static_cast<size_t>(3));
        const size_t v18 = (static_cast<size_t>(144) + static_cast<size_t>(v16));
        const size_t v19 = (static_cast<size_t>(147) + static_cast<size_t>(v16));
        const size_t v20 = (static_cast<size_t>(150) + static_cast<size_t>(v16));
        const size_t v21 = (static_cast<size_t>(153) + static_cast<size_t>(v16));
        const size_t v22 = (static_cast<size_t>(156) + static_cast<size_t>(v16));
        const size_t v23 = (static_cast<size_t>(2) / static_cast<size_t>(3));
        const size_t v24 = (static_cast<size_t>(2) % static_cast<size_t>(3));
        const size_t v25 = (static_cast<size_t>(144) + static_cast<size_t>(v23));
        const size_t v26 = (static_cast<size_t>(147) + static_cast<size_t>(v23));
        const size_t v27 = (static_cast<size_t>(150) + static_cast<size_t>(v23));
        const size_t v28 = (static_cast<size_t>(153) + static_cast<size_t>(v23));
        const size_t v29 = (static_cast<size_t>(156) + static_cast<size_t>(v23));
        const size_t v30 = (static_cast<size_t>(3) / static_cast<size_t>(3));
        const size_t v31 = (static_cast<size_t>(3) % static_cast<size_t>(3));
        const size_t v32 = (static_cast<size_t>(144) + static_cast<size_t>(v30));
        const size_t v33 = (static_cast<size_t>(147) + static_cast<size_t>(v30));
        const size_t v34 = (static_cast<size_t>(150) + static_cast<size_t>(v30));
        const size_t v35 = (static_cast<size_t>(153) + static_cast<size_t>(v30));
        const size_t v36 = (static_cast<size_t>(156) + static_cast<size_t>(v30));
        const size_t v37 = (static_cast<size_t>(4) / static_cast<size_t>(3));
        const size_t v38 = (static_cast<size_t>(4) % static_cast<size_t>(3));
        const size_t v39 = (static_cast<size_t>(144) + static_cast<size_t>(v37));
        const size_t v40 = (static_cast<size_t>(147) + static_cast<size_t>(v37));
        const size_t v41 = (static_cast<size_t>(150) + static_cast<size_t>(v37));
        const size_t v42 = (static_cast<size_t>(153) + static_cast<size_t>(v37));
        const size_t v43 = (static_cast<size_t>(156) + static_cast<size_t>(v37));
        const size_t v44 = (static_cast<size_t>(5) / static_cast<size_t>(3));
        const size_t v45 = (static_cast<size_t>(5) % static_cast<size_t>(3));
        const size_t v46 = (static_cast<size_t>(144) + static_cast<size_t>(v44));
        const size_t v47 = (static_cast<size_t>(147) + static_cast<size_t>(v44));
        const size_t v48 = (static_cast<size_t>(150) + static_cast<size_t>(v44));
        const size_t v49 = (static_cast<size_t>(153) + static_cast<size_t>(v44));
        const size_t v50 = (static_cast<size_t>(156) + static_cast<size_t>(v44));
        const size_t v51 = (static_cast<size_t>(6) / static_cast<size_t>(3));
        const size_t v52 = (static_cast<size_t>(6) % static_cast<size_t>(3));
        const size_t v53 = (static_cast<size_t>(144) + static_cast<size_t>(v51));
        const size_t v54 = (static_cast<size_t>(147) + static_cast<size_t>(v51));
        const size_t v55 = (static_cast<size_t>(150) + static_cast<size_t>(v51));
        const size_t v56 = (static_cast<size_t>(153) + static_cast<size_t>(v51));
        const size_t v57 = (static_cast<size_t>(156) + static_cast<size_t>(v51));
        const size_t v58 = (static_cast<size_t>(7) / static_cast<size_t>(3));
        const size_t v59 = (static_cast<size_t>(7) % static_cast<size_t>(3));
        const size_t v60 = (static_cast<size_t>(144) + static_cast<size_t>(v58));
        const size_t v61 = (static_cast<size_t>(147) + static_cast<size_t>(v58));
        const size_t v62 = (static_cast<size_t>(150) + static_cast<size_t>(v58));
        const size_t v63 = (static_cast<size_t>(153) + static_cast<size_t>(v58));
        const size_t v64 = (static_cast<size_t>(156) + static_cast<size_t>(v58));
        const size_t v65 = (static_cast<size_t>(8) / static_cast<size_t>(3));
        const size_t v66 = (static_cast<size_t>(8) % static_cast<size_t>(3));
        const size_t v67 = (static_cast<size_t>(144) + static_cast<size_t>(v65));
        const size_t v68 = (static_cast<size_t>(147) + static_cast<size_t>(v65));
        const size_t v69 = (static_cast<size_t>(150) + static_cast<size_t>(v65));
        const size_t v70 = (static_cast<size_t>(153) + static_cast<size_t>(v65));
        const size_t v71 = (static_cast<size_t>(156) + static_cast<size_t>(v65));
        const float v72 = input.m_encoders.m_getValue[378][0];
        const float v73 = input.m_encoders.m_getValue[381][0];
        const float v74 = input.m_encoders.m_getValue[384][0];
        const float v75 = input.m_encoders.m_getValue[387][0];
        const float v76 = input.m_encoders.m_getValue[390][0];
        const float v77 = input.m_encoders.m_getValue[393][0];
        const float v78 = input.m_encoders.m_getValue[v11][v10];
        const float v79 = input.m_encoders.m_getValue[v12][v10];
        const float v80 = input.m_encoders.m_getValue[v13][v10];
        const float v81 = input.m_encoders.m_getValue[v14][v10];
        const float v82 = input.m_encoders.m_getValue[v15][v10];
        const float v83 = input.m_encoders.m_getValue[v18][v17];
        const float v84 = input.m_encoders.m_getValue[v19][v17];
        const float v85 = input.m_encoders.m_getValue[v20][v17];
        const float v86 = input.m_encoders.m_getValue[v21][v17];
        const float v87 = input.m_encoders.m_getValue[v22][v17];
        const float v88 = input.m_encoders.m_getValue[v25][v24];
        const float v89 = input.m_encoders.m_getValue[v26][v24];
        const float v90 = input.m_encoders.m_getValue[v27][v24];
        const float v91 = input.m_encoders.m_getValue[v28][v24];
        const float v92 = input.m_encoders.m_getValue[v29][v24];
        const float v93 = input.m_encoders.m_getValue[v32][v31];
        const float v94 = input.m_encoders.m_getValue[v33][v31];
        const float v95 = input.m_encoders.m_getValue[v34][v31];
        const float v96 = input.m_encoders.m_getValue[v35][v31];
        const float v97 = input.m_encoders.m_getValue[v36][v31];
        const float v98 = input.m_encoders.m_getValue[v39][v38];
        const float v99 = input.m_encoders.m_getValue[v40][v38];
        const float v100 = input.m_encoders.m_getValue[v41][v38];
        const float v101 = input.m_encoders.m_getValue[v42][v38];
        const float v102 = input.m_encoders.m_getValue[v43][v38];
        const float v103 = input.m_encoders.m_getValue[v46][v45];
        const float v104 = input.m_encoders.m_getValue[v47][v45];
        const float v105 = input.m_encoders.m_getValue[v48][v45];
        const float v106 = input.m_encoders.m_getValue[v49][v45];
        const float v107 = input.m_encoders.m_getValue[v50][v45];
        const float v108 = input.m_encoders.m_getValue[v53][v52];
        const float v109 = input.m_encoders.m_getValue[v54][v52];
        const float v110 = input.m_encoders.m_getValue[v55][v52];
        const float v111 = input.m_encoders.m_getValue[v56][v52];
        const float v112 = input.m_encoders.m_getValue[v57][v52];
        const float v113 = input.m_encoders.m_getValue[v60][v59];
        const float v114 = input.m_encoders.m_getValue[v61][v59];
        const float v115 = input.m_encoders.m_getValue[v62][v59];
        const float v116 = input.m_encoders.m_getValue[v63][v59];
        const float v117 = input.m_encoders.m_getValue[v64][v59];
        const float v118 = input.m_encoders.m_getValue[v67][v66];
        const float v119 = input.m_encoders.m_getValue[v68][v66];
        const float v120 = input.m_encoders.m_getValue[v69][v66];
        const float v121 = input.m_encoders.m_getValue[v70][v66];
        const float v122 = input.m_encoders.m_getValue[v71][v66];
        state.m_processor.m_spec.m_frequency = v8;
        state.m_processor.m_spec.m_clock.m_skew = v72;
        state.m_processor.m_spec.m_clock.m_mult = v73;
        state.m_processor.m_spec.m_clock.m_shape = v74;
        state.m_processor.m_spec.m_clock.m_center = v75;
        state.m_processor.m_spec.m_clock.m_slope = v76;
        state.m_processor.m_spec.m_clock.m_depth = v77;
        state.m_processor.m_spec.m_arps[0].m_height = v78;
        state.m_processor.m_spec.m_arps[0].m_overlap = v79;
        state.m_processor.m_spec.m_arps[0].m_offset = v80;
        state.m_processor.m_spec.m_arps[0].m_interval = v81;
        state.m_processor.m_spec.m_arps[0].m_pageInterval = v82;
        state.m_processor.m_spec.m_arps[1].m_height = v83;
        state.m_processor.m_spec.m_arps[1].m_overlap = v84;
        state.m_processor.m_spec.m_arps[1].m_offset = v85;
        state.m_processor.m_spec.m_arps[1].m_interval = v86;
        state.m_processor.m_spec.m_arps[1].m_pageInterval = v87;
        state.m_processor.m_spec.m_arps[2].m_height = v88;
        state.m_processor.m_spec.m_arps[2].m_overlap = v89;
        state.m_processor.m_spec.m_arps[2].m_offset = v90;
        state.m_processor.m_spec.m_arps[2].m_interval = v91;
        state.m_processor.m_spec.m_arps[2].m_pageInterval = v92;
        state.m_processor.m_spec.m_arps[3].m_height = v93;
        state.m_processor.m_spec.m_arps[3].m_overlap = v94;
        state.m_processor.m_spec.m_arps[3].m_offset = v95;
        state.m_processor.m_spec.m_arps[3].m_interval = v96;
        state.m_processor.m_spec.m_arps[3].m_pageInterval = v97;
        state.m_processor.m_spec.m_arps[4].m_height = v98;
        state.m_processor.m_spec.m_arps[4].m_overlap = v99;
        state.m_processor.m_spec.m_arps[4].m_offset = v100;
        state.m_processor.m_spec.m_arps[4].m_interval = v101;
        state.m_processor.m_spec.m_arps[4].m_pageInterval = v102;
        state.m_processor.m_spec.m_arps[5].m_height = v103;
        state.m_processor.m_spec.m_arps[5].m_overlap = v104;
        state.m_processor.m_spec.m_arps[5].m_offset = v105;
        state.m_processor.m_spec.m_arps[5].m_interval = v106;
        state.m_processor.m_spec.m_arps[5].m_pageInterval = v107;
        state.m_processor.m_spec.m_arps[6].m_height = v108;
        state.m_processor.m_spec.m_arps[6].m_overlap = v109;
        state.m_processor.m_spec.m_arps[6].m_offset = v110;
        state.m_processor.m_spec.m_arps[6].m_interval = v111;
        state.m_processor.m_spec.m_arps[6].m_pageInterval = v112;
        state.m_processor.m_spec.m_arps[7].m_height = v113;
        state.m_processor.m_spec.m_arps[7].m_overlap = v114;
        state.m_processor.m_spec.m_arps[7].m_offset = v115;
        state.m_processor.m_spec.m_arps[7].m_interval = v116;
        state.m_processor.m_spec.m_arps[7].m_pageInterval = v117;
        state.m_processor.m_spec.m_arps[8].m_height = v118;
        state.m_processor.m_spec.m_arps[8].m_overlap = v119;
        state.m_processor.m_spec.m_arps[8].m_offset = v120;
        state.m_processor.m_spec.m_arps[8].m_interval = v121;
        state.m_processor.m_spec.m_arps[8].m_pageInterval = v122;
        const float v123 = state.m_processor.m_spec.m_frequency;
        const float v124 = state.m_processor.m_spec.m_clock.m_skew;
        const float v125 = state.m_processor.m_spec.m_clock.m_mult;
        const float v126 = state.m_processor.m_spec.m_clock.m_shape;
        const float v127 = state.m_processor.m_spec.m_clock.m_center;
        const float v128 = state.m_processor.m_spec.m_clock.m_slope;
        const float v129 = state.m_processor.m_spec.m_clock.m_depth;
        const float v130 = state.m_processor.m_spec.m_arps[0].m_height;
        const float v131 = state.m_processor.m_spec.m_arps[0].m_overlap;
        const float v132 = state.m_processor.m_spec.m_arps[0].m_offset;
        const float v133 = state.m_processor.m_spec.m_arps[0].m_interval;
        const float v134 = state.m_processor.m_spec.m_arps[0].m_pageInterval;
        const float v135 = state.m_processor.m_spec.m_arps[1].m_height;
        const float v136 = state.m_processor.m_spec.m_arps[1].m_overlap;
        const float v137 = state.m_processor.m_spec.m_arps[1].m_offset;
        const float v138 = state.m_processor.m_spec.m_arps[1].m_interval;
        const float v139 = state.m_processor.m_spec.m_arps[1].m_pageInterval;
        const float v140 = state.m_processor.m_spec.m_arps[2].m_height;
        const float v141 = state.m_processor.m_spec.m_arps[2].m_overlap;
        const float v142 = state.m_processor.m_spec.m_arps[2].m_offset;
        const float v143 = state.m_processor.m_spec.m_arps[2].m_interval;
        const float v144 = state.m_processor.m_spec.m_arps[2].m_pageInterval;
        const float v145 = state.m_processor.m_spec.m_arps[3].m_height;
        const float v146 = state.m_processor.m_spec.m_arps[3].m_overlap;
        const float v147 = state.m_processor.m_spec.m_arps[3].m_offset;
        const float v148 = state.m_processor.m_spec.m_arps[3].m_interval;
        const float v149 = state.m_processor.m_spec.m_arps[3].m_pageInterval;
        const float v150 = state.m_processor.m_spec.m_arps[4].m_height;
        const float v151 = state.m_processor.m_spec.m_arps[4].m_overlap;
        const float v152 = state.m_processor.m_spec.m_arps[4].m_offset;
        const float v153 = state.m_processor.m_spec.m_arps[4].m_interval;
        const float v154 = state.m_processor.m_spec.m_arps[4].m_pageInterval;
        const float v155 = state.m_processor.m_spec.m_arps[5].m_height;
        const float v156 = state.m_processor.m_spec.m_arps[5].m_overlap;
        const float v157 = state.m_processor.m_spec.m_arps[5].m_offset;
        const float v158 = state.m_processor.m_spec.m_arps[5].m_interval;
        const float v159 = state.m_processor.m_spec.m_arps[5].m_pageInterval;
        const float v160 = state.m_processor.m_spec.m_arps[6].m_height;
        const float v161 = state.m_processor.m_spec.m_arps[6].m_overlap;
        const float v162 = state.m_processor.m_spec.m_arps[6].m_offset;
        const float v163 = state.m_processor.m_spec.m_arps[6].m_interval;
        const float v164 = state.m_processor.m_spec.m_arps[6].m_pageInterval;
        const float v165 = state.m_processor.m_spec.m_arps[7].m_height;
        const float v166 = state.m_processor.m_spec.m_arps[7].m_overlap;
        const float v167 = state.m_processor.m_spec.m_arps[7].m_offset;
        const float v168 = state.m_processor.m_spec.m_arps[7].m_interval;
        const float v169 = state.m_processor.m_spec.m_arps[7].m_pageInterval;
        const float v170 = state.m_processor.m_spec.m_arps[8].m_height;
        const float v171 = state.m_processor.m_spec.m_arps[8].m_overlap;
        const float v172 = state.m_processor.m_spec.m_arps[8].m_offset;
        const float v173 = state.m_processor.m_spec.m_arps[8].m_interval;
        const float v174 = state.m_processor.m_spec.m_arps[8].m_pageInterval;
        bool v257;
        bool v258;
        bool v259;
        double v260;
        if (input.m_live.m_externalClock.m_present)
        {
            const unsigned v175 = state.m_processor.m_core.m_externalClock.m_processor.m_mode;
            const bool v176 = (input.m_live.m_externalClock.m_value.m_clockTick == true);
            bool v253;
            bool v254;
            double v255;
            if (v176)
            {
                const bool v177 = (v175 == 1u);
                bool v237;
                bool v238;
                double v239;
                if (v177)
                {
                    const double v178 = state.m_processor.m_core.m_externalClock.m_processor.m_freqOut;
                    const bool v179 = (v178 <= 0.0);
                    double v181;
                    if (v179)
                    {
                        v181 = 0x1p-1074;
                    }
                    else
                    {
                        const double v180 = state.m_processor.m_core.m_externalClock.m_processor.m_freqOut;
                        v181 = v180;
                    }

                    const bool v183 = true;
                    const bool v184 = true;
                    const std::int64_t v185 = static_cast<std::int64_t>(0LL);
                    const size_t v186 = 1;
                    const unsigned v187 = 2u;
                    state.m_processor.m_core.m_externalClock.m_processor.m_samplesSinceLastClock = v185;
                    state.m_processor.m_core.m_externalClock.m_processor.m_ticksOffset = v186;
                    state.m_processor.m_core.m_externalClock.m_processor.m_mode = v187;
                    v237 = v183;
                    v238 = v184;
                    v239 = v181;
                }
                else
                {
                    const size_t v188 = (static_cast<size_t>(5) - static_cast<size_t>(input.m_live.m_externalClock.m_value.m_switchPosition));
                    const bool v189 = (v175 == 2u);
                    bool v234;
                    bool v235;
                    double v236;
                    if (v189)
                    {
                        const std::int64_t v190 = static_cast<std::int64_t>(std::get<2>(state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_loops[5]));
                        const double v191 = static_cast<double>(v190);
                        const double v192 = (state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_unmodulatedPhase * v191);
                        const std::int64_t v193 = static_cast<std::int64_t>(std::get<2>(state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_loops[v188]));
                        const double v194 = static_cast<double>(v193);
                        const size_t v195 = state.m_processor.m_core.m_externalClock.m_processor.m_ticksOffset;
                        const size_t v196 = (static_cast<size_t>(v195) + static_cast<size_t>(1));
                        const double v197 = static_cast<double>(v195);
                        const double v198 = (v197 / 0x18000000000000p-48);
                        const double v199 = static_cast<double>(v196);
                        const double v200 = (v199 / 0x18000000000000p-48);
                        const double v201 = (v192 * v194);
                        const double v202 = (v201 - v198);
                        const double v203 = std::round(v202);
                        const double v204 = (v203 + v200);
                        const double v205 = (v204 / v194);
                        const std::int64_t v206 = state.m_processor.m_core.m_externalClock.m_processor.m_samplesSinceLastClock;
                        const std::int64_t v207 = (static_cast<std::int64_t>(v206) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const double v208 = (v205 - v192);
                        const double v209 = static_cast<double>(v207);
                        const double v210 = (v208 / v209);
                        const size_t v211 = state.m_processor.m_core.m_externalClock.m_processor.m_ticksOffset;
                        const size_t v212 = (static_cast<size_t>(v211) + static_cast<size_t>(1));
                        const size_t v213 = (static_cast<size_t>(v212) % static_cast<size_t>(24));
                        const bool v215 = (v210 <= 0.0);
                        double v216;
                        if (v215)
                        {
                            v216 = 0x1p-1074;
                        }
                        else
                        {
                            v216 = v210;
                        }

                        const bool v217 = true;
                        const bool v218 = false;
                        const std::int64_t v219 = static_cast<std::int64_t>(0LL);
                        state.m_processor.m_core.m_externalClock.m_processor.m_samplesSinceLastClock = v219;
                        state.m_processor.m_core.m_externalClock.m_processor.m_ticksOffset = v213;
                        state.m_processor.m_core.m_externalClock.m_processor.m_freqOut = v210;
                        v234 = v217;
                        v235 = v218;
                        v236 = v216;
                    }
                    else
                    {
                        const std::int64_t v220 = static_cast<std::int64_t>(std::get<2>(state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_loops[v188]));
                        const double v221 = static_cast<double>(v220);
                        const double v222 = (0x18000000000000p-48 * v221);
                        const double v223 = (1.0 / v222);
                        const std::int64_t v224 = state.m_processor.m_core.m_externalClock.m_processor.m_samplesSinceLastClock;
                        const double v225 = static_cast<double>(v224);
                        const double v226 = (v223 / v225);
                        const bool v227 = (v226 <= 0.0);
                        double v228;
                        if (v227)
                        {
                            v228 = 0x1p-1074;
                        }
                        else
                        {
                            v228 = v226;
                        }

                        const bool v231 = false;
                        const bool v232 = false;
                        const std::int64_t v233 = static_cast<std::int64_t>(0LL);
                        state.m_processor.m_core.m_externalClock.m_processor.m_samplesSinceLastClock = v233;
                        state.m_processor.m_core.m_externalClock.m_processor.m_freqOut = v226;
                        v234 = v231;
                        v235 = v232;
                        v236 = v228;
                    }

                    v237 = v234;
                    v238 = v235;
                    v239 = v236;
                }

                v253 = v237;
                v254 = v238;
                v255 = v239;
            }
            else
            {
                const std::int64_t v240 = state.m_processor.m_core.m_externalClock.m_processor.m_samplesSinceLastClock;
                const std::int64_t v241 = (static_cast<std::int64_t>(v240) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                const unsigned v242 = state.m_processor.m_core.m_externalClock.m_processor.m_mode;
                const bool v243 = (v242 == 2u);
                bool v244;
                if (v243)
                {
                    v244 = true;
                }
                else
                {
                    v244 = false;
                }

                const double v245 = state.m_processor.m_core.m_externalClock.m_processor.m_freqOut;
                const bool v246 = (v245 <= 0.0);
                double v248;
                if (v246)
                {
                    v248 = 0x1p-1074;
                }
                else
                {
                    const double v247 = state.m_processor.m_core.m_externalClock.m_processor.m_freqOut;
                    v248 = v247;
                }

                const bool v252 = false;
                state.m_processor.m_core.m_externalClock.m_processor.m_samplesSinceLastClock = v241;
                v253 = v244;
                v254 = v252;
                v255 = v248;
            }

            bool v256;
            if (input.m_live.m_transport.m_restart)
            {
                v256 = true;
            }
            else
            {
                v256 = v254;
            }

            v257 = v253;
            v258 = v256;
            v259 = true;
            v260 = v255;
        }
        else
        {
            v257 = input.m_live.m_transport.m_running;
            v258 = input.m_live.m_transport.m_restart;
            v259 = input.m_live.m_transport.m_externalFrequency.m_present;
            v260 = input.m_live.m_transport.m_externalFrequency.m_value;
        }

        const bool v261 = state.m_processor.m_core.m_sequencer.m_running;
        const unsigned short v274 = state.m_processor.m_core.m_sequencer.m_packet.m_controls.m_gate;
        bool v307;
        if (v257)
        {
            bool v306;
            if (v258)
            {
                v306 = true;
            }
            else
            {
                const bool v305 = !v261;
                v306 = v305;
            }

            v307 = v306;
        }
        else
        {
            v307 = false;
        }

        double v309;
        if (v259)
        {
            v309 = v260;
        }
        else
        {
            const double v308 = static_cast<double>(v123);
            v309 = v308;
        }

        const bool v310 = (v274 != 0);
        const double v311 = static_cast<double>(v124);
        const double v312 = static_cast<double>(v125);
        const double v313 = static_cast<double>(v126);
        const double v314 = static_cast<double>(v127);
        const double v315 = static_cast<double>(v128);
        const double v316 = static_cast<double>(v129);
        std::array<std::tuple<size_t, size_t>, 5> v317;
        for (std::size_t v318 = 0; v318 < 5; ++v318)
        {
            std::get<0>(v317[v318]) = input.m_live.m_requested.m_value.m_input[v318].m_parentIndex;
            std::get<1>(v317[v318]) = input.m_live.m_requested.m_value.m_input[v318].m_parentMult;
        }

        std::array<std::tuple<std::int64_t, std::int64_t, std::array<bool, 16>>, 6> v319;
        for (std::size_t v320 = 0; v320 < 6; ++v320)
        {
            std::get<0>(v319[v320]) = input.m_live.m_requested.m_value.m_rhythm[v320].m_resetLoopIndex;
            std::get<1>(v319[v320]) = input.m_live.m_requested.m_value.m_rhythm[v320].m_size;
            std::get<2>(v319[v320]) = input.m_live.m_requested.m_value.m_rhythm[v320].m_gate;
        }

        TheoryOfTimeSetSettings::Input v321;
        v321.m_edges = v317;
        v321.m_rhythms = v319;
        TheoryOfTimeSetSettings::Process(state.m_processor.m_core.m_clock.m_core.m_base, v321);
        const double v326 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_unmodulatedPhase;
        NonagonClockStep::Input v377;
        v377.m_transport.m_running = v257;
        v377.m_transport.m_restart = v307;
        v377.m_transport.m_externalFrequency.m_present = v259;
        v377.m_transport.m_externalFrequency.m_value = v260;
        v377.m_transport.m_seedPhase.m_present = input.m_live.m_transport.m_seedPhase.m_present;
        v377.m_transport.m_seedPhase.m_value = input.m_live.m_transport.m_seedPhase.m_value;
        v377.m_transport.m_engineSample = input.m_live.m_transport.m_engineSample;
        v377.m_keepAlive = v310;
        v377.m_frequency = v309;
        v377.m_controls.m_skew = v311;
        v377.m_controls.m_mult = v312;
        v377.m_controls.m_shape = v313;
        v377.m_controls.m_center = v314;
        v377.m_controls.m_slope = v315;
        v377.m_controls.m_depth = v316;
        [[maybe_unused]] const auto v378 = NonagonClockStep::Process(state.m_processor.m_core.m_clock, v377);
        const double v379 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_unmodulatedPhase;
        const double v380 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_modulatedPhase;
        const double v381 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_modulatedPhaseIncrement;
        const bool v382 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_turnaroundPhase.m_present;
        const double v383 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_turnaroundPhase.m_value;
        const std::int64_t v384 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_unmodulatedGlobalTickPosition;
        const std::int64_t v385 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_modulatedGlobalTickPosition;
        const std::int64_t v386 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_previousModulatedGlobalTickPosition;
        const std::array<std::tuple<std::tuple<size_t, size_t>, std::tuple<std::int64_t, std::int64_t, std::array<bool, 16>>, size_t, size_t, bool, bool, bool>, 6> v387 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_loops;
        const bool v388 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_running;
        const bool v389 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_anyChange;
        const bool v390 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_started;
        const bool v391 = state.m_processor.m_core.m_clock.m_core.m_base.m_sample.m_rebased;
        const bool v392 = state.m_processor.m_core.m_sequencer.m_initialized;
        bool v394;
        if (v389)
        {
            v394 = true;
        }
        else
        {
            const bool v393 = !v392;
            v394 = v393;
        }

        bool v397;
        if (v394)
        {
            v397 = true;
        }
        else
        {
            const bool v395 = !v257;
            bool v396;
            if (v395)
            {
                v396 = input.m_live.m_hostFrame;
            }
            else
            {
                v396 = false;
            }

            v397 = v396;
        }

        const bool v398 = (v397 == true);
        if (v398)
        {
            const size_t v399 = static_cast<size_t>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[0].m_switch);
            const size_t v400 = (static_cast<size_t>(2) - static_cast<size_t>(v399));
            const unsigned v401 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[0].m_elements[0]);
            const unsigned v402 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[0].m_elements[1]);
            const unsigned v403 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[0].m_elements[2]);
            const unsigned v404 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[0].m_elements[3]);
            const unsigned v405 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[0].m_elements[4]);
            const unsigned v406 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[0].m_elements[5]);
            unsigned char v407{};
            for (std::size_t v408 = 0; v408 < 7; ++v408)
            {
                v407 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[0].m_rhs[v408]) << v408);
            }

            const size_t v409 = static_cast<size_t>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[1].m_switch);
            const size_t v410 = (static_cast<size_t>(2) - static_cast<size_t>(v409));
            const unsigned v411 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[1].m_elements[0]);
            const unsigned v412 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[1].m_elements[1]);
            const unsigned v413 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[1].m_elements[2]);
            const unsigned v414 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[1].m_elements[3]);
            const unsigned v415 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[1].m_elements[4]);
            const unsigned v416 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[1].m_elements[5]);
            unsigned char v417{};
            for (std::size_t v418 = 0; v418 < 7; ++v418)
            {
                v417 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[1].m_rhs[v418]) << v418);
            }

            const size_t v419 = static_cast<size_t>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[2].m_switch);
            const size_t v420 = (static_cast<size_t>(2) - static_cast<size_t>(v419));
            const unsigned v421 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[2].m_elements[0]);
            const unsigned v422 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[2].m_elements[1]);
            const unsigned v423 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[2].m_elements[2]);
            const unsigned v424 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[2].m_elements[3]);
            const unsigned v425 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[2].m_elements[4]);
            const unsigned v426 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[2].m_elements[5]);
            unsigned char v427{};
            for (std::size_t v428 = 0; v428 < 7; ++v428)
            {
                v427 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[2].m_rhs[v428]) << v428);
            }

            const size_t v429 = static_cast<size_t>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[3].m_switch);
            const size_t v430 = (static_cast<size_t>(2) - static_cast<size_t>(v429));
            const unsigned v431 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[3].m_elements[0]);
            const unsigned v432 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[3].m_elements[1]);
            const unsigned v433 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[3].m_elements[2]);
            const unsigned v434 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[3].m_elements[3]);
            const unsigned v435 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[3].m_elements[4]);
            const unsigned v436 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[3].m_elements[5]);
            unsigned char v437{};
            for (std::size_t v438 = 0; v438 < 7; ++v438)
            {
                v437 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[3].m_rhs[v438]) << v438);
            }

            const size_t v439 = static_cast<size_t>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[4].m_switch);
            const size_t v440 = (static_cast<size_t>(2) - static_cast<size_t>(v439));
            const unsigned v441 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[4].m_elements[0]);
            const unsigned v442 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[4].m_elements[1]);
            const unsigned v443 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[4].m_elements[2]);
            const unsigned v444 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[4].m_elements[3]);
            const unsigned v445 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[4].m_elements[4]);
            const unsigned v446 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[4].m_elements[5]);
            unsigned char v447{};
            for (std::size_t v448 = 0; v448 < 7; ++v448)
            {
                v447 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[4].m_rhs[v448]) << v448);
            }

            const size_t v449 = static_cast<size_t>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[5].m_switch);
            const size_t v450 = (static_cast<size_t>(2) - static_cast<size_t>(v449));
            const unsigned v451 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[5].m_elements[0]);
            const unsigned v452 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[5].m_elements[1]);
            const unsigned v453 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[5].m_elements[2]);
            const unsigned v454 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[5].m_elements[3]);
            const unsigned v455 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[5].m_elements[4]);
            const unsigned v456 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[5].m_elements[5]);
            unsigned char v457{};
            for (std::size_t v458 = 0; v458 < 7; ++v458)
            {
                v457 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_matrix.m_value.m_operationInput[5].m_rhs[v458]) << v458);
            }

            const unsigned v459 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_accumulatorInput[0].m_interval);
            const unsigned v460 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_accumulatorInput[1].m_interval);
            const unsigned v461 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_accumulatorInput[2].m_interval);
            [[maybe_unused]] unsigned char loop_v462;
            loop_v462 = static_cast<unsigned char>(0ULL);
            for (std::size_t v463 = 0; v463 < 6; ++v463)
            {
                const bool v464 = (input.m_live.m_settings.m_matrix.m_value.m_laneInput[0].m_coMuteInput.m_coMutes[v463] == true);
                unsigned char v467;
                if (v464)
                {
                    const unsigned char v465 = static_cast<unsigned char>((static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v463) & 63ULL);
                    const unsigned char v466 = (loop_v462 | v465);
                    v467 = v466;
                }
                else
                {
                    v467 = loop_v462;
                }

                loop_v462 = v467;
            }

            const unsigned char v468 = static_cast<unsigned char>((~static_cast<unsigned long long>(loop_v462)) & 63ULL);
            const unsigned v469 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_laneInput[0].m_chooserInput.m_baseStrategy);
            const unsigned v470 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_laneInput[0].m_chooserInput.m_strategy);
            [[maybe_unused]] unsigned char loop_v471;
            loop_v471 = static_cast<unsigned char>(0ULL);
            for (std::size_t v472 = 0; v472 < 6; ++v472)
            {
                const bool v473 = (input.m_live.m_settings.m_matrix.m_value.m_laneInput[1].m_coMuteInput.m_coMutes[v472] == true);
                unsigned char v476;
                if (v473)
                {
                    const unsigned char v474 = static_cast<unsigned char>((static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v472) & 63ULL);
                    const unsigned char v475 = (loop_v471 | v474);
                    v476 = v475;
                }
                else
                {
                    v476 = loop_v471;
                }

                loop_v471 = v476;
            }

            const unsigned char v477 = static_cast<unsigned char>((~static_cast<unsigned long long>(loop_v471)) & 63ULL);
            const unsigned v478 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_laneInput[1].m_chooserInput.m_baseStrategy);
            const unsigned v479 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_laneInput[1].m_chooserInput.m_strategy);
            [[maybe_unused]] unsigned char loop_v480;
            loop_v480 = static_cast<unsigned char>(0ULL);
            for (std::size_t v481 = 0; v481 < 6; ++v481)
            {
                const bool v482 = (input.m_live.m_settings.m_matrix.m_value.m_laneInput[2].m_coMuteInput.m_coMutes[v481] == true);
                unsigned char v485;
                if (v482)
                {
                    const unsigned char v483 = static_cast<unsigned char>((static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v481) & 63ULL);
                    const unsigned char v484 = (loop_v480 | v483);
                    v485 = v484;
                }
                else
                {
                    v485 = loop_v480;
                }

                loop_v480 = v485;
            }

            const unsigned char v486 = static_cast<unsigned char>((~static_cast<unsigned long long>(loop_v480)) & 63ULL);
            const unsigned v487 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_laneInput[2].m_chooserInput.m_baseStrategy);
            const unsigned v488 = static_cast<unsigned>(input.m_live.m_settings.m_matrix.m_value.m_laneInput[2].m_chooserInput.m_strategy);
            const size_t v489 = (static_cast<size_t>(3) * static_cast<size_t>(0));
            const size_t v490 = (static_cast<size_t>(v489) + static_cast<size_t>(0));
            std::array<std::tuple<float, float, float, float, float>, 9> v491;
            std::get<0>(v491[0]) = v130;
            std::get<1>(v491[0]) = v131;
            std::get<2>(v491[0]) = v132;
            std::get<3>(v491[0]) = v133;
            std::get<4>(v491[0]) = v134;
            std::get<0>(v491[1]) = v135;
            std::get<1>(v491[1]) = v136;
            std::get<2>(v491[1]) = v137;
            std::get<3>(v491[1]) = v138;
            std::get<4>(v491[1]) = v139;
            std::get<0>(v491[2]) = v140;
            std::get<1>(v491[2]) = v141;
            std::get<2>(v491[2]) = v142;
            std::get<3>(v491[2]) = v143;
            std::get<4>(v491[2]) = v144;
            std::get<0>(v491[3]) = v145;
            std::get<1>(v491[3]) = v146;
            std::get<2>(v491[3]) = v147;
            std::get<3>(v491[3]) = v148;
            std::get<4>(v491[3]) = v149;
            std::get<0>(v491[4]) = v150;
            std::get<1>(v491[4]) = v151;
            std::get<2>(v491[4]) = v152;
            std::get<3>(v491[4]) = v153;
            std::get<4>(v491[4]) = v154;
            std::get<0>(v491[5]) = v155;
            std::get<1>(v491[5]) = v156;
            std::get<2>(v491[5]) = v157;
            std::get<3>(v491[5]) = v158;
            std::get<4>(v491[5]) = v159;
            std::get<0>(v491[6]) = v160;
            std::get<1>(v491[6]) = v161;
            std::get<2>(v491[6]) = v162;
            std::get<3>(v491[6]) = v163;
            std::get<4>(v491[6]) = v164;
            std::get<0>(v491[7]) = v165;
            std::get<1>(v491[7]) = v166;
            std::get<2>(v491[7]) = v167;
            std::get<3>(v491[7]) = v168;
            std::get<4>(v491[7]) = v169;
            std::get<0>(v491[8]) = v170;
            std::get<1>(v491[8]) = v171;
            std::get<2>(v491[8]) = v172;
            std::get<3>(v491[8]) = v173;
            std::get<4>(v491[8]) = v174;
            const size_t v492 = (static_cast<size_t>(3) * static_cast<size_t>(0));
            const size_t v493 = (static_cast<size_t>(v492) + static_cast<size_t>(1));
            std::array<std::tuple<float, float, float, float, float>, 9> v494;
            std::get<0>(v494[0]) = v130;
            std::get<1>(v494[0]) = v131;
            std::get<2>(v494[0]) = v132;
            std::get<3>(v494[0]) = v133;
            std::get<4>(v494[0]) = v134;
            std::get<0>(v494[1]) = v135;
            std::get<1>(v494[1]) = v136;
            std::get<2>(v494[1]) = v137;
            std::get<3>(v494[1]) = v138;
            std::get<4>(v494[1]) = v139;
            std::get<0>(v494[2]) = v140;
            std::get<1>(v494[2]) = v141;
            std::get<2>(v494[2]) = v142;
            std::get<3>(v494[2]) = v143;
            std::get<4>(v494[2]) = v144;
            std::get<0>(v494[3]) = v145;
            std::get<1>(v494[3]) = v146;
            std::get<2>(v494[3]) = v147;
            std::get<3>(v494[3]) = v148;
            std::get<4>(v494[3]) = v149;
            std::get<0>(v494[4]) = v150;
            std::get<1>(v494[4]) = v151;
            std::get<2>(v494[4]) = v152;
            std::get<3>(v494[4]) = v153;
            std::get<4>(v494[4]) = v154;
            std::get<0>(v494[5]) = v155;
            std::get<1>(v494[5]) = v156;
            std::get<2>(v494[5]) = v157;
            std::get<3>(v494[5]) = v158;
            std::get<4>(v494[5]) = v159;
            std::get<0>(v494[6]) = v160;
            std::get<1>(v494[6]) = v161;
            std::get<2>(v494[6]) = v162;
            std::get<3>(v494[6]) = v163;
            std::get<4>(v494[6]) = v164;
            std::get<0>(v494[7]) = v165;
            std::get<1>(v494[7]) = v166;
            std::get<2>(v494[7]) = v167;
            std::get<3>(v494[7]) = v168;
            std::get<4>(v494[7]) = v169;
            std::get<0>(v494[8]) = v170;
            std::get<1>(v494[8]) = v171;
            std::get<2>(v494[8]) = v172;
            std::get<3>(v494[8]) = v173;
            std::get<4>(v494[8]) = v174;
            const size_t v495 = (static_cast<size_t>(3) * static_cast<size_t>(0));
            const size_t v496 = (static_cast<size_t>(v495) + static_cast<size_t>(2));
            std::array<std::tuple<float, float, float, float, float>, 9> v497;
            std::get<0>(v497[0]) = v130;
            std::get<1>(v497[0]) = v131;
            std::get<2>(v497[0]) = v132;
            std::get<3>(v497[0]) = v133;
            std::get<4>(v497[0]) = v134;
            std::get<0>(v497[1]) = v135;
            std::get<1>(v497[1]) = v136;
            std::get<2>(v497[1]) = v137;
            std::get<3>(v497[1]) = v138;
            std::get<4>(v497[1]) = v139;
            std::get<0>(v497[2]) = v140;
            std::get<1>(v497[2]) = v141;
            std::get<2>(v497[2]) = v142;
            std::get<3>(v497[2]) = v143;
            std::get<4>(v497[2]) = v144;
            std::get<0>(v497[3]) = v145;
            std::get<1>(v497[3]) = v146;
            std::get<2>(v497[3]) = v147;
            std::get<3>(v497[3]) = v148;
            std::get<4>(v497[3]) = v149;
            std::get<0>(v497[4]) = v150;
            std::get<1>(v497[4]) = v151;
            std::get<2>(v497[4]) = v152;
            std::get<3>(v497[4]) = v153;
            std::get<4>(v497[4]) = v154;
            std::get<0>(v497[5]) = v155;
            std::get<1>(v497[5]) = v156;
            std::get<2>(v497[5]) = v157;
            std::get<3>(v497[5]) = v158;
            std::get<4>(v497[5]) = v159;
            std::get<0>(v497[6]) = v160;
            std::get<1>(v497[6]) = v161;
            std::get<2>(v497[6]) = v162;
            std::get<3>(v497[6]) = v163;
            std::get<4>(v497[6]) = v164;
            std::get<0>(v497[7]) = v165;
            std::get<1>(v497[7]) = v166;
            std::get<2>(v497[7]) = v167;
            std::get<3>(v497[7]) = v168;
            std::get<4>(v497[7]) = v169;
            std::get<0>(v497[8]) = v170;
            std::get<1>(v497[8]) = v171;
            std::get<2>(v497[8]) = v172;
            std::get<3>(v497[8]) = v173;
            std::get<4>(v497[8]) = v174;
            const float v498 = (0.0f + std::get<0>(v491[v490]));
            const float v499 = (std::get<0>(v494[v493]) * std::get<1>(v494[v493]));
            const float v500 = (v498 - v499);
            const float v501 = (v500 + std::get<0>(v494[v493]));
            const float v502 = (std::get<0>(v497[v496]) * std::get<1>(v497[v496]));
            const float v503 = (v501 - v502);
            const float v504 = (v503 + std::get<0>(v497[v496]));
            const size_t v505 = (static_cast<size_t>(3) * static_cast<size_t>(1));
            const size_t v506 = (static_cast<size_t>(v505) + static_cast<size_t>(0));
            std::array<std::tuple<float, float, float, float, float>, 9> v507;
            std::get<0>(v507[0]) = v130;
            std::get<1>(v507[0]) = v131;
            std::get<2>(v507[0]) = v132;
            std::get<3>(v507[0]) = v133;
            std::get<4>(v507[0]) = v134;
            std::get<0>(v507[1]) = v135;
            std::get<1>(v507[1]) = v136;
            std::get<2>(v507[1]) = v137;
            std::get<3>(v507[1]) = v138;
            std::get<4>(v507[1]) = v139;
            std::get<0>(v507[2]) = v140;
            std::get<1>(v507[2]) = v141;
            std::get<2>(v507[2]) = v142;
            std::get<3>(v507[2]) = v143;
            std::get<4>(v507[2]) = v144;
            std::get<0>(v507[3]) = v145;
            std::get<1>(v507[3]) = v146;
            std::get<2>(v507[3]) = v147;
            std::get<3>(v507[3]) = v148;
            std::get<4>(v507[3]) = v149;
            std::get<0>(v507[4]) = v150;
            std::get<1>(v507[4]) = v151;
            std::get<2>(v507[4]) = v152;
            std::get<3>(v507[4]) = v153;
            std::get<4>(v507[4]) = v154;
            std::get<0>(v507[5]) = v155;
            std::get<1>(v507[5]) = v156;
            std::get<2>(v507[5]) = v157;
            std::get<3>(v507[5]) = v158;
            std::get<4>(v507[5]) = v159;
            std::get<0>(v507[6]) = v160;
            std::get<1>(v507[6]) = v161;
            std::get<2>(v507[6]) = v162;
            std::get<3>(v507[6]) = v163;
            std::get<4>(v507[6]) = v164;
            std::get<0>(v507[7]) = v165;
            std::get<1>(v507[7]) = v166;
            std::get<2>(v507[7]) = v167;
            std::get<3>(v507[7]) = v168;
            std::get<4>(v507[7]) = v169;
            std::get<0>(v507[8]) = v170;
            std::get<1>(v507[8]) = v171;
            std::get<2>(v507[8]) = v172;
            std::get<3>(v507[8]) = v173;
            std::get<4>(v507[8]) = v174;
            const size_t v508 = (static_cast<size_t>(3) * static_cast<size_t>(1));
            const size_t v509 = (static_cast<size_t>(v508) + static_cast<size_t>(1));
            std::array<std::tuple<float, float, float, float, float>, 9> v510;
            std::get<0>(v510[0]) = v130;
            std::get<1>(v510[0]) = v131;
            std::get<2>(v510[0]) = v132;
            std::get<3>(v510[0]) = v133;
            std::get<4>(v510[0]) = v134;
            std::get<0>(v510[1]) = v135;
            std::get<1>(v510[1]) = v136;
            std::get<2>(v510[1]) = v137;
            std::get<3>(v510[1]) = v138;
            std::get<4>(v510[1]) = v139;
            std::get<0>(v510[2]) = v140;
            std::get<1>(v510[2]) = v141;
            std::get<2>(v510[2]) = v142;
            std::get<3>(v510[2]) = v143;
            std::get<4>(v510[2]) = v144;
            std::get<0>(v510[3]) = v145;
            std::get<1>(v510[3]) = v146;
            std::get<2>(v510[3]) = v147;
            std::get<3>(v510[3]) = v148;
            std::get<4>(v510[3]) = v149;
            std::get<0>(v510[4]) = v150;
            std::get<1>(v510[4]) = v151;
            std::get<2>(v510[4]) = v152;
            std::get<3>(v510[4]) = v153;
            std::get<4>(v510[4]) = v154;
            std::get<0>(v510[5]) = v155;
            std::get<1>(v510[5]) = v156;
            std::get<2>(v510[5]) = v157;
            std::get<3>(v510[5]) = v158;
            std::get<4>(v510[5]) = v159;
            std::get<0>(v510[6]) = v160;
            std::get<1>(v510[6]) = v161;
            std::get<2>(v510[6]) = v162;
            std::get<3>(v510[6]) = v163;
            std::get<4>(v510[6]) = v164;
            std::get<0>(v510[7]) = v165;
            std::get<1>(v510[7]) = v166;
            std::get<2>(v510[7]) = v167;
            std::get<3>(v510[7]) = v168;
            std::get<4>(v510[7]) = v169;
            std::get<0>(v510[8]) = v170;
            std::get<1>(v510[8]) = v171;
            std::get<2>(v510[8]) = v172;
            std::get<3>(v510[8]) = v173;
            std::get<4>(v510[8]) = v174;
            const size_t v511 = (static_cast<size_t>(3) * static_cast<size_t>(1));
            const size_t v512 = (static_cast<size_t>(v511) + static_cast<size_t>(2));
            std::array<std::tuple<float, float, float, float, float>, 9> v513;
            std::get<0>(v513[0]) = v130;
            std::get<1>(v513[0]) = v131;
            std::get<2>(v513[0]) = v132;
            std::get<3>(v513[0]) = v133;
            std::get<4>(v513[0]) = v134;
            std::get<0>(v513[1]) = v135;
            std::get<1>(v513[1]) = v136;
            std::get<2>(v513[1]) = v137;
            std::get<3>(v513[1]) = v138;
            std::get<4>(v513[1]) = v139;
            std::get<0>(v513[2]) = v140;
            std::get<1>(v513[2]) = v141;
            std::get<2>(v513[2]) = v142;
            std::get<3>(v513[2]) = v143;
            std::get<4>(v513[2]) = v144;
            std::get<0>(v513[3]) = v145;
            std::get<1>(v513[3]) = v146;
            std::get<2>(v513[3]) = v147;
            std::get<3>(v513[3]) = v148;
            std::get<4>(v513[3]) = v149;
            std::get<0>(v513[4]) = v150;
            std::get<1>(v513[4]) = v151;
            std::get<2>(v513[4]) = v152;
            std::get<3>(v513[4]) = v153;
            std::get<4>(v513[4]) = v154;
            std::get<0>(v513[5]) = v155;
            std::get<1>(v513[5]) = v156;
            std::get<2>(v513[5]) = v157;
            std::get<3>(v513[5]) = v158;
            std::get<4>(v513[5]) = v159;
            std::get<0>(v513[6]) = v160;
            std::get<1>(v513[6]) = v161;
            std::get<2>(v513[6]) = v162;
            std::get<3>(v513[6]) = v163;
            std::get<4>(v513[6]) = v164;
            std::get<0>(v513[7]) = v165;
            std::get<1>(v513[7]) = v166;
            std::get<2>(v513[7]) = v167;
            std::get<3>(v513[7]) = v168;
            std::get<4>(v513[7]) = v169;
            std::get<0>(v513[8]) = v170;
            std::get<1>(v513[8]) = v171;
            std::get<2>(v513[8]) = v172;
            std::get<3>(v513[8]) = v173;
            std::get<4>(v513[8]) = v174;
            const float v514 = (0.0f + std::get<0>(v507[v506]));
            const float v515 = (std::get<0>(v510[v509]) * std::get<1>(v510[v509]));
            const float v516 = (v514 - v515);
            const float v517 = (v516 + std::get<0>(v510[v509]));
            const float v518 = (std::get<0>(v513[v512]) * std::get<1>(v513[v512]));
            const float v519 = (v517 - v518);
            const float v520 = (v519 + std::get<0>(v513[v512]));
            const size_t v521 = (static_cast<size_t>(3) * static_cast<size_t>(2));
            const size_t v522 = (static_cast<size_t>(v521) + static_cast<size_t>(0));
            std::array<std::tuple<float, float, float, float, float>, 9> v523;
            std::get<0>(v523[0]) = v130;
            std::get<1>(v523[0]) = v131;
            std::get<2>(v523[0]) = v132;
            std::get<3>(v523[0]) = v133;
            std::get<4>(v523[0]) = v134;
            std::get<0>(v523[1]) = v135;
            std::get<1>(v523[1]) = v136;
            std::get<2>(v523[1]) = v137;
            std::get<3>(v523[1]) = v138;
            std::get<4>(v523[1]) = v139;
            std::get<0>(v523[2]) = v140;
            std::get<1>(v523[2]) = v141;
            std::get<2>(v523[2]) = v142;
            std::get<3>(v523[2]) = v143;
            std::get<4>(v523[2]) = v144;
            std::get<0>(v523[3]) = v145;
            std::get<1>(v523[3]) = v146;
            std::get<2>(v523[3]) = v147;
            std::get<3>(v523[3]) = v148;
            std::get<4>(v523[3]) = v149;
            std::get<0>(v523[4]) = v150;
            std::get<1>(v523[4]) = v151;
            std::get<2>(v523[4]) = v152;
            std::get<3>(v523[4]) = v153;
            std::get<4>(v523[4]) = v154;
            std::get<0>(v523[5]) = v155;
            std::get<1>(v523[5]) = v156;
            std::get<2>(v523[5]) = v157;
            std::get<3>(v523[5]) = v158;
            std::get<4>(v523[5]) = v159;
            std::get<0>(v523[6]) = v160;
            std::get<1>(v523[6]) = v161;
            std::get<2>(v523[6]) = v162;
            std::get<3>(v523[6]) = v163;
            std::get<4>(v523[6]) = v164;
            std::get<0>(v523[7]) = v165;
            std::get<1>(v523[7]) = v166;
            std::get<2>(v523[7]) = v167;
            std::get<3>(v523[7]) = v168;
            std::get<4>(v523[7]) = v169;
            std::get<0>(v523[8]) = v170;
            std::get<1>(v523[8]) = v171;
            std::get<2>(v523[8]) = v172;
            std::get<3>(v523[8]) = v173;
            std::get<4>(v523[8]) = v174;
            const size_t v524 = (static_cast<size_t>(3) * static_cast<size_t>(2));
            const size_t v525 = (static_cast<size_t>(v524) + static_cast<size_t>(1));
            std::array<std::tuple<float, float, float, float, float>, 9> v526;
            std::get<0>(v526[0]) = v130;
            std::get<1>(v526[0]) = v131;
            std::get<2>(v526[0]) = v132;
            std::get<3>(v526[0]) = v133;
            std::get<4>(v526[0]) = v134;
            std::get<0>(v526[1]) = v135;
            std::get<1>(v526[1]) = v136;
            std::get<2>(v526[1]) = v137;
            std::get<3>(v526[1]) = v138;
            std::get<4>(v526[1]) = v139;
            std::get<0>(v526[2]) = v140;
            std::get<1>(v526[2]) = v141;
            std::get<2>(v526[2]) = v142;
            std::get<3>(v526[2]) = v143;
            std::get<4>(v526[2]) = v144;
            std::get<0>(v526[3]) = v145;
            std::get<1>(v526[3]) = v146;
            std::get<2>(v526[3]) = v147;
            std::get<3>(v526[3]) = v148;
            std::get<4>(v526[3]) = v149;
            std::get<0>(v526[4]) = v150;
            std::get<1>(v526[4]) = v151;
            std::get<2>(v526[4]) = v152;
            std::get<3>(v526[4]) = v153;
            std::get<4>(v526[4]) = v154;
            std::get<0>(v526[5]) = v155;
            std::get<1>(v526[5]) = v156;
            std::get<2>(v526[5]) = v157;
            std::get<3>(v526[5]) = v158;
            std::get<4>(v526[5]) = v159;
            std::get<0>(v526[6]) = v160;
            std::get<1>(v526[6]) = v161;
            std::get<2>(v526[6]) = v162;
            std::get<3>(v526[6]) = v163;
            std::get<4>(v526[6]) = v164;
            std::get<0>(v526[7]) = v165;
            std::get<1>(v526[7]) = v166;
            std::get<2>(v526[7]) = v167;
            std::get<3>(v526[7]) = v168;
            std::get<4>(v526[7]) = v169;
            std::get<0>(v526[8]) = v170;
            std::get<1>(v526[8]) = v171;
            std::get<2>(v526[8]) = v172;
            std::get<3>(v526[8]) = v173;
            std::get<4>(v526[8]) = v174;
            const size_t v527 = (static_cast<size_t>(3) * static_cast<size_t>(2));
            const size_t v528 = (static_cast<size_t>(v527) + static_cast<size_t>(2));
            std::array<std::tuple<float, float, float, float, float>, 9> v529;
            std::get<0>(v529[0]) = v130;
            std::get<1>(v529[0]) = v131;
            std::get<2>(v529[0]) = v132;
            std::get<3>(v529[0]) = v133;
            std::get<4>(v529[0]) = v134;
            std::get<0>(v529[1]) = v135;
            std::get<1>(v529[1]) = v136;
            std::get<2>(v529[1]) = v137;
            std::get<3>(v529[1]) = v138;
            std::get<4>(v529[1]) = v139;
            std::get<0>(v529[2]) = v140;
            std::get<1>(v529[2]) = v141;
            std::get<2>(v529[2]) = v142;
            std::get<3>(v529[2]) = v143;
            std::get<4>(v529[2]) = v144;
            std::get<0>(v529[3]) = v145;
            std::get<1>(v529[3]) = v146;
            std::get<2>(v529[3]) = v147;
            std::get<3>(v529[3]) = v148;
            std::get<4>(v529[3]) = v149;
            std::get<0>(v529[4]) = v150;
            std::get<1>(v529[4]) = v151;
            std::get<2>(v529[4]) = v152;
            std::get<3>(v529[4]) = v153;
            std::get<4>(v529[4]) = v154;
            std::get<0>(v529[5]) = v155;
            std::get<1>(v529[5]) = v156;
            std::get<2>(v529[5]) = v157;
            std::get<3>(v529[5]) = v158;
            std::get<4>(v529[5]) = v159;
            std::get<0>(v529[6]) = v160;
            std::get<1>(v529[6]) = v161;
            std::get<2>(v529[6]) = v162;
            std::get<3>(v529[6]) = v163;
            std::get<4>(v529[6]) = v164;
            std::get<0>(v529[7]) = v165;
            std::get<1>(v529[7]) = v166;
            std::get<2>(v529[7]) = v167;
            std::get<3>(v529[7]) = v168;
            std::get<4>(v529[7]) = v169;
            std::get<0>(v529[8]) = v170;
            std::get<1>(v529[8]) = v171;
            std::get<2>(v529[8]) = v172;
            std::get<3>(v529[8]) = v173;
            std::get<4>(v529[8]) = v174;
            const float v530 = (0.0f + std::get<0>(v523[v522]));
            const float v531 = (std::get<0>(v526[v525]) * std::get<1>(v526[v525]));
            const float v532 = (v530 - v531);
            const float v533 = (v532 + std::get<0>(v526[v525]));
            const float v534 = (std::get<0>(v529[v528]) * std::get<1>(v529[v528]));
            const float v535 = (v533 - v534);
            const float v536 = (v535 + std::get<0>(v529[v528]));
            const size_t v537 = (static_cast<size_t>(0) / static_cast<size_t>(3));
            const bool v538 = (v537 == 0);
            bool v539;
            if (v538)
            {
                v539 = true;
            }
            else
            {
                v539 = false;
            }

            const bool v540 = (v539 == true);
            float v549;
            float v550;
            float v551;
            float v552;
            float v553;
            if (v540)
            {
                v549 = v498;
                v550 = v500;
                v551 = v501;
                v552 = v503;
                v553 = v504;
            }
            else
            {
                const bool v541 = (v537 == 1);
                bool v542;
                if (v541)
                {
                    v542 = true;
                }
                else
                {
                    v542 = false;
                }

                const bool v543 = (v542 == true);
                float v544;
                float v545;
                float v546;
                float v547;
                float v548;
                if (v543)
                {
                    v544 = v514;
                    v545 = v516;
                    v546 = v517;
                    v547 = v519;
                    v548 = v520;
                }
                else
                {
                    v544 = v530;
                    v545 = v532;
                    v546 = v533;
                    v547 = v535;
                    v548 = v536;
                }

                v549 = v544;
                v550 = v545;
                v551 = v546;
                v552 = v547;
                v553 = v548;
            }

            const size_t v554 = (static_cast<size_t>(0) % static_cast<size_t>(3));
            const bool v555 = (v554 == 0);
            bool v556;
            if (v555)
            {
                v556 = true;
            }
            else
            {
                v556 = false;
            }

            const bool v557 = (v556 == true);
            float v563;
            float v564;
            if (v557)
            {
                v563 = 0.0f;
                v564 = v549;
            }
            else
            {
                const bool v558 = (v554 == 1);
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
                float v561;
                float v562;
                if (v560)
                {
                    v561 = v550;
                    v562 = v551;
                }
                else
                {
                    v561 = v552;
                    v562 = v553;
                }

                v563 = v561;
                v564 = v562;
            }

            const bool v565 = (input.m_live.m_settings.m_arps.m_value.m_input[0].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v568;
            if (v565)
            {
                v568 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v566 = (static_cast<std::int64_t>(8LL) < input.m_live.m_settings.m_arps.m_value.m_input[0].m_rhythmLength);
                std::int64_t v567;
                if (v566)
                {
                    v567 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v567 = input.m_live.m_settings.m_arps.m_value.m_input[0].m_rhythmLength;
                }

                v568 = v567;
            }

            const size_t v569 = static_cast<size_t>(v568);
            unsigned char v570{};
            for (std::size_t v571 = 0; v571 < 8; ++v571)
            {
                v570 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_arps.m_value.m_input[0].m_rhythm[v571]) << v571);
            }

            const double v572 = static_cast<double>(v132);
            const double v573 = static_cast<double>(v133);
            const double v574 = static_cast<double>(v134);
            const double v575 = static_cast<double>(v563);
            const double v576 = static_cast<double>(v564);
            const size_t v577 = (static_cast<size_t>(1) / static_cast<size_t>(3));
            const bool v578 = (v577 == 0);
            bool v579;
            if (v578)
            {
                v579 = true;
            }
            else
            {
                v579 = false;
            }

            const bool v580 = (v579 == true);
            float v589;
            float v590;
            float v591;
            float v592;
            float v593;
            if (v580)
            {
                v589 = v498;
                v590 = v500;
                v591 = v501;
                v592 = v503;
                v593 = v504;
            }
            else
            {
                const bool v581 = (v577 == 1);
                bool v582;
                if (v581)
                {
                    v582 = true;
                }
                else
                {
                    v582 = false;
                }

                const bool v583 = (v582 == true);
                float v584;
                float v585;
                float v586;
                float v587;
                float v588;
                if (v583)
                {
                    v584 = v514;
                    v585 = v516;
                    v586 = v517;
                    v587 = v519;
                    v588 = v520;
                }
                else
                {
                    v584 = v530;
                    v585 = v532;
                    v586 = v533;
                    v587 = v535;
                    v588 = v536;
                }

                v589 = v584;
                v590 = v585;
                v591 = v586;
                v592 = v587;
                v593 = v588;
            }

            const size_t v594 = (static_cast<size_t>(1) % static_cast<size_t>(3));
            const bool v595 = (v594 == 0);
            bool v596;
            if (v595)
            {
                v596 = true;
            }
            else
            {
                v596 = false;
            }

            const bool v597 = (v596 == true);
            float v603;
            float v604;
            if (v597)
            {
                v603 = 0.0f;
                v604 = v589;
            }
            else
            {
                const bool v598 = (v594 == 1);
                bool v599;
                if (v598)
                {
                    v599 = true;
                }
                else
                {
                    v599 = false;
                }

                const bool v600 = (v599 == true);
                float v601;
                float v602;
                if (v600)
                {
                    v601 = v590;
                    v602 = v591;
                }
                else
                {
                    v601 = v592;
                    v602 = v593;
                }

                v603 = v601;
                v604 = v602;
            }

            const bool v605 = (input.m_live.m_settings.m_arps.m_value.m_input[1].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v608;
            if (v605)
            {
                v608 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v606 = (static_cast<std::int64_t>(8LL) < input.m_live.m_settings.m_arps.m_value.m_input[1].m_rhythmLength);
                std::int64_t v607;
                if (v606)
                {
                    v607 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v607 = input.m_live.m_settings.m_arps.m_value.m_input[1].m_rhythmLength;
                }

                v608 = v607;
            }

            const size_t v609 = static_cast<size_t>(v608);
            unsigned char v610{};
            for (std::size_t v611 = 0; v611 < 8; ++v611)
            {
                v610 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_arps.m_value.m_input[1].m_rhythm[v611]) << v611);
            }

            const double v612 = static_cast<double>(v137);
            const double v613 = static_cast<double>(v138);
            const double v614 = static_cast<double>(v139);
            const double v615 = static_cast<double>(v603);
            const double v616 = static_cast<double>(v604);
            const size_t v617 = (static_cast<size_t>(2) / static_cast<size_t>(3));
            const bool v618 = (v617 == 0);
            bool v619;
            if (v618)
            {
                v619 = true;
            }
            else
            {
                v619 = false;
            }

            const bool v620 = (v619 == true);
            float v629;
            float v630;
            float v631;
            float v632;
            float v633;
            if (v620)
            {
                v629 = v498;
                v630 = v500;
                v631 = v501;
                v632 = v503;
                v633 = v504;
            }
            else
            {
                const bool v621 = (v617 == 1);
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
                float v624;
                float v625;
                float v626;
                float v627;
                float v628;
                if (v623)
                {
                    v624 = v514;
                    v625 = v516;
                    v626 = v517;
                    v627 = v519;
                    v628 = v520;
                }
                else
                {
                    v624 = v530;
                    v625 = v532;
                    v626 = v533;
                    v627 = v535;
                    v628 = v536;
                }

                v629 = v624;
                v630 = v625;
                v631 = v626;
                v632 = v627;
                v633 = v628;
            }

            const size_t v634 = (static_cast<size_t>(2) % static_cast<size_t>(3));
            const bool v635 = (v634 == 0);
            bool v636;
            if (v635)
            {
                v636 = true;
            }
            else
            {
                v636 = false;
            }

            const bool v637 = (v636 == true);
            float v643;
            float v644;
            if (v637)
            {
                v643 = 0.0f;
                v644 = v629;
            }
            else
            {
                const bool v638 = (v634 == 1);
                bool v639;
                if (v638)
                {
                    v639 = true;
                }
                else
                {
                    v639 = false;
                }

                const bool v640 = (v639 == true);
                float v641;
                float v642;
                if (v640)
                {
                    v641 = v630;
                    v642 = v631;
                }
                else
                {
                    v641 = v632;
                    v642 = v633;
                }

                v643 = v641;
                v644 = v642;
            }

            const bool v645 = (input.m_live.m_settings.m_arps.m_value.m_input[2].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v648;
            if (v645)
            {
                v648 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v646 = (static_cast<std::int64_t>(8LL) < input.m_live.m_settings.m_arps.m_value.m_input[2].m_rhythmLength);
                std::int64_t v647;
                if (v646)
                {
                    v647 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v647 = input.m_live.m_settings.m_arps.m_value.m_input[2].m_rhythmLength;
                }

                v648 = v647;
            }

            const size_t v649 = static_cast<size_t>(v648);
            unsigned char v650{};
            for (std::size_t v651 = 0; v651 < 8; ++v651)
            {
                v650 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_arps.m_value.m_input[2].m_rhythm[v651]) << v651);
            }

            const double v652 = static_cast<double>(v142);
            const double v653 = static_cast<double>(v143);
            const double v654 = static_cast<double>(v144);
            const double v655 = static_cast<double>(v643);
            const double v656 = static_cast<double>(v644);
            const size_t v657 = (static_cast<size_t>(3) / static_cast<size_t>(3));
            const bool v658 = (v657 == 0);
            bool v659;
            if (v658)
            {
                v659 = true;
            }
            else
            {
                v659 = false;
            }

            const bool v660 = (v659 == true);
            float v669;
            float v670;
            float v671;
            float v672;
            float v673;
            if (v660)
            {
                v669 = v498;
                v670 = v500;
                v671 = v501;
                v672 = v503;
                v673 = v504;
            }
            else
            {
                const bool v661 = (v657 == 1);
                bool v662;
                if (v661)
                {
                    v662 = true;
                }
                else
                {
                    v662 = false;
                }

                const bool v663 = (v662 == true);
                float v664;
                float v665;
                float v666;
                float v667;
                float v668;
                if (v663)
                {
                    v664 = v514;
                    v665 = v516;
                    v666 = v517;
                    v667 = v519;
                    v668 = v520;
                }
                else
                {
                    v664 = v530;
                    v665 = v532;
                    v666 = v533;
                    v667 = v535;
                    v668 = v536;
                }

                v669 = v664;
                v670 = v665;
                v671 = v666;
                v672 = v667;
                v673 = v668;
            }

            const size_t v674 = (static_cast<size_t>(3) % static_cast<size_t>(3));
            const bool v675 = (v674 == 0);
            bool v676;
            if (v675)
            {
                v676 = true;
            }
            else
            {
                v676 = false;
            }

            const bool v677 = (v676 == true);
            float v683;
            float v684;
            if (v677)
            {
                v683 = 0.0f;
                v684 = v669;
            }
            else
            {
                const bool v678 = (v674 == 1);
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
                float v681;
                float v682;
                if (v680)
                {
                    v681 = v670;
                    v682 = v671;
                }
                else
                {
                    v681 = v672;
                    v682 = v673;
                }

                v683 = v681;
                v684 = v682;
            }

            const bool v685 = (input.m_live.m_settings.m_arps.m_value.m_input[3].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v688;
            if (v685)
            {
                v688 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v686 = (static_cast<std::int64_t>(8LL) < input.m_live.m_settings.m_arps.m_value.m_input[3].m_rhythmLength);
                std::int64_t v687;
                if (v686)
                {
                    v687 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v687 = input.m_live.m_settings.m_arps.m_value.m_input[3].m_rhythmLength;
                }

                v688 = v687;
            }

            const size_t v689 = static_cast<size_t>(v688);
            unsigned char v690{};
            for (std::size_t v691 = 0; v691 < 8; ++v691)
            {
                v690 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_arps.m_value.m_input[3].m_rhythm[v691]) << v691);
            }

            const double v692 = static_cast<double>(v147);
            const double v693 = static_cast<double>(v148);
            const double v694 = static_cast<double>(v149);
            const double v695 = static_cast<double>(v683);
            const double v696 = static_cast<double>(v684);
            const size_t v697 = (static_cast<size_t>(4) / static_cast<size_t>(3));
            const bool v698 = (v697 == 0);
            bool v699;
            if (v698)
            {
                v699 = true;
            }
            else
            {
                v699 = false;
            }

            const bool v700 = (v699 == true);
            float v709;
            float v710;
            float v711;
            float v712;
            float v713;
            if (v700)
            {
                v709 = v498;
                v710 = v500;
                v711 = v501;
                v712 = v503;
                v713 = v504;
            }
            else
            {
                const bool v701 = (v697 == 1);
                bool v702;
                if (v701)
                {
                    v702 = true;
                }
                else
                {
                    v702 = false;
                }

                const bool v703 = (v702 == true);
                float v704;
                float v705;
                float v706;
                float v707;
                float v708;
                if (v703)
                {
                    v704 = v514;
                    v705 = v516;
                    v706 = v517;
                    v707 = v519;
                    v708 = v520;
                }
                else
                {
                    v704 = v530;
                    v705 = v532;
                    v706 = v533;
                    v707 = v535;
                    v708 = v536;
                }

                v709 = v704;
                v710 = v705;
                v711 = v706;
                v712 = v707;
                v713 = v708;
            }

            const size_t v714 = (static_cast<size_t>(4) % static_cast<size_t>(3));
            const bool v715 = (v714 == 0);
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
            float v723;
            float v724;
            if (v717)
            {
                v723 = 0.0f;
                v724 = v709;
            }
            else
            {
                const bool v718 = (v714 == 1);
                bool v719;
                if (v718)
                {
                    v719 = true;
                }
                else
                {
                    v719 = false;
                }

                const bool v720 = (v719 == true);
                float v721;
                float v722;
                if (v720)
                {
                    v721 = v710;
                    v722 = v711;
                }
                else
                {
                    v721 = v712;
                    v722 = v713;
                }

                v723 = v721;
                v724 = v722;
            }

            const bool v725 = (input.m_live.m_settings.m_arps.m_value.m_input[4].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v728;
            if (v725)
            {
                v728 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v726 = (static_cast<std::int64_t>(8LL) < input.m_live.m_settings.m_arps.m_value.m_input[4].m_rhythmLength);
                std::int64_t v727;
                if (v726)
                {
                    v727 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v727 = input.m_live.m_settings.m_arps.m_value.m_input[4].m_rhythmLength;
                }

                v728 = v727;
            }

            const size_t v729 = static_cast<size_t>(v728);
            unsigned char v730{};
            for (std::size_t v731 = 0; v731 < 8; ++v731)
            {
                v730 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_arps.m_value.m_input[4].m_rhythm[v731]) << v731);
            }

            const double v732 = static_cast<double>(v152);
            const double v733 = static_cast<double>(v153);
            const double v734 = static_cast<double>(v154);
            const double v735 = static_cast<double>(v723);
            const double v736 = static_cast<double>(v724);
            const size_t v737 = (static_cast<size_t>(5) / static_cast<size_t>(3));
            const bool v738 = (v737 == 0);
            bool v739;
            if (v738)
            {
                v739 = true;
            }
            else
            {
                v739 = false;
            }

            const bool v740 = (v739 == true);
            float v749;
            float v750;
            float v751;
            float v752;
            float v753;
            if (v740)
            {
                v749 = v498;
                v750 = v500;
                v751 = v501;
                v752 = v503;
                v753 = v504;
            }
            else
            {
                const bool v741 = (v737 == 1);
                bool v742;
                if (v741)
                {
                    v742 = true;
                }
                else
                {
                    v742 = false;
                }

                const bool v743 = (v742 == true);
                float v744;
                float v745;
                float v746;
                float v747;
                float v748;
                if (v743)
                {
                    v744 = v514;
                    v745 = v516;
                    v746 = v517;
                    v747 = v519;
                    v748 = v520;
                }
                else
                {
                    v744 = v530;
                    v745 = v532;
                    v746 = v533;
                    v747 = v535;
                    v748 = v536;
                }

                v749 = v744;
                v750 = v745;
                v751 = v746;
                v752 = v747;
                v753 = v748;
            }

            const size_t v754 = (static_cast<size_t>(5) % static_cast<size_t>(3));
            const bool v755 = (v754 == 0);
            bool v756;
            if (v755)
            {
                v756 = true;
            }
            else
            {
                v756 = false;
            }

            const bool v757 = (v756 == true);
            float v763;
            float v764;
            if (v757)
            {
                v763 = 0.0f;
                v764 = v749;
            }
            else
            {
                const bool v758 = (v754 == 1);
                bool v759;
                if (v758)
                {
                    v759 = true;
                }
                else
                {
                    v759 = false;
                }

                const bool v760 = (v759 == true);
                float v761;
                float v762;
                if (v760)
                {
                    v761 = v750;
                    v762 = v751;
                }
                else
                {
                    v761 = v752;
                    v762 = v753;
                }

                v763 = v761;
                v764 = v762;
            }

            const bool v765 = (input.m_live.m_settings.m_arps.m_value.m_input[5].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v768;
            if (v765)
            {
                v768 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v766 = (static_cast<std::int64_t>(8LL) < input.m_live.m_settings.m_arps.m_value.m_input[5].m_rhythmLength);
                std::int64_t v767;
                if (v766)
                {
                    v767 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v767 = input.m_live.m_settings.m_arps.m_value.m_input[5].m_rhythmLength;
                }

                v768 = v767;
            }

            const size_t v769 = static_cast<size_t>(v768);
            unsigned char v770{};
            for (std::size_t v771 = 0; v771 < 8; ++v771)
            {
                v770 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_arps.m_value.m_input[5].m_rhythm[v771]) << v771);
            }

            const double v772 = static_cast<double>(v157);
            const double v773 = static_cast<double>(v158);
            const double v774 = static_cast<double>(v159);
            const double v775 = static_cast<double>(v763);
            const double v776 = static_cast<double>(v764);
            const size_t v777 = (static_cast<size_t>(6) / static_cast<size_t>(3));
            const bool v778 = (v777 == 0);
            bool v779;
            if (v778)
            {
                v779 = true;
            }
            else
            {
                v779 = false;
            }

            const bool v780 = (v779 == true);
            float v789;
            float v790;
            float v791;
            float v792;
            float v793;
            if (v780)
            {
                v789 = v498;
                v790 = v500;
                v791 = v501;
                v792 = v503;
                v793 = v504;
            }
            else
            {
                const bool v781 = (v777 == 1);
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
                float v784;
                float v785;
                float v786;
                float v787;
                float v788;
                if (v783)
                {
                    v784 = v514;
                    v785 = v516;
                    v786 = v517;
                    v787 = v519;
                    v788 = v520;
                }
                else
                {
                    v784 = v530;
                    v785 = v532;
                    v786 = v533;
                    v787 = v535;
                    v788 = v536;
                }

                v789 = v784;
                v790 = v785;
                v791 = v786;
                v792 = v787;
                v793 = v788;
            }

            const size_t v794 = (static_cast<size_t>(6) % static_cast<size_t>(3));
            const bool v795 = (v794 == 0);
            bool v796;
            if (v795)
            {
                v796 = true;
            }
            else
            {
                v796 = false;
            }

            const bool v797 = (v796 == true);
            float v803;
            float v804;
            if (v797)
            {
                v803 = 0.0f;
                v804 = v789;
            }
            else
            {
                const bool v798 = (v794 == 1);
                bool v799;
                if (v798)
                {
                    v799 = true;
                }
                else
                {
                    v799 = false;
                }

                const bool v800 = (v799 == true);
                float v801;
                float v802;
                if (v800)
                {
                    v801 = v790;
                    v802 = v791;
                }
                else
                {
                    v801 = v792;
                    v802 = v793;
                }

                v803 = v801;
                v804 = v802;
            }

            const bool v805 = (input.m_live.m_settings.m_arps.m_value.m_input[6].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v808;
            if (v805)
            {
                v808 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v806 = (static_cast<std::int64_t>(8LL) < input.m_live.m_settings.m_arps.m_value.m_input[6].m_rhythmLength);
                std::int64_t v807;
                if (v806)
                {
                    v807 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v807 = input.m_live.m_settings.m_arps.m_value.m_input[6].m_rhythmLength;
                }

                v808 = v807;
            }

            const size_t v809 = static_cast<size_t>(v808);
            unsigned char v810{};
            for (std::size_t v811 = 0; v811 < 8; ++v811)
            {
                v810 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_arps.m_value.m_input[6].m_rhythm[v811]) << v811);
            }

            const double v812 = static_cast<double>(v162);
            const double v813 = static_cast<double>(v163);
            const double v814 = static_cast<double>(v164);
            const double v815 = static_cast<double>(v803);
            const double v816 = static_cast<double>(v804);
            const size_t v817 = (static_cast<size_t>(7) / static_cast<size_t>(3));
            const bool v818 = (v817 == 0);
            bool v819;
            if (v818)
            {
                v819 = true;
            }
            else
            {
                v819 = false;
            }

            const bool v820 = (v819 == true);
            float v829;
            float v830;
            float v831;
            float v832;
            float v833;
            if (v820)
            {
                v829 = v498;
                v830 = v500;
                v831 = v501;
                v832 = v503;
                v833 = v504;
            }
            else
            {
                const bool v821 = (v817 == 1);
                bool v822;
                if (v821)
                {
                    v822 = true;
                }
                else
                {
                    v822 = false;
                }

                const bool v823 = (v822 == true);
                float v824;
                float v825;
                float v826;
                float v827;
                float v828;
                if (v823)
                {
                    v824 = v514;
                    v825 = v516;
                    v826 = v517;
                    v827 = v519;
                    v828 = v520;
                }
                else
                {
                    v824 = v530;
                    v825 = v532;
                    v826 = v533;
                    v827 = v535;
                    v828 = v536;
                }

                v829 = v824;
                v830 = v825;
                v831 = v826;
                v832 = v827;
                v833 = v828;
            }

            const size_t v834 = (static_cast<size_t>(7) % static_cast<size_t>(3));
            const bool v835 = (v834 == 0);
            bool v836;
            if (v835)
            {
                v836 = true;
            }
            else
            {
                v836 = false;
            }

            const bool v837 = (v836 == true);
            float v843;
            float v844;
            if (v837)
            {
                v843 = 0.0f;
                v844 = v829;
            }
            else
            {
                const bool v838 = (v834 == 1);
                bool v839;
                if (v838)
                {
                    v839 = true;
                }
                else
                {
                    v839 = false;
                }

                const bool v840 = (v839 == true);
                float v841;
                float v842;
                if (v840)
                {
                    v841 = v830;
                    v842 = v831;
                }
                else
                {
                    v841 = v832;
                    v842 = v833;
                }

                v843 = v841;
                v844 = v842;
            }

            const bool v845 = (input.m_live.m_settings.m_arps.m_value.m_input[7].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v848;
            if (v845)
            {
                v848 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v846 = (static_cast<std::int64_t>(8LL) < input.m_live.m_settings.m_arps.m_value.m_input[7].m_rhythmLength);
                std::int64_t v847;
                if (v846)
                {
                    v847 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v847 = input.m_live.m_settings.m_arps.m_value.m_input[7].m_rhythmLength;
                }

                v848 = v847;
            }

            const size_t v849 = static_cast<size_t>(v848);
            unsigned char v850{};
            for (std::size_t v851 = 0; v851 < 8; ++v851)
            {
                v850 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_arps.m_value.m_input[7].m_rhythm[v851]) << v851);
            }

            const double v852 = static_cast<double>(v167);
            const double v853 = static_cast<double>(v168);
            const double v854 = static_cast<double>(v169);
            const double v855 = static_cast<double>(v843);
            const double v856 = static_cast<double>(v844);
            const size_t v857 = (static_cast<size_t>(8) / static_cast<size_t>(3));
            const bool v858 = (v857 == 0);
            bool v859;
            if (v858)
            {
                v859 = true;
            }
            else
            {
                v859 = false;
            }

            const bool v860 = (v859 == true);
            float v869;
            float v870;
            float v871;
            float v872;
            float v873;
            if (v860)
            {
                v869 = v498;
                v870 = v500;
                v871 = v501;
                v872 = v503;
                v873 = v504;
            }
            else
            {
                const bool v861 = (v857 == 1);
                bool v862;
                if (v861)
                {
                    v862 = true;
                }
                else
                {
                    v862 = false;
                }

                const bool v863 = (v862 == true);
                float v864;
                float v865;
                float v866;
                float v867;
                float v868;
                if (v863)
                {
                    v864 = v514;
                    v865 = v516;
                    v866 = v517;
                    v867 = v519;
                    v868 = v520;
                }
                else
                {
                    v864 = v530;
                    v865 = v532;
                    v866 = v533;
                    v867 = v535;
                    v868 = v536;
                }

                v869 = v864;
                v870 = v865;
                v871 = v866;
                v872 = v867;
                v873 = v868;
            }

            const size_t v874 = (static_cast<size_t>(8) % static_cast<size_t>(3));
            const bool v875 = (v874 == 0);
            bool v876;
            if (v875)
            {
                v876 = true;
            }
            else
            {
                v876 = false;
            }

            const bool v877 = (v876 == true);
            float v883;
            float v884;
            if (v877)
            {
                v883 = 0.0f;
                v884 = v869;
            }
            else
            {
                const bool v878 = (v874 == 1);
                bool v879;
                if (v878)
                {
                    v879 = true;
                }
                else
                {
                    v879 = false;
                }

                const bool v880 = (v879 == true);
                float v881;
                float v882;
                if (v880)
                {
                    v881 = v870;
                    v882 = v871;
                }
                else
                {
                    v881 = v872;
                    v882 = v873;
                }

                v883 = v881;
                v884 = v882;
            }

            const bool v885 = (input.m_live.m_settings.m_arps.m_value.m_input[8].m_rhythmLength < static_cast<std::int64_t>(1LL));
            std::int64_t v888;
            if (v885)
            {
                v888 = static_cast<std::int64_t>(1LL);
            }
            else
            {
                const bool v886 = (static_cast<std::int64_t>(8LL) < input.m_live.m_settings.m_arps.m_value.m_input[8].m_rhythmLength);
                std::int64_t v887;
                if (v886)
                {
                    v887 = static_cast<std::int64_t>(8LL);
                }
                else
                {
                    v887 = input.m_live.m_settings.m_arps.m_value.m_input[8].m_rhythmLength;
                }

                v888 = v887;
            }

            const size_t v889 = static_cast<size_t>(v888);
            unsigned char v890{};
            for (std::size_t v891 = 0; v891 < 8; ++v891)
            {
                v890 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_arps.m_value.m_input[8].m_rhythm[v891]) << v891);
            }

            const double v892 = static_cast<double>(v172);
            const double v893 = static_cast<double>(v173);
            const double v894 = static_cast<double>(v174);
            const double v895 = static_cast<double>(v883);
            const double v896 = static_cast<double>(v884);
            const bool v897 = (static_cast<std::int64_t>(0LL) <= input.m_live.m_settings.m_arps.m_value.m_clockSelect[0]);
            bool v898;
            if (v897)
            {
                v898 = true;
            }
            else
            {
                v898 = false;
            }

            bool v904;
            size_t v905;
            if (v898)
            {
                const bool v899 = (input.m_live.m_settings.m_arps.m_value.m_clockSelect[0] < static_cast<std::int64_t>(6LL));
                bool v900;
                if (v899)
                {
                    v900 = true;
                }
                else
                {
                    v900 = false;
                }

                bool v902;
                size_t v903;
                if (v900)
                {
                    const size_t v901 = static_cast<size_t>(input.m_live.m_settings.m_arps.m_value.m_clockSelect[0]);
                    v902 = true;
                    v903 = v901;
                }
                else
                {
                    v902 = false;
                    v903 = size_t{};
                }

                v904 = v902;
                v905 = v903;
            }
            else
            {
                v904 = false;
                v905 = size_t{};
            }

            const bool v906 = (static_cast<std::int64_t>(0LL) <= input.m_live.m_settings.m_arps.m_value.m_clockSelect[1]);
            bool v907;
            if (v906)
            {
                v907 = true;
            }
            else
            {
                v907 = false;
            }

            bool v913;
            size_t v914;
            if (v907)
            {
                const bool v908 = (input.m_live.m_settings.m_arps.m_value.m_clockSelect[1] < static_cast<std::int64_t>(6LL));
                bool v909;
                if (v908)
                {
                    v909 = true;
                }
                else
                {
                    v909 = false;
                }

                bool v911;
                size_t v912;
                if (v909)
                {
                    const size_t v910 = static_cast<size_t>(input.m_live.m_settings.m_arps.m_value.m_clockSelect[1]);
                    v911 = true;
                    v912 = v910;
                }
                else
                {
                    v911 = false;
                    v912 = size_t{};
                }

                v913 = v911;
                v914 = v912;
            }
            else
            {
                v913 = false;
                v914 = size_t{};
            }

            const bool v915 = (static_cast<std::int64_t>(0LL) <= input.m_live.m_settings.m_arps.m_value.m_clockSelect[2]);
            bool v916;
            if (v915)
            {
                v916 = true;
            }
            else
            {
                v916 = false;
            }

            bool v922;
            size_t v923;
            if (v916)
            {
                const bool v917 = (input.m_live.m_settings.m_arps.m_value.m_clockSelect[2] < static_cast<std::int64_t>(6LL));
                bool v918;
                if (v917)
                {
                    v918 = true;
                }
                else
                {
                    v918 = false;
                }

                bool v920;
                size_t v921;
                if (v918)
                {
                    const size_t v919 = static_cast<size_t>(input.m_live.m_settings.m_arps.m_value.m_clockSelect[2]);
                    v920 = true;
                    v921 = v919;
                }
                else
                {
                    v920 = false;
                    v921 = size_t{};
                }

                v922 = v920;
                v923 = v921;
            }
            else
            {
                v922 = false;
                v923 = size_t{};
            }

            const bool v924 = (static_cast<std::int64_t>(0LL) <= input.m_live.m_settings.m_arps.m_value.m_resetSelect[0]);
            bool v925;
            if (v924)
            {
                v925 = true;
            }
            else
            {
                v925 = false;
            }

            bool v931;
            size_t v932;
            if (v925)
            {
                const bool v926 = (input.m_live.m_settings.m_arps.m_value.m_resetSelect[0] < static_cast<std::int64_t>(6LL));
                bool v927;
                if (v926)
                {
                    v927 = true;
                }
                else
                {
                    v927 = false;
                }

                bool v929;
                size_t v930;
                if (v927)
                {
                    const size_t v928 = static_cast<size_t>(input.m_live.m_settings.m_arps.m_value.m_resetSelect[0]);
                    v929 = true;
                    v930 = v928;
                }
                else
                {
                    v929 = false;
                    v930 = size_t{};
                }

                v931 = v929;
                v932 = v930;
            }
            else
            {
                v931 = false;
                v932 = size_t{};
            }

            const bool v933 = (static_cast<std::int64_t>(0LL) <= input.m_live.m_settings.m_arps.m_value.m_resetSelect[1]);
            bool v934;
            if (v933)
            {
                v934 = true;
            }
            else
            {
                v934 = false;
            }

            bool v940;
            size_t v941;
            if (v934)
            {
                const bool v935 = (input.m_live.m_settings.m_arps.m_value.m_resetSelect[1] < static_cast<std::int64_t>(6LL));
                bool v936;
                if (v935)
                {
                    v936 = true;
                }
                else
                {
                    v936 = false;
                }

                bool v938;
                size_t v939;
                if (v936)
                {
                    const size_t v937 = static_cast<size_t>(input.m_live.m_settings.m_arps.m_value.m_resetSelect[1]);
                    v938 = true;
                    v939 = v937;
                }
                else
                {
                    v938 = false;
                    v939 = size_t{};
                }

                v940 = v938;
                v941 = v939;
            }
            else
            {
                v940 = false;
                v941 = size_t{};
            }

            const bool v942 = (static_cast<std::int64_t>(0LL) <= input.m_live.m_settings.m_arps.m_value.m_resetSelect[2]);
            bool v943;
            if (v942)
            {
                v943 = true;
            }
            else
            {
                v943 = false;
            }

            bool v949;
            size_t v950;
            if (v943)
            {
                const bool v944 = (input.m_live.m_settings.m_arps.m_value.m_resetSelect[2] < static_cast<std::int64_t>(6LL));
                bool v945;
                if (v944)
                {
                    v945 = true;
                }
                else
                {
                    v945 = false;
                }

                bool v947;
                size_t v948;
                if (v945)
                {
                    const size_t v946 = static_cast<size_t>(input.m_live.m_settings.m_arps.m_value.m_resetSelect[2]);
                    v947 = true;
                    v948 = v946;
                }
                else
                {
                    v947 = false;
                    v948 = size_t{};
                }

                v949 = v947;
                v950 = v948;
            }
            else
            {
                v949 = false;
                v950 = size_t{};
            }

            unsigned char v951{};
            for (std::size_t v952 = 0; v952 < 3; ++v952)
            {
                v951 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_routing.m_value.m_trigOnPitchChanged[v952]) << v952);
            }

            unsigned char v953{};
            for (std::size_t v954 = 0; v954 < 3; ++v954)
            {
                v953 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_routing.m_value.m_trigOnSubTrigger[v954]) << v954);
            }

            unsigned short v955{};
            for (std::size_t v956 = 0; v956 < 9; ++v956)
            {
                v955 |= static_cast<unsigned short>(static_cast<unsigned long long>(input.m_live.m_settings.m_routing.m_value.m_mute[v956]) << v956);
            }

            const size_t v957 = (static_cast<size_t>(0) * static_cast<size_t>(3));
            const std::int64_t v958 = static_cast<std::int64_t>(v957);
            const std::int64_t v959 = (static_cast<std::int64_t>(input.m_live.m_settings.m_routing.m_value.m_unisonMaster[0]) - static_cast<std::int64_t>(v958));
            const bool v960 = (static_cast<std::int64_t>(0LL) <= v959);
            bool v961;
            if (v960)
            {
                v961 = true;
            }
            else
            {
                v961 = false;
            }

            bool v967;
            size_t v968;
            if (v961)
            {
                const bool v962 = (v959 < static_cast<std::int64_t>(3LL));
                bool v963;
                if (v962)
                {
                    v963 = true;
                }
                else
                {
                    v963 = false;
                }

                bool v965;
                size_t v966;
                if (v963)
                {
                    const size_t v964 = static_cast<size_t>(v959);
                    v965 = true;
                    v966 = v964;
                }
                else
                {
                    v965 = false;
                    v966 = size_t{};
                }

                v967 = v965;
                v968 = v966;
            }
            else
            {
                v967 = false;
                v968 = size_t{};
            }

            const size_t v969 = (static_cast<size_t>(1) * static_cast<size_t>(3));
            const std::int64_t v970 = static_cast<std::int64_t>(v969);
            const std::int64_t v971 = (static_cast<std::int64_t>(input.m_live.m_settings.m_routing.m_value.m_unisonMaster[1]) - static_cast<std::int64_t>(v970));
            const bool v972 = (static_cast<std::int64_t>(0LL) <= v971);
            bool v973;
            if (v972)
            {
                v973 = true;
            }
            else
            {
                v973 = false;
            }

            bool v979;
            size_t v980;
            if (v973)
            {
                const bool v974 = (v971 < static_cast<std::int64_t>(3LL));
                bool v975;
                if (v974)
                {
                    v975 = true;
                }
                else
                {
                    v975 = false;
                }

                bool v977;
                size_t v978;
                if (v975)
                {
                    const size_t v976 = static_cast<size_t>(v971);
                    v977 = true;
                    v978 = v976;
                }
                else
                {
                    v977 = false;
                    v978 = size_t{};
                }

                v979 = v977;
                v980 = v978;
            }
            else
            {
                v979 = false;
                v980 = size_t{};
            }

            const size_t v981 = (static_cast<size_t>(2) * static_cast<size_t>(3));
            const std::int64_t v982 = static_cast<std::int64_t>(v981);
            const std::int64_t v983 = (static_cast<std::int64_t>(input.m_live.m_settings.m_routing.m_value.m_unisonMaster[2]) - static_cast<std::int64_t>(v982));
            const bool v984 = (static_cast<std::int64_t>(0LL) <= v983);
            bool v985;
            if (v984)
            {
                v985 = true;
            }
            else
            {
                v985 = false;
            }

            bool v991;
            size_t v992;
            if (v985)
            {
                const bool v986 = (v983 < static_cast<std::int64_t>(3LL));
                bool v987;
                if (v986)
                {
                    v987 = true;
                }
                else
                {
                    v987 = false;
                }

                bool v989;
                size_t v990;
                if (v987)
                {
                    const size_t v988 = static_cast<size_t>(v983);
                    v989 = true;
                    v990 = v988;
                }
                else
                {
                    v989 = false;
                    v990 = size_t{};
                }

                v991 = v989;
                v992 = v990;
            }
            else
            {
                v991 = false;
                v992 = size_t{};
            }

            unsigned char v993{};
            for (std::size_t v994 = 0; v994 < 3; ++v994)
            {
                v993 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_routing.m_value.m_interrupt[0][v994]) << v994);
            }

            unsigned char v995{};
            for (std::size_t v996 = 0; v996 < 3; ++v996)
            {
                v995 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_routing.m_value.m_interrupt[1][v996]) << v996);
            }

            unsigned char v997{};
            for (std::size_t v998 = 0; v998 < 3; ++v998)
            {
                v997 |= static_cast<unsigned char>(static_cast<unsigned long long>(input.m_live.m_settings.m_routing.m_value.m_interrupt[2][v998]) << v998);
            }

            const size_t v999 = (static_cast<size_t>(0) / static_cast<size_t>(3));
            const size_t v1000 = (static_cast<size_t>(0) % static_cast<size_t>(3));
            const size_t v1001 = static_cast<size_t>(input.m_live.m_settings.m_octaves.m_value.m_spread[v999]);
            const size_t v1002 = (static_cast<size_t>(v1001) + static_cast<size_t>(v1000));
            const bool v1003 = (v1001 == 3);
            bool v1004;
            if (v1003)
            {
                v1004 = true;
            }
            else
            {
                v1004 = false;
            }

            const bool v1005 = (v1004 == true);
            size_t v1007;
            if (v1005)
            {
                v1007 = v1000;
            }
            else
            {
                const size_t v1006 = (static_cast<size_t>(v1002) / static_cast<size_t>(3));
                v1007 = v1006;
            }

            const std::int64_t v1008 = static_cast<std::int64_t>(v1007);
            const size_t v1009 = (static_cast<size_t>(0) / static_cast<size_t>(3));
            const std::int64_t v1010 = (static_cast<std::int64_t>(input.m_live.m_settings.m_octaves.m_value.m_octave[v1009]) + static_cast<std::int64_t>(v1008));
            const size_t v1011 = (static_cast<size_t>(1) / static_cast<size_t>(3));
            const size_t v1012 = (static_cast<size_t>(1) % static_cast<size_t>(3));
            const size_t v1013 = static_cast<size_t>(input.m_live.m_settings.m_octaves.m_value.m_spread[v1011]);
            const size_t v1014 = (static_cast<size_t>(v1013) + static_cast<size_t>(v1012));
            const bool v1015 = (v1013 == 3);
            bool v1016;
            if (v1015)
            {
                v1016 = true;
            }
            else
            {
                v1016 = false;
            }

            const bool v1017 = (v1016 == true);
            size_t v1019;
            if (v1017)
            {
                v1019 = v1012;
            }
            else
            {
                const size_t v1018 = (static_cast<size_t>(v1014) / static_cast<size_t>(3));
                v1019 = v1018;
            }

            const std::int64_t v1020 = static_cast<std::int64_t>(v1019);
            const size_t v1021 = (static_cast<size_t>(1) / static_cast<size_t>(3));
            const std::int64_t v1022 = (static_cast<std::int64_t>(input.m_live.m_settings.m_octaves.m_value.m_octave[v1021]) + static_cast<std::int64_t>(v1020));
            const size_t v1023 = (static_cast<size_t>(2) / static_cast<size_t>(3));
            const size_t v1024 = (static_cast<size_t>(2) % static_cast<size_t>(3));
            const size_t v1025 = static_cast<size_t>(input.m_live.m_settings.m_octaves.m_value.m_spread[v1023]);
            const size_t v1026 = (static_cast<size_t>(v1025) + static_cast<size_t>(v1024));
            const bool v1027 = (v1025 == 3);
            bool v1028;
            if (v1027)
            {
                v1028 = true;
            }
            else
            {
                v1028 = false;
            }

            const bool v1029 = (v1028 == true);
            size_t v1031;
            if (v1029)
            {
                v1031 = v1024;
            }
            else
            {
                const size_t v1030 = (static_cast<size_t>(v1026) / static_cast<size_t>(3));
                v1031 = v1030;
            }

            const std::int64_t v1032 = static_cast<std::int64_t>(v1031);
            const size_t v1033 = (static_cast<size_t>(2) / static_cast<size_t>(3));
            const std::int64_t v1034 = (static_cast<std::int64_t>(input.m_live.m_settings.m_octaves.m_value.m_octave[v1033]) + static_cast<std::int64_t>(v1032));
            const size_t v1035 = (static_cast<size_t>(3) / static_cast<size_t>(3));
            const size_t v1036 = (static_cast<size_t>(3) % static_cast<size_t>(3));
            const size_t v1037 = static_cast<size_t>(input.m_live.m_settings.m_octaves.m_value.m_spread[v1035]);
            const size_t v1038 = (static_cast<size_t>(v1037) + static_cast<size_t>(v1036));
            const bool v1039 = (v1037 == 3);
            bool v1040;
            if (v1039)
            {
                v1040 = true;
            }
            else
            {
                v1040 = false;
            }

            const bool v1041 = (v1040 == true);
            size_t v1043;
            if (v1041)
            {
                v1043 = v1036;
            }
            else
            {
                const size_t v1042 = (static_cast<size_t>(v1038) / static_cast<size_t>(3));
                v1043 = v1042;
            }

            const std::int64_t v1044 = static_cast<std::int64_t>(v1043);
            const size_t v1045 = (static_cast<size_t>(3) / static_cast<size_t>(3));
            const std::int64_t v1046 = (static_cast<std::int64_t>(input.m_live.m_settings.m_octaves.m_value.m_octave[v1045]) + static_cast<std::int64_t>(v1044));
            const size_t v1047 = (static_cast<size_t>(4) / static_cast<size_t>(3));
            const size_t v1048 = (static_cast<size_t>(4) % static_cast<size_t>(3));
            const size_t v1049 = static_cast<size_t>(input.m_live.m_settings.m_octaves.m_value.m_spread[v1047]);
            const size_t v1050 = (static_cast<size_t>(v1049) + static_cast<size_t>(v1048));
            const bool v1051 = (v1049 == 3);
            bool v1052;
            if (v1051)
            {
                v1052 = true;
            }
            else
            {
                v1052 = false;
            }

            const bool v1053 = (v1052 == true);
            size_t v1055;
            if (v1053)
            {
                v1055 = v1048;
            }
            else
            {
                const size_t v1054 = (static_cast<size_t>(v1050) / static_cast<size_t>(3));
                v1055 = v1054;
            }

            const std::int64_t v1056 = static_cast<std::int64_t>(v1055);
            const size_t v1057 = (static_cast<size_t>(4) / static_cast<size_t>(3));
            const std::int64_t v1058 = (static_cast<std::int64_t>(input.m_live.m_settings.m_octaves.m_value.m_octave[v1057]) + static_cast<std::int64_t>(v1056));
            const size_t v1059 = (static_cast<size_t>(5) / static_cast<size_t>(3));
            const size_t v1060 = (static_cast<size_t>(5) % static_cast<size_t>(3));
            const size_t v1061 = static_cast<size_t>(input.m_live.m_settings.m_octaves.m_value.m_spread[v1059]);
            const size_t v1062 = (static_cast<size_t>(v1061) + static_cast<size_t>(v1060));
            const bool v1063 = (v1061 == 3);
            bool v1064;
            if (v1063)
            {
                v1064 = true;
            }
            else
            {
                v1064 = false;
            }

            const bool v1065 = (v1064 == true);
            size_t v1067;
            if (v1065)
            {
                v1067 = v1060;
            }
            else
            {
                const size_t v1066 = (static_cast<size_t>(v1062) / static_cast<size_t>(3));
                v1067 = v1066;
            }

            const std::int64_t v1068 = static_cast<std::int64_t>(v1067);
            const size_t v1069 = (static_cast<size_t>(5) / static_cast<size_t>(3));
            const std::int64_t v1070 = (static_cast<std::int64_t>(input.m_live.m_settings.m_octaves.m_value.m_octave[v1069]) + static_cast<std::int64_t>(v1068));
            const size_t v1071 = (static_cast<size_t>(6) / static_cast<size_t>(3));
            const size_t v1072 = (static_cast<size_t>(6) % static_cast<size_t>(3));
            const size_t v1073 = static_cast<size_t>(input.m_live.m_settings.m_octaves.m_value.m_spread[v1071]);
            const size_t v1074 = (static_cast<size_t>(v1073) + static_cast<size_t>(v1072));
            const bool v1075 = (v1073 == 3);
            bool v1076;
            if (v1075)
            {
                v1076 = true;
            }
            else
            {
                v1076 = false;
            }

            const bool v1077 = (v1076 == true);
            size_t v1079;
            if (v1077)
            {
                v1079 = v1072;
            }
            else
            {
                const size_t v1078 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                v1079 = v1078;
            }

            const std::int64_t v1080 = static_cast<std::int64_t>(v1079);
            const size_t v1081 = (static_cast<size_t>(6) / static_cast<size_t>(3));
            const std::int64_t v1082 = (static_cast<std::int64_t>(input.m_live.m_settings.m_octaves.m_value.m_octave[v1081]) + static_cast<std::int64_t>(v1080));
            const size_t v1083 = (static_cast<size_t>(7) / static_cast<size_t>(3));
            const size_t v1084 = (static_cast<size_t>(7) % static_cast<size_t>(3));
            const size_t v1085 = static_cast<size_t>(input.m_live.m_settings.m_octaves.m_value.m_spread[v1083]);
            const size_t v1086 = (static_cast<size_t>(v1085) + static_cast<size_t>(v1084));
            const bool v1087 = (v1085 == 3);
            bool v1088;
            if (v1087)
            {
                v1088 = true;
            }
            else
            {
                v1088 = false;
            }

            const bool v1089 = (v1088 == true);
            size_t v1091;
            if (v1089)
            {
                v1091 = v1084;
            }
            else
            {
                const size_t v1090 = (static_cast<size_t>(v1086) / static_cast<size_t>(3));
                v1091 = v1090;
            }

            const std::int64_t v1092 = static_cast<std::int64_t>(v1091);
            const size_t v1093 = (static_cast<size_t>(7) / static_cast<size_t>(3));
            const std::int64_t v1094 = (static_cast<std::int64_t>(input.m_live.m_settings.m_octaves.m_value.m_octave[v1093]) + static_cast<std::int64_t>(v1092));
            const size_t v1095 = (static_cast<size_t>(8) / static_cast<size_t>(3));
            const size_t v1096 = (static_cast<size_t>(8) % static_cast<size_t>(3));
            const size_t v1097 = static_cast<size_t>(input.m_live.m_settings.m_octaves.m_value.m_spread[v1095]);
            const size_t v1098 = (static_cast<size_t>(v1097) + static_cast<size_t>(v1096));
            const bool v1099 = (v1097 == 3);
            bool v1100;
            if (v1099)
            {
                v1100 = true;
            }
            else
            {
                v1100 = false;
            }

            const bool v1101 = (v1100 == true);
            size_t v1103;
            if (v1101)
            {
                v1103 = v1096;
            }
            else
            {
                const size_t v1102 = (static_cast<size_t>(v1098) / static_cast<size_t>(3));
                v1103 = v1102;
            }

            const std::int64_t v1104 = static_cast<std::int64_t>(v1103);
            const size_t v1105 = (static_cast<size_t>(8) / static_cast<size_t>(3));
            const std::int64_t v1106 = (static_cast<std::int64_t>(input.m_live.m_settings.m_octaves.m_value.m_octave[v1105]) + static_cast<std::int64_t>(v1104));
            NonagonSequencerStep::Input v1107;
            v1107.m_clock.m_sample.m_unmodulatedPhase = v379;
            v1107.m_clock.m_sample.m_modulatedPhase = v380;
            v1107.m_clock.m_sample.m_modulatedPhaseIncrement = v381;
            v1107.m_clock.m_sample.m_turnaroundPhase.m_present = v382;
            v1107.m_clock.m_sample.m_turnaroundPhase.m_value = v383;
            v1107.m_clock.m_sample.m_unmodulatedGlobalTickPosition = v384;
            v1107.m_clock.m_sample.m_modulatedGlobalTickPosition = v385;
            v1107.m_clock.m_sample.m_previousModulatedGlobalTickPosition = v386;
            v1107.m_clock.m_sample.m_loops = v387;
            v1107.m_clock.m_sample.m_running = v388;
            v1107.m_clock.m_sample.m_anyChange = v389;
            v1107.m_clock.m_sample.m_started = v390;
            v1107.m_clock.m_sample.m_rebased = v391;
            v1107.m_clock.m_nominalIncrement = v378.m_nominalIncrement;
            v1107.m_settings.m_matrix.m_operations[0].m_inputs[0] = v401;
            v1107.m_settings.m_matrix.m_operations[0].m_inputs[1] = v402;
            v1107.m_settings.m_matrix.m_operations[0].m_inputs[2] = v403;
            v1107.m_settings.m_matrix.m_operations[0].m_inputs[3] = v404;
            v1107.m_settings.m_matrix.m_operations[0].m_inputs[4] = v405;
            v1107.m_settings.m_matrix.m_operations[0].m_inputs[5] = v406;
            v1107.m_settings.m_matrix.m_operations[0].m_rhs = v407;
            v1107.m_settings.m_matrix.m_operations[0].m_target = v400;
            v1107.m_settings.m_matrix.m_operations[1].m_inputs[0] = v411;
            v1107.m_settings.m_matrix.m_operations[1].m_inputs[1] = v412;
            v1107.m_settings.m_matrix.m_operations[1].m_inputs[2] = v413;
            v1107.m_settings.m_matrix.m_operations[1].m_inputs[3] = v414;
            v1107.m_settings.m_matrix.m_operations[1].m_inputs[4] = v415;
            v1107.m_settings.m_matrix.m_operations[1].m_inputs[5] = v416;
            v1107.m_settings.m_matrix.m_operations[1].m_rhs = v417;
            v1107.m_settings.m_matrix.m_operations[1].m_target = v410;
            v1107.m_settings.m_matrix.m_operations[2].m_inputs[0] = v421;
            v1107.m_settings.m_matrix.m_operations[2].m_inputs[1] = v422;
            v1107.m_settings.m_matrix.m_operations[2].m_inputs[2] = v423;
            v1107.m_settings.m_matrix.m_operations[2].m_inputs[3] = v424;
            v1107.m_settings.m_matrix.m_operations[2].m_inputs[4] = v425;
            v1107.m_settings.m_matrix.m_operations[2].m_inputs[5] = v426;
            v1107.m_settings.m_matrix.m_operations[2].m_rhs = v427;
            v1107.m_settings.m_matrix.m_operations[2].m_target = v420;
            v1107.m_settings.m_matrix.m_operations[3].m_inputs[0] = v431;
            v1107.m_settings.m_matrix.m_operations[3].m_inputs[1] = v432;
            v1107.m_settings.m_matrix.m_operations[3].m_inputs[2] = v433;
            v1107.m_settings.m_matrix.m_operations[3].m_inputs[3] = v434;
            v1107.m_settings.m_matrix.m_operations[3].m_inputs[4] = v435;
            v1107.m_settings.m_matrix.m_operations[3].m_inputs[5] = v436;
            v1107.m_settings.m_matrix.m_operations[3].m_rhs = v437;
            v1107.m_settings.m_matrix.m_operations[3].m_target = v430;
            v1107.m_settings.m_matrix.m_operations[4].m_inputs[0] = v441;
            v1107.m_settings.m_matrix.m_operations[4].m_inputs[1] = v442;
            v1107.m_settings.m_matrix.m_operations[4].m_inputs[2] = v443;
            v1107.m_settings.m_matrix.m_operations[4].m_inputs[3] = v444;
            v1107.m_settings.m_matrix.m_operations[4].m_inputs[4] = v445;
            v1107.m_settings.m_matrix.m_operations[4].m_inputs[5] = v446;
            v1107.m_settings.m_matrix.m_operations[4].m_rhs = v447;
            v1107.m_settings.m_matrix.m_operations[4].m_target = v440;
            v1107.m_settings.m_matrix.m_operations[5].m_inputs[0] = v451;
            v1107.m_settings.m_matrix.m_operations[5].m_inputs[1] = v452;
            v1107.m_settings.m_matrix.m_operations[5].m_inputs[2] = v453;
            v1107.m_settings.m_matrix.m_operations[5].m_inputs[3] = v454;
            v1107.m_settings.m_matrix.m_operations[5].m_inputs[4] = v455;
            v1107.m_settings.m_matrix.m_operations[5].m_inputs[5] = v456;
            v1107.m_settings.m_matrix.m_operations[5].m_rhs = v457;
            v1107.m_settings.m_matrix.m_operations[5].m_target = v450;
            v1107.m_settings.m_matrix.m_intervals[0] = v459;
            v1107.m_settings.m_matrix.m_intervals[1] = v460;
            v1107.m_settings.m_matrix.m_intervals[2] = v461;
            v1107.m_settings.m_matrix.m_laneChooser[0].m_lens = v468;
            v1107.m_settings.m_matrix.m_laneChooser[0].m_baseStrategy = v469;
            v1107.m_settings.m_matrix.m_laneChooser[0].m_strategy = v470;
            v1107.m_settings.m_matrix.m_laneChooser[1].m_lens = v477;
            v1107.m_settings.m_matrix.m_laneChooser[1].m_baseStrategy = v478;
            v1107.m_settings.m_matrix.m_laneChooser[1].m_strategy = v479;
            v1107.m_settings.m_matrix.m_laneChooser[2].m_lens = v486;
            v1107.m_settings.m_matrix.m_laneChooser[2].m_baseStrategy = v487;
            v1107.m_settings.m_matrix.m_laneChooser[2].m_strategy = v488;
            v1107.m_settings.m_arp.m_settings[0].m_offset = v572;
            v1107.m_settings.m_arp.m_settings[0].m_interval = v573;
            v1107.m_settings.m_arp.m_settings[0].m_pageInterval = v574;
            v1107.m_settings.m_arp.m_settings[0].m_min = v575;
            v1107.m_settings.m_arp.m_settings[0].m_max = v576;
            v1107.m_settings.m_arp.m_settings[0].m_invert = input.m_live.m_settings.m_arps.m_value.m_invert[0];
            v1107.m_settings.m_arp.m_settings[0].m_retro = input.m_live.m_settings.m_arps.m_value.m_retro[0];
            v1107.m_settings.m_arp.m_settings[0].m_cycle = input.m_live.m_settings.m_arps.m_value.m_cycle[0];
            v1107.m_settings.m_arp.m_settings[0].m_rhythm.m_size = v569;
            v1107.m_settings.m_arp.m_settings[0].m_rhythm.m_gate = v570;
            v1107.m_settings.m_arp.m_settings[1].m_offset = v612;
            v1107.m_settings.m_arp.m_settings[1].m_interval = v613;
            v1107.m_settings.m_arp.m_settings[1].m_pageInterval = v614;
            v1107.m_settings.m_arp.m_settings[1].m_min = v615;
            v1107.m_settings.m_arp.m_settings[1].m_max = v616;
            v1107.m_settings.m_arp.m_settings[1].m_invert = input.m_live.m_settings.m_arps.m_value.m_invert[1];
            v1107.m_settings.m_arp.m_settings[1].m_retro = input.m_live.m_settings.m_arps.m_value.m_retro[1];
            v1107.m_settings.m_arp.m_settings[1].m_cycle = input.m_live.m_settings.m_arps.m_value.m_cycle[1];
            v1107.m_settings.m_arp.m_settings[1].m_rhythm.m_size = v609;
            v1107.m_settings.m_arp.m_settings[1].m_rhythm.m_gate = v610;
            v1107.m_settings.m_arp.m_settings[2].m_offset = v652;
            v1107.m_settings.m_arp.m_settings[2].m_interval = v653;
            v1107.m_settings.m_arp.m_settings[2].m_pageInterval = v654;
            v1107.m_settings.m_arp.m_settings[2].m_min = v655;
            v1107.m_settings.m_arp.m_settings[2].m_max = v656;
            v1107.m_settings.m_arp.m_settings[2].m_invert = input.m_live.m_settings.m_arps.m_value.m_invert[2];
            v1107.m_settings.m_arp.m_settings[2].m_retro = input.m_live.m_settings.m_arps.m_value.m_retro[2];
            v1107.m_settings.m_arp.m_settings[2].m_cycle = input.m_live.m_settings.m_arps.m_value.m_cycle[2];
            v1107.m_settings.m_arp.m_settings[2].m_rhythm.m_size = v649;
            v1107.m_settings.m_arp.m_settings[2].m_rhythm.m_gate = v650;
            v1107.m_settings.m_arp.m_settings[3].m_offset = v692;
            v1107.m_settings.m_arp.m_settings[3].m_interval = v693;
            v1107.m_settings.m_arp.m_settings[3].m_pageInterval = v694;
            v1107.m_settings.m_arp.m_settings[3].m_min = v695;
            v1107.m_settings.m_arp.m_settings[3].m_max = v696;
            v1107.m_settings.m_arp.m_settings[3].m_invert = input.m_live.m_settings.m_arps.m_value.m_invert[3];
            v1107.m_settings.m_arp.m_settings[3].m_retro = input.m_live.m_settings.m_arps.m_value.m_retro[3];
            v1107.m_settings.m_arp.m_settings[3].m_cycle = input.m_live.m_settings.m_arps.m_value.m_cycle[3];
            v1107.m_settings.m_arp.m_settings[3].m_rhythm.m_size = v689;
            v1107.m_settings.m_arp.m_settings[3].m_rhythm.m_gate = v690;
            v1107.m_settings.m_arp.m_settings[4].m_offset = v732;
            v1107.m_settings.m_arp.m_settings[4].m_interval = v733;
            v1107.m_settings.m_arp.m_settings[4].m_pageInterval = v734;
            v1107.m_settings.m_arp.m_settings[4].m_min = v735;
            v1107.m_settings.m_arp.m_settings[4].m_max = v736;
            v1107.m_settings.m_arp.m_settings[4].m_invert = input.m_live.m_settings.m_arps.m_value.m_invert[4];
            v1107.m_settings.m_arp.m_settings[4].m_retro = input.m_live.m_settings.m_arps.m_value.m_retro[4];
            v1107.m_settings.m_arp.m_settings[4].m_cycle = input.m_live.m_settings.m_arps.m_value.m_cycle[4];
            v1107.m_settings.m_arp.m_settings[4].m_rhythm.m_size = v729;
            v1107.m_settings.m_arp.m_settings[4].m_rhythm.m_gate = v730;
            v1107.m_settings.m_arp.m_settings[5].m_offset = v772;
            v1107.m_settings.m_arp.m_settings[5].m_interval = v773;
            v1107.m_settings.m_arp.m_settings[5].m_pageInterval = v774;
            v1107.m_settings.m_arp.m_settings[5].m_min = v775;
            v1107.m_settings.m_arp.m_settings[5].m_max = v776;
            v1107.m_settings.m_arp.m_settings[5].m_invert = input.m_live.m_settings.m_arps.m_value.m_invert[5];
            v1107.m_settings.m_arp.m_settings[5].m_retro = input.m_live.m_settings.m_arps.m_value.m_retro[5];
            v1107.m_settings.m_arp.m_settings[5].m_cycle = input.m_live.m_settings.m_arps.m_value.m_cycle[5];
            v1107.m_settings.m_arp.m_settings[5].m_rhythm.m_size = v769;
            v1107.m_settings.m_arp.m_settings[5].m_rhythm.m_gate = v770;
            v1107.m_settings.m_arp.m_settings[6].m_offset = v812;
            v1107.m_settings.m_arp.m_settings[6].m_interval = v813;
            v1107.m_settings.m_arp.m_settings[6].m_pageInterval = v814;
            v1107.m_settings.m_arp.m_settings[6].m_min = v815;
            v1107.m_settings.m_arp.m_settings[6].m_max = v816;
            v1107.m_settings.m_arp.m_settings[6].m_invert = input.m_live.m_settings.m_arps.m_value.m_invert[6];
            v1107.m_settings.m_arp.m_settings[6].m_retro = input.m_live.m_settings.m_arps.m_value.m_retro[6];
            v1107.m_settings.m_arp.m_settings[6].m_cycle = input.m_live.m_settings.m_arps.m_value.m_cycle[6];
            v1107.m_settings.m_arp.m_settings[6].m_rhythm.m_size = v809;
            v1107.m_settings.m_arp.m_settings[6].m_rhythm.m_gate = v810;
            v1107.m_settings.m_arp.m_settings[7].m_offset = v852;
            v1107.m_settings.m_arp.m_settings[7].m_interval = v853;
            v1107.m_settings.m_arp.m_settings[7].m_pageInterval = v854;
            v1107.m_settings.m_arp.m_settings[7].m_min = v855;
            v1107.m_settings.m_arp.m_settings[7].m_max = v856;
            v1107.m_settings.m_arp.m_settings[7].m_invert = input.m_live.m_settings.m_arps.m_value.m_invert[7];
            v1107.m_settings.m_arp.m_settings[7].m_retro = input.m_live.m_settings.m_arps.m_value.m_retro[7];
            v1107.m_settings.m_arp.m_settings[7].m_cycle = input.m_live.m_settings.m_arps.m_value.m_cycle[7];
            v1107.m_settings.m_arp.m_settings[7].m_rhythm.m_size = v849;
            v1107.m_settings.m_arp.m_settings[7].m_rhythm.m_gate = v850;
            v1107.m_settings.m_arp.m_settings[8].m_offset = v892;
            v1107.m_settings.m_arp.m_settings[8].m_interval = v893;
            v1107.m_settings.m_arp.m_settings[8].m_pageInterval = v894;
            v1107.m_settings.m_arp.m_settings[8].m_min = v895;
            v1107.m_settings.m_arp.m_settings[8].m_max = v896;
            v1107.m_settings.m_arp.m_settings[8].m_invert = input.m_live.m_settings.m_arps.m_value.m_invert[8];
            v1107.m_settings.m_arp.m_settings[8].m_retro = input.m_live.m_settings.m_arps.m_value.m_retro[8];
            v1107.m_settings.m_arp.m_settings[8].m_cycle = input.m_live.m_settings.m_arps.m_value.m_cycle[8];
            v1107.m_settings.m_arp.m_settings[8].m_rhythm.m_size = v889;
            v1107.m_settings.m_arp.m_settings[8].m_rhythm.m_gate = v890;
            v1107.m_settings.m_arp.m_clock[0].m_present = v904;
            v1107.m_settings.m_arp.m_clock[0].m_value = v905;
            v1107.m_settings.m_arp.m_clock[1].m_present = v913;
            v1107.m_settings.m_arp.m_clock[1].m_value = v914;
            v1107.m_settings.m_arp.m_clock[2].m_present = v922;
            v1107.m_settings.m_arp.m_clock[2].m_value = v923;
            v1107.m_settings.m_arp.m_reset[0].m_present = v931;
            v1107.m_settings.m_arp.m_reset[0].m_value = v932;
            v1107.m_settings.m_arp.m_reset[1].m_present = v940;
            v1107.m_settings.m_arp.m_reset[1].m_value = v941;
            v1107.m_settings.m_arp.m_reset[2].m_present = v949;
            v1107.m_settings.m_arp.m_reset[2].m_value = v950;
            v1107.m_settings.m_routing.m_onPitchChange = v951;
            v1107.m_settings.m_routing.m_onSubTrigger = v953;
            v1107.m_settings.m_routing.m_muted = v955;
            v1107.m_settings.m_routing.m_unisonMaster[0].m_present = v967;
            v1107.m_settings.m_routing.m_unisonMaster[0].m_value = v968;
            v1107.m_settings.m_routing.m_unisonMaster[1].m_present = v979;
            v1107.m_settings.m_routing.m_unisonMaster[1].m_value = v980;
            v1107.m_settings.m_routing.m_unisonMaster[2].m_present = v991;
            v1107.m_settings.m_routing.m_unisonMaster[2].m_value = v992;
            v1107.m_settings.m_routing.m_interrupts[0] = v993;
            v1107.m_settings.m_routing.m_interrupts[1] = v995;
            v1107.m_settings.m_routing.m_interrupts[2] = v997;
            v1107.m_settings.m_octaveOffset[0] = v1010;
            v1107.m_settings.m_octaveOffset[1] = v1022;
            v1107.m_settings.m_octaveOffset[2] = v1034;
            v1107.m_settings.m_octaveOffset[3] = v1046;
            v1107.m_settings.m_octaveOffset[4] = v1058;
            v1107.m_settings.m_octaveOffset[5] = v1070;
            v1107.m_settings.m_octaveOffset[6] = v1082;
            v1107.m_settings.m_octaveOffset[7] = v1094;
            v1107.m_settings.m_octaveOffset[8] = v1106;
            v1107.m_running = v257;
            NonagonSequencerStep::Process(state.m_processor.m_core.m_sequencer, v1107);
        }
        else
        {
            unsigned short v1108{};
            for (std::size_t v1109 = 0; v1109 < 9; ++v1109)
            {
                v1108 |= static_cast<unsigned short>(static_cast<unsigned long long>(input.m_live.m_settings.m_routing.m_value.m_mute[v1109]) << v1109);
            }

            NonagonSequencerSteady::Input v1110;
            v1110.m_phase = v380;
            v1110.m_modulatedIncrement = v381;
            v1110.m_nominalIncrement = v378.m_nominalIncrement;
            v1110.m_running = v257;
            v1110.m_clockRunning = v388;
            v1110.m_started = v390;
            v1110.m_turnaround.m_present = v382;
            v1110.m_turnaround.m_value = v383;
            v1110.m_muted = v1108;
            NonagonSequencerSteady::Process(state.m_processor.m_core.m_sequencer, v1110);
        }

        Output output;
        output.m_midi.m_start = v378.m_midi.m_start;
        output.m_midi.m_stop = v378.m_midi.m_stop;
        output.m_midi.m_clock = v378.m_midi.m_clock;
        output.m_running = v257;
        output.m_restart = v307;
        output.m_previousPhase = v326;
        output.m_frequency = v309;
        output.m_polyXFader.m_masterPhase = v378.m_polyXFader.m_masterPhase;
        output.m_polyXFader.m_cycleRatios = v378.m_polyXFader.m_cycleRatios;
        output.m_polyXFader.m_minWaveMultLimit = v378.m_polyXFader.m_minWaveMultLimit;
        output.m_polyXFader.m_waveMultLimits = v378.m_polyXFader.m_waveMultLimits;
        return output;
    }

};
