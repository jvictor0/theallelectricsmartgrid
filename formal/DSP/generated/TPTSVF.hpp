#pragma once

// Generated from DSP.TPTSVF.Runtime.processFloat. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "Math.hpp"
#include "MultiChannelNumber.hpp"

#include "ResponseFrequency.hpp"
#include "GeneratedFilterUI.hpp"
struct TPTSVF
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        double m_k;
        double m_a1;
        double m_a2;
        double m_a3;
        double m_ic1;
        double m_ic2;
    };

    struct Input
    {
        double m_x;
    };

    struct Output
    {
        double m_lowPass;
        double m_bandPass;
        double m_highPass;
        double m_notch;
        double m_allPass;
    };

    State m_state;
    Output m_output;

    void Process(Input& input)
    {
        const double v0 = (input.m_x - m_state.m_ic2);
        const double v1 = (m_state.m_a1 * m_state.m_ic1);
        const double v2 = std::fma(m_state.m_a2, v0, v1);
        const double v3 = std::fma(m_state.m_a2, m_state.m_ic1, m_state.m_ic2);
        const double v4 = std::fma(m_state.m_a3, v0, v3);
        const double v5 = (-m_state.m_k);
        const double v6 = std::fma(v5, v2, input.m_x);
        const double v7 = (v6 - v4);
        const double v8 = (-m_state.m_ic1);
        const double v9 = std::fma(v2, 0x10000000000000p-51, v8);
        m_state.m_ic1 = v9;
        const double v10 = (-m_state.m_ic2);
        const double v11 = std::fma(v4, 0x10000000000000p-51, v10);
        m_state.m_ic2 = v11;
        const double v12 = (v4 + v7);
        m_output.m_lowPass = v4;
        m_output.m_highPass = v7;
        m_output.m_notch = v12;
        const double v13 = (-m_state.m_k);
        const double v14 = (v13 * 0x10000000000000p-51);
        const double v15 = std::fma(v14, v2, input.m_x);
        m_output.m_bandPass = v2;
        m_output.m_allPass = v15;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.lowPassMagnitudeSquaredFloat.
    //

    using Frequency = ::ResponseFrequencyGeneric<double>;

    struct Snapshot
    {
        double m_k;
        double m_a1;
        double m_a2;
        double m_a3;
    };

    static double LowPassMagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const double v0 = (snapshot.m_a2 * snapshot.m_a2);
        const double v3 = (1.0 - snapshot.m_a1);
        const double v4 = std::fma(v3, snapshot.m_a3, v0);
        const double v14 = (input.m_cosHalf * input.m_cosHalf);
        const double v15 = (v4 * v14);
        const double v16 = (snapshot.m_a2 * snapshot.m_a2);
        const double v21 = (1.0 - snapshot.m_a3);
        const double v22 = std::fma(snapshot.m_a1, v21, v16);
        const double v30 = (input.m_sinHalf * input.m_sinHalf);
        const double v31 = (v22 * v30);
        const double v32 = (input.m_sinHalf * input.m_cosHalf);
        const double v33 = (snapshot.m_a2 * snapshot.m_a2);
        const double v34 = (-v33);
        const double v35 = std::fma(snapshot.m_a1, snapshot.m_a3, v34);
        const double v40 = (1.0 - snapshot.m_a1);
        const double v41 = (1.0 - snapshot.m_a3);
        const double v42 = (v40 * v41);
        const double v43 = (snapshot.m_a1 * snapshot.m_a3);
        const double v44 = (v42 + v43);
        const double v45 = (v33 + v33);
        const double v46 = (v44 - v45);
        const double v47 = (1.0 * v35);
        const double v48 = (0.0 * snapshot.m_a2);
        const double v49 = (v47 + v48);
        const double v50 = (snapshot.m_k * snapshot.m_a2);
        const double v51 = (v46 - v50);
        const double v52 = (v51 - v35);
        const double v53 = (0.0 * v52);
        const double v54 = (v49 + v53);
        const double v55 = (v54 * v32);
        const double v56 = (snapshot.m_a2 * snapshot.m_a2);
        const double v57 = (-v56);
        const double v58 = std::fma(snapshot.m_a1, snapshot.m_a3, v57);
        const double v63 = (1.0 - snapshot.m_a1);
        const double v64 = (1.0 - snapshot.m_a3);
        const double v65 = (v63 * v64);
        const double v66 = (snapshot.m_a1 * snapshot.m_a3);
        const double v67 = (v65 + v66);
        const double v68 = (v56 + v56);
        const double v69 = (v67 - v68);
        const double v70 = (1.0 * v58);
        const double v71 = (0.0 * snapshot.m_a2);
        const double v72 = (v70 + v71);
        const double v73 = (snapshot.m_k * snapshot.m_a2);
        const double v74 = (v69 - v73);
        const double v75 = (v74 - v58);
        const double v76 = (0.0 * v75);
        const double v77 = (v72 + v76);
        const double v78 = (v77 * v32);
        const double v79 = (v55 * v78);
        const double v80 = std::fma(v15, v15, v79);
        const double v81 = (snapshot.m_a2 * snapshot.m_a2);
        const double v82 = (-v81);
        const double v83 = std::fma(snapshot.m_a1, snapshot.m_a3, v82);
        const double v88 = (1.0 - snapshot.m_a1);
        const double v89 = (1.0 - snapshot.m_a3);
        const double v90 = (v88 * v89);
        const double v91 = (snapshot.m_a1 * snapshot.m_a3);
        const double v92 = (v90 + v91);
        const double v93 = (v81 + v81);
        const double v94 = (v92 - v93);
        const double v95 = (1.0 * v83);
        const double v96 = (0.0 * snapshot.m_a2);
        const double v97 = (v95 + v96);
        const double v98 = (snapshot.m_k * snapshot.m_a2);
        const double v99 = (v94 - v98);
        const double v100 = (v99 - v83);
        const double v101 = (0.0 * v100);
        const double v102 = (v97 + v101);
        const double v103 = (v102 * v32);
        const double v104 = (snapshot.m_a2 * snapshot.m_a2);
        const double v105 = (-v104);
        const double v106 = std::fma(snapshot.m_a1, snapshot.m_a3, v105);
        const double v111 = (1.0 - snapshot.m_a1);
        const double v112 = (1.0 - snapshot.m_a3);
        const double v113 = (v111 * v112);
        const double v114 = (snapshot.m_a1 * snapshot.m_a3);
        const double v115 = (v113 + v114);
        const double v116 = (v104 + v104);
        const double v117 = (v115 - v116);
        const double v118 = (1.0 * v106);
        const double v119 = (0.0 * snapshot.m_a2);
        const double v120 = (v118 + v119);
        const double v121 = (snapshot.m_k * snapshot.m_a2);
        const double v122 = (v117 - v121);
        const double v123 = (v122 - v106);
        const double v124 = (0.0 * v123);
        const double v125 = (v120 + v124);
        const double v126 = (v125 * v32);
        const double v127 = (v103 * v126);
        const double v128 = std::fma(v15, v15, v127);
        const bool v129 = (0.0 < v128);
        double v164;
        if (v129)
        {
            const double v130 = (v15 - v31);
            const double v131 = (v15 - v31);
            const double v132 = (snapshot.m_a2 * snapshot.m_a2);
            const double v139 = (1.0 - snapshot.m_a1);
            const double v140 = (1.0 - snapshot.m_a3);
            const double v141 = (v139 * v140);
            const double v142 = (snapshot.m_a1 * snapshot.m_a3);
            const double v143 = (v141 + v142);
            const double v144 = (v132 + v132);
            const double v145 = (v143 - v144);
            const double v146 = (v145 * v32);
            const double v147 = (snapshot.m_a2 * snapshot.m_a2);
            const double v154 = (1.0 - snapshot.m_a1);
            const double v155 = (1.0 - snapshot.m_a3);
            const double v156 = (v154 * v155);
            const double v157 = (snapshot.m_a1 * snapshot.m_a3);
            const double v158 = (v156 + v157);
            const double v159 = (v147 + v147);
            const double v160 = (v158 - v159);
            const double v161 = (v160 * v32);
            const double v162 = (v146 * v161);
            const double v163 = std::fma(v130, v131, v162);
            v164 = v163;
        }
        else
        {
            v164 = 1.0;
        }

        const double v165 = (v80 / v164);
        return v165;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.bandPassMagnitudeSquaredFloat.
    //

    static double BandPassMagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const double v0 = (snapshot.m_a2 * snapshot.m_a2);
        const double v3 = (1.0 - snapshot.m_a1);
        const double v4 = std::fma(v3, snapshot.m_a3, v0);
        const double v14 = (input.m_cosHalf * input.m_cosHalf);
        const double v15 = (v4 * v14);
        const double v16 = (snapshot.m_a2 * snapshot.m_a2);
        const double v21 = (1.0 - snapshot.m_a3);
        const double v22 = std::fma(snapshot.m_a1, v21, v16);
        const double v30 = (input.m_sinHalf * input.m_sinHalf);
        const double v31 = (v22 * v30);
        const double v32 = (input.m_sinHalf * input.m_cosHalf);
        const double v33 = (snapshot.m_a2 * snapshot.m_a2);
        const double v34 = (-v33);
        const double v35 = std::fma(snapshot.m_a1, snapshot.m_a3, v34);
        const double v40 = (1.0 - snapshot.m_a1);
        const double v41 = (1.0 - snapshot.m_a3);
        const double v42 = (v40 * v41);
        const double v43 = (snapshot.m_a1 * snapshot.m_a3);
        const double v44 = (v42 + v43);
        const double v45 = (v33 + v33);
        const double v46 = (v44 - v45);
        const double v47 = (0.0 * v35);
        const double v48 = (1.0 * snapshot.m_a2);
        const double v49 = (v47 + v48);
        const double v50 = (snapshot.m_k * snapshot.m_a2);
        const double v51 = (v46 - v50);
        const double v52 = (v51 - v35);
        const double v53 = (0.0 * v52);
        const double v54 = (v49 + v53);
        const double v55 = (v54 * v32);
        const double v56 = (snapshot.m_a2 * snapshot.m_a2);
        const double v57 = (-v56);
        const double v58 = std::fma(snapshot.m_a1, snapshot.m_a3, v57);
        const double v63 = (1.0 - snapshot.m_a1);
        const double v64 = (1.0 - snapshot.m_a3);
        const double v65 = (v63 * v64);
        const double v66 = (snapshot.m_a1 * snapshot.m_a3);
        const double v67 = (v65 + v66);
        const double v68 = (v56 + v56);
        const double v69 = (v67 - v68);
        const double v70 = (0.0 * v58);
        const double v71 = (1.0 * snapshot.m_a2);
        const double v72 = (v70 + v71);
        const double v73 = (snapshot.m_k * snapshot.m_a2);
        const double v74 = (v69 - v73);
        const double v75 = (v74 - v58);
        const double v76 = (0.0 * v75);
        const double v77 = (v72 + v76);
        const double v78 = (v77 * v32);
        const double v79 = (v55 * v78);
        const double v80 = std::fma(0.0, 0.0, v79);
        const double v81 = (snapshot.m_a2 * snapshot.m_a2);
        const double v82 = (-v81);
        const double v83 = std::fma(snapshot.m_a1, snapshot.m_a3, v82);
        const double v88 = (1.0 - snapshot.m_a1);
        const double v89 = (1.0 - snapshot.m_a3);
        const double v90 = (v88 * v89);
        const double v91 = (snapshot.m_a1 * snapshot.m_a3);
        const double v92 = (v90 + v91);
        const double v93 = (v81 + v81);
        const double v94 = (v92 - v93);
        const double v95 = (0.0 * v83);
        const double v96 = (1.0 * snapshot.m_a2);
        const double v97 = (v95 + v96);
        const double v98 = (snapshot.m_k * snapshot.m_a2);
        const double v99 = (v94 - v98);
        const double v100 = (v99 - v83);
        const double v101 = (0.0 * v100);
        const double v102 = (v97 + v101);
        const double v103 = (v102 * v32);
        const double v104 = (snapshot.m_a2 * snapshot.m_a2);
        const double v105 = (-v104);
        const double v106 = std::fma(snapshot.m_a1, snapshot.m_a3, v105);
        const double v111 = (1.0 - snapshot.m_a1);
        const double v112 = (1.0 - snapshot.m_a3);
        const double v113 = (v111 * v112);
        const double v114 = (snapshot.m_a1 * snapshot.m_a3);
        const double v115 = (v113 + v114);
        const double v116 = (v104 + v104);
        const double v117 = (v115 - v116);
        const double v118 = (0.0 * v106);
        const double v119 = (1.0 * snapshot.m_a2);
        const double v120 = (v118 + v119);
        const double v121 = (snapshot.m_k * snapshot.m_a2);
        const double v122 = (v117 - v121);
        const double v123 = (v122 - v106);
        const double v124 = (0.0 * v123);
        const double v125 = (v120 + v124);
        const double v126 = (v125 * v32);
        const double v127 = (v103 * v126);
        const double v128 = std::fma(0.0, 0.0, v127);
        const bool v129 = (0.0 < v128);
        double v164;
        if (v129)
        {
            const double v130 = (v15 - v31);
            const double v131 = (v15 - v31);
            const double v132 = (snapshot.m_a2 * snapshot.m_a2);
            const double v139 = (1.0 - snapshot.m_a1);
            const double v140 = (1.0 - snapshot.m_a3);
            const double v141 = (v139 * v140);
            const double v142 = (snapshot.m_a1 * snapshot.m_a3);
            const double v143 = (v141 + v142);
            const double v144 = (v132 + v132);
            const double v145 = (v143 - v144);
            const double v146 = (v145 * v32);
            const double v147 = (snapshot.m_a2 * snapshot.m_a2);
            const double v154 = (1.0 - snapshot.m_a1);
            const double v155 = (1.0 - snapshot.m_a3);
            const double v156 = (v154 * v155);
            const double v157 = (snapshot.m_a1 * snapshot.m_a3);
            const double v158 = (v156 + v157);
            const double v159 = (v147 + v147);
            const double v160 = (v158 - v159);
            const double v161 = (v160 * v32);
            const double v162 = (v146 * v161);
            const double v163 = std::fma(v130, v131, v162);
            v164 = v163;
        }
        else
        {
            v164 = 1.0;
        }

        const double v165 = (v80 / v164);
        return v165;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.highPassMagnitudeSquaredFloat.
    //

    static double HighPassMagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const double v0 = (snapshot.m_a2 * snapshot.m_a2);
        const double v3 = (1.0 - snapshot.m_a1);
        const double v4 = std::fma(v3, snapshot.m_a3, v0);
        const double v14 = (input.m_cosHalf * input.m_cosHalf);
        const double v15 = (v4 * v14);
        const double v16 = (snapshot.m_a2 * snapshot.m_a2);
        const double v21 = (1.0 - snapshot.m_a3);
        const double v22 = std::fma(snapshot.m_a1, v21, v16);
        const double v30 = (input.m_sinHalf * input.m_sinHalf);
        const double v31 = (v22 * v30);
        const double v32 = (input.m_sinHalf * input.m_cosHalf);
        const double v33 = (-v31);
        const double v34 = (-v31);
        const double v35 = (snapshot.m_a2 * snapshot.m_a2);
        const double v36 = (-v35);
        const double v37 = std::fma(snapshot.m_a1, snapshot.m_a3, v36);
        const double v42 = (1.0 - snapshot.m_a1);
        const double v43 = (1.0 - snapshot.m_a3);
        const double v44 = (v42 * v43);
        const double v45 = (snapshot.m_a1 * snapshot.m_a3);
        const double v46 = (v44 + v45);
        const double v47 = (v35 + v35);
        const double v48 = (v46 - v47);
        const double v49 = (0.0 * v37);
        const double v50 = (0.0 * snapshot.m_a2);
        const double v51 = (v49 + v50);
        const double v52 = (snapshot.m_k * snapshot.m_a2);
        const double v53 = (v48 - v52);
        const double v54 = (v53 - v37);
        const double v55 = (1.0 * v54);
        const double v56 = (v51 + v55);
        const double v57 = (v56 * v32);
        const double v58 = (snapshot.m_a2 * snapshot.m_a2);
        const double v59 = (-v58);
        const double v60 = std::fma(snapshot.m_a1, snapshot.m_a3, v59);
        const double v65 = (1.0 - snapshot.m_a1);
        const double v66 = (1.0 - snapshot.m_a3);
        const double v67 = (v65 * v66);
        const double v68 = (snapshot.m_a1 * snapshot.m_a3);
        const double v69 = (v67 + v68);
        const double v70 = (v58 + v58);
        const double v71 = (v69 - v70);
        const double v72 = (0.0 * v60);
        const double v73 = (0.0 * snapshot.m_a2);
        const double v74 = (v72 + v73);
        const double v75 = (snapshot.m_k * snapshot.m_a2);
        const double v76 = (v71 - v75);
        const double v77 = (v76 - v60);
        const double v78 = (1.0 * v77);
        const double v79 = (v74 + v78);
        const double v80 = (v79 * v32);
        const double v81 = (v57 * v80);
        const double v82 = std::fma(v33, v34, v81);
        const double v83 = (-v31);
        const double v84 = (-v31);
        const double v85 = (snapshot.m_a2 * snapshot.m_a2);
        const double v86 = (-v85);
        const double v87 = std::fma(snapshot.m_a1, snapshot.m_a3, v86);
        const double v92 = (1.0 - snapshot.m_a1);
        const double v93 = (1.0 - snapshot.m_a3);
        const double v94 = (v92 * v93);
        const double v95 = (snapshot.m_a1 * snapshot.m_a3);
        const double v96 = (v94 + v95);
        const double v97 = (v85 + v85);
        const double v98 = (v96 - v97);
        const double v99 = (0.0 * v87);
        const double v100 = (0.0 * snapshot.m_a2);
        const double v101 = (v99 + v100);
        const double v102 = (snapshot.m_k * snapshot.m_a2);
        const double v103 = (v98 - v102);
        const double v104 = (v103 - v87);
        const double v105 = (1.0 * v104);
        const double v106 = (v101 + v105);
        const double v107 = (v106 * v32);
        const double v108 = (snapshot.m_a2 * snapshot.m_a2);
        const double v109 = (-v108);
        const double v110 = std::fma(snapshot.m_a1, snapshot.m_a3, v109);
        const double v115 = (1.0 - snapshot.m_a1);
        const double v116 = (1.0 - snapshot.m_a3);
        const double v117 = (v115 * v116);
        const double v118 = (snapshot.m_a1 * snapshot.m_a3);
        const double v119 = (v117 + v118);
        const double v120 = (v108 + v108);
        const double v121 = (v119 - v120);
        const double v122 = (0.0 * v110);
        const double v123 = (0.0 * snapshot.m_a2);
        const double v124 = (v122 + v123);
        const double v125 = (snapshot.m_k * snapshot.m_a2);
        const double v126 = (v121 - v125);
        const double v127 = (v126 - v110);
        const double v128 = (1.0 * v127);
        const double v129 = (v124 + v128);
        const double v130 = (v129 * v32);
        const double v131 = (v107 * v130);
        const double v132 = std::fma(v83, v84, v131);
        const bool v133 = (0.0 < v132);
        double v168;
        if (v133)
        {
            const double v134 = (v15 - v31);
            const double v135 = (v15 - v31);
            const double v136 = (snapshot.m_a2 * snapshot.m_a2);
            const double v143 = (1.0 - snapshot.m_a1);
            const double v144 = (1.0 - snapshot.m_a3);
            const double v145 = (v143 * v144);
            const double v146 = (snapshot.m_a1 * snapshot.m_a3);
            const double v147 = (v145 + v146);
            const double v148 = (v136 + v136);
            const double v149 = (v147 - v148);
            const double v150 = (v149 * v32);
            const double v151 = (snapshot.m_a2 * snapshot.m_a2);
            const double v158 = (1.0 - snapshot.m_a1);
            const double v159 = (1.0 - snapshot.m_a3);
            const double v160 = (v158 * v159);
            const double v161 = (snapshot.m_a1 * snapshot.m_a3);
            const double v162 = (v160 + v161);
            const double v163 = (v151 + v151);
            const double v164 = (v162 - v163);
            const double v165 = (v164 * v32);
            const double v166 = (v150 * v165);
            const double v167 = std::fma(v134, v135, v166);
            v168 = v167;
        }
        else
        {
            v168 = 1.0;
        }

        const double v169 = (v82 / v168);
        return v169;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.notchMagnitudeSquaredFloat.
    //

    static double NotchMagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const double v0 = (snapshot.m_a2 * snapshot.m_a2);
        const double v3 = (1.0 - snapshot.m_a1);
        const double v4 = std::fma(v3, snapshot.m_a3, v0);
        const double v14 = (input.m_cosHalf * input.m_cosHalf);
        const double v15 = (v4 * v14);
        const double v16 = (snapshot.m_a2 * snapshot.m_a2);
        const double v21 = (1.0 - snapshot.m_a3);
        const double v22 = std::fma(snapshot.m_a1, v21, v16);
        const double v30 = (input.m_sinHalf * input.m_sinHalf);
        const double v31 = (v22 * v30);
        const double v32 = (input.m_sinHalf * input.m_cosHalf);
        const double v33 = (v15 - v31);
        const double v34 = (v15 - v31);
        const double v35 = (snapshot.m_a2 * snapshot.m_a2);
        const double v36 = (-v35);
        const double v37 = std::fma(snapshot.m_a1, snapshot.m_a3, v36);
        const double v42 = (1.0 - snapshot.m_a1);
        const double v43 = (1.0 - snapshot.m_a3);
        const double v44 = (v42 * v43);
        const double v45 = (snapshot.m_a1 * snapshot.m_a3);
        const double v46 = (v44 + v45);
        const double v47 = (v35 + v35);
        const double v48 = (v46 - v47);
        const double v49 = (1.0 * v37);
        const double v50 = (0.0 * snapshot.m_a2);
        const double v51 = (v49 + v50);
        const double v52 = (snapshot.m_k * snapshot.m_a2);
        const double v53 = (v48 - v52);
        const double v54 = (v53 - v37);
        const double v55 = (1.0 * v54);
        const double v56 = (v51 + v55);
        const double v57 = (v56 * v32);
        const double v58 = (snapshot.m_a2 * snapshot.m_a2);
        const double v59 = (-v58);
        const double v60 = std::fma(snapshot.m_a1, snapshot.m_a3, v59);
        const double v65 = (1.0 - snapshot.m_a1);
        const double v66 = (1.0 - snapshot.m_a3);
        const double v67 = (v65 * v66);
        const double v68 = (snapshot.m_a1 * snapshot.m_a3);
        const double v69 = (v67 + v68);
        const double v70 = (v58 + v58);
        const double v71 = (v69 - v70);
        const double v72 = (1.0 * v60);
        const double v73 = (0.0 * snapshot.m_a2);
        const double v74 = (v72 + v73);
        const double v75 = (snapshot.m_k * snapshot.m_a2);
        const double v76 = (v71 - v75);
        const double v77 = (v76 - v60);
        const double v78 = (1.0 * v77);
        const double v79 = (v74 + v78);
        const double v80 = (v79 * v32);
        const double v81 = (v57 * v80);
        const double v82 = std::fma(v33, v34, v81);
        const double v83 = (v15 - v31);
        const double v84 = (v15 - v31);
        const double v85 = (snapshot.m_a2 * snapshot.m_a2);
        const double v86 = (-v85);
        const double v87 = std::fma(snapshot.m_a1, snapshot.m_a3, v86);
        const double v92 = (1.0 - snapshot.m_a1);
        const double v93 = (1.0 - snapshot.m_a3);
        const double v94 = (v92 * v93);
        const double v95 = (snapshot.m_a1 * snapshot.m_a3);
        const double v96 = (v94 + v95);
        const double v97 = (v85 + v85);
        const double v98 = (v96 - v97);
        const double v99 = (1.0 * v87);
        const double v100 = (0.0 * snapshot.m_a2);
        const double v101 = (v99 + v100);
        const double v102 = (snapshot.m_k * snapshot.m_a2);
        const double v103 = (v98 - v102);
        const double v104 = (v103 - v87);
        const double v105 = (1.0 * v104);
        const double v106 = (v101 + v105);
        const double v107 = (v106 * v32);
        const double v108 = (snapshot.m_a2 * snapshot.m_a2);
        const double v109 = (-v108);
        const double v110 = std::fma(snapshot.m_a1, snapshot.m_a3, v109);
        const double v115 = (1.0 - snapshot.m_a1);
        const double v116 = (1.0 - snapshot.m_a3);
        const double v117 = (v115 * v116);
        const double v118 = (snapshot.m_a1 * snapshot.m_a3);
        const double v119 = (v117 + v118);
        const double v120 = (v108 + v108);
        const double v121 = (v119 - v120);
        const double v122 = (1.0 * v110);
        const double v123 = (0.0 * snapshot.m_a2);
        const double v124 = (v122 + v123);
        const double v125 = (snapshot.m_k * snapshot.m_a2);
        const double v126 = (v121 - v125);
        const double v127 = (v126 - v110);
        const double v128 = (1.0 * v127);
        const double v129 = (v124 + v128);
        const double v130 = (v129 * v32);
        const double v131 = (v107 * v130);
        const double v132 = std::fma(v83, v84, v131);
        const bool v133 = (0.0 < v132);
        double v168;
        if (v133)
        {
            const double v134 = (v15 - v31);
            const double v135 = (v15 - v31);
            const double v136 = (snapshot.m_a2 * snapshot.m_a2);
            const double v143 = (1.0 - snapshot.m_a1);
            const double v144 = (1.0 - snapshot.m_a3);
            const double v145 = (v143 * v144);
            const double v146 = (snapshot.m_a1 * snapshot.m_a3);
            const double v147 = (v145 + v146);
            const double v148 = (v136 + v136);
            const double v149 = (v147 - v148);
            const double v150 = (v149 * v32);
            const double v151 = (snapshot.m_a2 * snapshot.m_a2);
            const double v158 = (1.0 - snapshot.m_a1);
            const double v159 = (1.0 - snapshot.m_a3);
            const double v160 = (v158 * v159);
            const double v161 = (snapshot.m_a1 * snapshot.m_a3);
            const double v162 = (v160 + v161);
            const double v163 = (v151 + v151);
            const double v164 = (v162 - v163);
            const double v165 = (v164 * v32);
            const double v166 = (v150 * v165);
            const double v167 = std::fma(v134, v135, v166);
            v168 = v167;
        }
        else
        {
            v168 = 1.0;
        }

        const double v169 = (v82 / v168);
        return v169;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.allPassMagnitudeSquaredFloat.
    //

    static double AllPassMagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const double v0 = (snapshot.m_a2 * snapshot.m_a2);
        const double v3 = (1.0 - snapshot.m_a1);
        const double v4 = std::fma(v3, snapshot.m_a3, v0);
        const double v14 = (input.m_cosHalf * input.m_cosHalf);
        const double v15 = (v4 * v14);
        const double v16 = (snapshot.m_a2 * snapshot.m_a2);
        const double v21 = (1.0 - snapshot.m_a3);
        const double v22 = std::fma(snapshot.m_a1, v21, v16);
        const double v30 = (input.m_sinHalf * input.m_sinHalf);
        const double v31 = (v22 * v30);
        const double v32 = (input.m_sinHalf * input.m_cosHalf);
        const double v33 = (v15 - v31);
        const double v34 = (v15 - v31);
        const double v35 = (snapshot.m_a2 * snapshot.m_a2);
        const double v36 = (-v35);
        const double v37 = std::fma(snapshot.m_a1, snapshot.m_a3, v36);
        const double v42 = (1.0 - snapshot.m_a1);
        const double v43 = (1.0 - snapshot.m_a3);
        const double v44 = (v42 * v43);
        const double v45 = (snapshot.m_a1 * snapshot.m_a3);
        const double v46 = (v44 + v45);
        const double v47 = (v35 + v35);
        const double v48 = (v46 - v47);
        const double v49 = (1.0 * v37);
        const double v50 = (-snapshot.m_k);
        const double v51 = (v50 * snapshot.m_a2);
        const double v52 = (v49 + v51);
        const double v53 = (snapshot.m_k * snapshot.m_a2);
        const double v54 = (v48 - v53);
        const double v55 = (v54 - v37);
        const double v56 = (1.0 * v55);
        const double v57 = (v52 + v56);
        const double v58 = (v57 * v32);
        const double v59 = (snapshot.m_a2 * snapshot.m_a2);
        const double v60 = (-v59);
        const double v61 = std::fma(snapshot.m_a1, snapshot.m_a3, v60);
        const double v66 = (1.0 - snapshot.m_a1);
        const double v67 = (1.0 - snapshot.m_a3);
        const double v68 = (v66 * v67);
        const double v69 = (snapshot.m_a1 * snapshot.m_a3);
        const double v70 = (v68 + v69);
        const double v71 = (v59 + v59);
        const double v72 = (v70 - v71);
        const double v73 = (1.0 * v61);
        const double v74 = (-snapshot.m_k);
        const double v75 = (v74 * snapshot.m_a2);
        const double v76 = (v73 + v75);
        const double v77 = (snapshot.m_k * snapshot.m_a2);
        const double v78 = (v72 - v77);
        const double v79 = (v78 - v61);
        const double v80 = (1.0 * v79);
        const double v81 = (v76 + v80);
        const double v82 = (v81 * v32);
        const double v83 = (v58 * v82);
        const double v84 = std::fma(v33, v34, v83);
        const double v85 = (v15 - v31);
        const double v86 = (v15 - v31);
        const double v87 = (snapshot.m_a2 * snapshot.m_a2);
        const double v88 = (-v87);
        const double v89 = std::fma(snapshot.m_a1, snapshot.m_a3, v88);
        const double v94 = (1.0 - snapshot.m_a1);
        const double v95 = (1.0 - snapshot.m_a3);
        const double v96 = (v94 * v95);
        const double v97 = (snapshot.m_a1 * snapshot.m_a3);
        const double v98 = (v96 + v97);
        const double v99 = (v87 + v87);
        const double v100 = (v98 - v99);
        const double v101 = (1.0 * v89);
        const double v102 = (-snapshot.m_k);
        const double v103 = (v102 * snapshot.m_a2);
        const double v104 = (v101 + v103);
        const double v105 = (snapshot.m_k * snapshot.m_a2);
        const double v106 = (v100 - v105);
        const double v107 = (v106 - v89);
        const double v108 = (1.0 * v107);
        const double v109 = (v104 + v108);
        const double v110 = (v109 * v32);
        const double v111 = (snapshot.m_a2 * snapshot.m_a2);
        const double v112 = (-v111);
        const double v113 = std::fma(snapshot.m_a1, snapshot.m_a3, v112);
        const double v118 = (1.0 - snapshot.m_a1);
        const double v119 = (1.0 - snapshot.m_a3);
        const double v120 = (v118 * v119);
        const double v121 = (snapshot.m_a1 * snapshot.m_a3);
        const double v122 = (v120 + v121);
        const double v123 = (v111 + v111);
        const double v124 = (v122 - v123);
        const double v125 = (1.0 * v113);
        const double v126 = (-snapshot.m_k);
        const double v127 = (v126 * snapshot.m_a2);
        const double v128 = (v125 + v127);
        const double v129 = (snapshot.m_k * snapshot.m_a2);
        const double v130 = (v124 - v129);
        const double v131 = (v130 - v113);
        const double v132 = (1.0 * v131);
        const double v133 = (v128 + v132);
        const double v134 = (v133 * v32);
        const double v135 = (v110 * v134);
        const double v136 = std::fma(v85, v86, v135);
        const bool v137 = (0.0 < v136);
        double v172;
        if (v137)
        {
            const double v138 = (v15 - v31);
            const double v139 = (v15 - v31);
            const double v140 = (snapshot.m_a2 * snapshot.m_a2);
            const double v147 = (1.0 - snapshot.m_a1);
            const double v148 = (1.0 - snapshot.m_a3);
            const double v149 = (v147 * v148);
            const double v150 = (snapshot.m_a1 * snapshot.m_a3);
            const double v151 = (v149 + v150);
            const double v152 = (v140 + v140);
            const double v153 = (v151 - v152);
            const double v154 = (v153 * v32);
            const double v155 = (snapshot.m_a2 * snapshot.m_a2);
            const double v162 = (1.0 - snapshot.m_a1);
            const double v163 = (1.0 - snapshot.m_a3);
            const double v164 = (v162 * v163);
            const double v165 = (snapshot.m_a1 * snapshot.m_a3);
            const double v166 = (v164 + v165);
            const double v167 = (v155 + v155);
            const double v168 = (v166 - v167);
            const double v169 = (v168 * v32);
            const double v170 = (v154 * v169);
            const double v171 = std::fma(v138, v139, v170);
            v172 = v171;
        }
        else
        {
            v172 = 1.0;
        }

        const double v173 = (v84 / v172);
        return v173;
    }

    // Coefficients generated from DSP.TPTSVF.Runtime.tuneCertifiedFloat.
    //

    struct LogicalSpec
    {
        double m_cutoff;
        double m_q;
    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const double v0 = Math4096::TanPi(MultiChannelNumber<double, 1>::Splat(spec.m_cutoff))[0];
        const double v1 = (1.0 / spec.m_q);
        const double v6 = (v0 + v1);
        const double v7 = std::fma(v0, v6, 1.0);
        const double v8 = (1.0 / v7);
        const double v10 = (v0 + v1);
        const double v11 = std::fma(v0, v10, 1.0);
        const double v12 = (1.0 / v11);
        const double v13 = (v0 * v12);
        const double v14 = (v0 + v1);
        const double v15 = std::fma(v0, v14, 1.0);
        const double v16 = (1.0 / v15);
        const double v17 = (v0 * v16);
        const double v18 = (v0 * v17);
        m_state.m_k = v1;
        m_state.m_a1 = v8;
        m_state.m_a2 = v13;
        m_state.m_a3 = v18;
    }

    // Snapshot generated from DSP.TPTSVF.Runtime.snapshotFloat.
    //

    Snapshot MakeSnapshot() const
    {
        Snapshot result{};
        result.m_k = m_state.m_k;
        result.m_a1 = m_state.m_a1;
        result.m_a2 = m_state.m_a2;
        result.m_a3 = m_state.m_a3;
        return result;
    }

    // Prepared coefficients generated from DSP.TPTSVF.Runtime.tunePreparedCertifiedFloat.
    //

    struct PreparedCoefficients
    {
        double m_g;
        double m_k;
    };

    void ComputeCoefficientsFromPrepared(const PreparedCoefficients& spec)
    {
        const double v4 = (spec.m_g + spec.m_k);
        const double v5 = std::fma(spec.m_g, v4, 1.0);
        const double v6 = (1.0 / v5);
        const double v8 = (spec.m_g + spec.m_k);
        const double v9 = std::fma(spec.m_g, v8, 1.0);
        const double v10 = (1.0 / v9);
        const double v11 = (spec.m_g * v10);
        const double v12 = (spec.m_g + spec.m_k);
        const double v13 = std::fma(spec.m_g, v12, 1.0);
        const double v14 = (1.0 / v13);
        const double v15 = (spec.m_g * v14);
        const double v16 = (spec.m_g * v15);
        const double v25 = spec.m_k;
        m_state.m_k = v25;
        m_state.m_a1 = v6;
        m_state.m_a2 = v11;
        m_state.m_a3 = v16;
    }

    using NumberType = decltype(State{}.m_k);
    static constexpr size_t x_numChannels = 1;

    using LowPassUIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVF, &TPTSVF::LowPassMagnitudeSquared>>;

    using BandPassUIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVF, &TPTSVF::BandPassMagnitudeSquared>>;

    using HighPassUIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVF, &TPTSVF::HighPassMagnitudeSquared>>;

    using NotchUIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVF, &TPTSVF::NotchMagnitudeSquared>>;

    using AllPassUIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVF, &TPTSVF::AllPassMagnitudeSquared>>;

};
