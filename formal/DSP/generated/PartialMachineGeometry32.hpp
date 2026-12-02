#pragma once

// Generated from DSP.SpectralModel.geometry. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct PartialMachineGeometry32
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Output
    {
        float m_reduction;
        float m_radius;
        float m_azimuth;
        float m_pitchRatio;
    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        const double v0 = static_cast<double>(input.m_controls.m_base[input.m_lane.m_index]);
        const bool v1 = (0x119799812dea11p-92 <= v0);
        double v3;
        if (v1)
        {
            const double v2 = static_cast<double>(input.m_controls.m_base[input.m_lane.m_index]);
            v3 = v2;
        }
        else
        {
            v3 = 0x119799812dea11p-92;
        }

        const bool v4 = (input.m_lane.m_index < 3);
        size_t v6;
        if (v4)
        {
            const size_t v5 = (static_cast<size_t>(input.m_lane.m_index) + static_cast<size_t>(1));
            v6 = v5;
        }
        else
        {
            v6 = 0;
        }

        const double v7 = static_cast<double>(input.m_controls.m_base[v6]);
        const bool v8 = (0x119799812dea11p-92 <= v7);
        double v13;
        if (v8)
        {
            const bool v9 = (input.m_lane.m_index < 3);
            size_t v11;
            if (v9)
            {
                const size_t v10 = (static_cast<size_t>(input.m_lane.m_index) + static_cast<size_t>(1));
                v11 = v10;
            }
            else
            {
                v11 = 0;
            }

            const double v12 = static_cast<double>(input.m_controls.m_base[v11]);
            v13 = v12;
        }
        else
        {
            v13 = 0x119799812dea11p-92;
        }

        const bool v14 = (v3 == v13);
        const bool v15 = (v14 == true);
        float v24;
        if (v15)
        {
            const float v16 = static_cast<float>(v3);
            v24 = v16;
        }
        else
        {
            const double v17 = static_cast<double>(input.m_lane.m_fraction);
            const double v18 = (v13 / v3);
            const double v19 = std::log(v18);
            const double v20 = (v17 * v19);
            const double v21 = std::exp(v20);
            const double v22 = (v3 * v21);
            const float v23 = static_cast<float>(v22);
            v24 = v23;
        }

        const double v25 = static_cast<double>(input.m_controls.m_width[input.m_lane.m_index]);
        const bool v26 = (0x119799812dea11p-92 <= v25);
        double v28;
        if (v26)
        {
            const double v27 = static_cast<double>(input.m_controls.m_width[input.m_lane.m_index]);
            v28 = v27;
        }
        else
        {
            v28 = 0x119799812dea11p-92;
        }

        const bool v29 = (input.m_lane.m_index < 3);
        size_t v31;
        if (v29)
        {
            const size_t v30 = (static_cast<size_t>(input.m_lane.m_index) + static_cast<size_t>(1));
            v31 = v30;
        }
        else
        {
            v31 = 0;
        }

        const double v32 = static_cast<double>(input.m_controls.m_width[v31]);
        const bool v33 = (0x119799812dea11p-92 <= v32);
        double v38;
        if (v33)
        {
            const bool v34 = (input.m_lane.m_index < 3);
            size_t v36;
            if (v34)
            {
                const size_t v35 = (static_cast<size_t>(input.m_lane.m_index) + static_cast<size_t>(1));
                v36 = v35;
            }
            else
            {
                v36 = 0;
            }

            const double v37 = static_cast<double>(input.m_controls.m_width[v36]);
            v38 = v37;
        }
        else
        {
            v38 = 0x119799812dea11p-92;
        }

        const bool v39 = (v28 == v38);
        const bool v40 = (v39 == true);
        float v49;
        if (v40)
        {
            const float v41 = static_cast<float>(v28);
            v49 = v41;
        }
        else
        {
            const double v42 = static_cast<double>(input.m_lane.m_fraction);
            const double v43 = (v38 / v28);
            const double v44 = std::log(v43);
            const double v45 = (v42 * v44);
            const double v46 = std::exp(v45);
            const double v47 = (v28 * v46);
            const float v48 = static_cast<float>(v47);
            v49 = v48;
        }

        const float v50 = (v24 * v49);
        const bool v51 = (input.m_frequency < v24);
        float v65;
        if (v51)
        {
            const double v52 = static_cast<double>(0xa00000p-20f);
            const double v53 = std::log(v52);
            const float v54 = (-0xc00000p-20f);
            const float v55 = (v24 / input.m_frequency);
            const double v56 = static_cast<double>(v55);
            const double v57 = std::log2(v56);
            const float v58 = static_cast<float>(v57);
            const float v59 = (v54 * v58);
            const float v60 = (v59 / 0xa00000p-19f);
            const double v61 = static_cast<double>(v60);
            const double v62 = (v53 * v61);
            const double v63 = std::exp(v62);
            const float v64 = static_cast<float>(v63);
            v65 = v64;
        }
        else
        {
            v65 = 1.0f;
        }

        const bool v66 = (v50 < input.m_frequency);
        float v80;
        if (v66)
        {
            const double v67 = static_cast<double>(0xa00000p-20f);
            const double v68 = std::log(v67);
            const float v69 = (-0xc00000p-20f);
            const float v70 = (input.m_frequency / v50);
            const double v71 = static_cast<double>(v70);
            const double v72 = std::log2(v71);
            const float v73 = static_cast<float>(v72);
            const float v74 = (v69 * v73);
            const float v75 = (v74 / 0xa00000p-19f);
            const double v76 = static_cast<double>(v75);
            const double v77 = (v68 * v76);
            const double v78 = std::exp(v77);
            const float v79 = static_cast<float>(v78);
            v80 = v79;
        }
        else
        {
            v80 = 1.0f;
        }

        const float v81 = (v65 * v80);
        const double v82 = static_cast<double>(input.m_controls.m_volume[input.m_lane.m_index]);
        const bool v83 = (0x119799812dea11p-92 <= v82);
        double v85;
        if (v83)
        {
            const double v84 = static_cast<double>(input.m_controls.m_volume[input.m_lane.m_index]);
            v85 = v84;
        }
        else
        {
            v85 = 0x119799812dea11p-92;
        }

        const bool v86 = (input.m_lane.m_index < 3);
        size_t v88;
        if (v86)
        {
            const size_t v87 = (static_cast<size_t>(input.m_lane.m_index) + static_cast<size_t>(1));
            v88 = v87;
        }
        else
        {
            v88 = 0;
        }

        const double v89 = static_cast<double>(input.m_controls.m_volume[v88]);
        const bool v90 = (0x119799812dea11p-92 <= v89);
        double v95;
        if (v90)
        {
            const bool v91 = (input.m_lane.m_index < 3);
            size_t v93;
            if (v91)
            {
                const size_t v92 = (static_cast<size_t>(input.m_lane.m_index) + static_cast<size_t>(1));
                v93 = v92;
            }
            else
            {
                v93 = 0;
            }

            const double v94 = static_cast<double>(input.m_controls.m_volume[v93]);
            v95 = v94;
        }
        else
        {
            v95 = 0x119799812dea11p-92;
        }

        const bool v96 = (v85 == v95);
        const bool v97 = (v96 == true);
        float v106;
        if (v97)
        {
            const float v98 = static_cast<float>(v85);
            v106 = v98;
        }
        else
        {
            const double v99 = static_cast<double>(input.m_lane.m_fraction);
            const double v100 = (v95 / v85);
            const double v101 = std::log(v100);
            const double v102 = (v99 * v101);
            const double v103 = std::exp(v102);
            const double v104 = (v85 * v103);
            const float v105 = static_cast<float>(v104);
            v106 = v105;
        }

        const float v107 = (v81 * v106);
        const double v108 = static_cast<double>(input.m_controls.m_bassCutoff[input.m_lane.m_index]);
        const bool v109 = (0x119799812dea11p-92 <= v108);
        double v111;
        if (v109)
        {
            const double v110 = static_cast<double>(input.m_controls.m_bassCutoff[input.m_lane.m_index]);
            v111 = v110;
        }
        else
        {
            v111 = 0x119799812dea11p-92;
        }

        const bool v112 = (input.m_lane.m_index < 3);
        size_t v114;
        if (v112)
        {
            const size_t v113 = (static_cast<size_t>(input.m_lane.m_index) + static_cast<size_t>(1));
            v114 = v113;
        }
        else
        {
            v114 = 0;
        }

        const double v115 = static_cast<double>(input.m_controls.m_bassCutoff[v114]);
        const bool v116 = (0x119799812dea11p-92 <= v115);
        double v121;
        if (v116)
        {
            const bool v117 = (input.m_lane.m_index < 3);
            size_t v119;
            if (v117)
            {
                const size_t v118 = (static_cast<size_t>(input.m_lane.m_index) + static_cast<size_t>(1));
                v119 = v118;
            }
            else
            {
                v119 = 0;
            }

            const double v120 = static_cast<double>(input.m_controls.m_bassCutoff[v119]);
            v121 = v120;
        }
        else
        {
            v121 = 0x119799812dea11p-92;
        }

        const bool v122 = (v111 == v121);
        const bool v123 = (v122 == true);
        float v132;
        if (v123)
        {
            const float v124 = static_cast<float>(v111);
            v132 = v124;
        }
        else
        {
            const double v125 = static_cast<double>(input.m_lane.m_fraction);
            const double v126 = (v121 / v111);
            const double v127 = std::log(v126);
            const double v128 = (v125 * v127);
            const double v129 = std::exp(v128);
            const double v130 = (v111 * v129);
            const float v131 = static_cast<float>(v130);
            v132 = v131;
        }

        const bool v133 = (input.m_frequency < v132);
        float v142;
        if (v133)
        {
            v142 = 0.0f;
        }
        else
        {
            const float v134 = (v132 * 0x800000p-20f);
            const bool v135 = (v134 < input.m_frequency);
            float v141;
            if (v135)
            {
                v141 = 1.0f;
            }
            else
            {
                const float v136 = (input.m_frequency / v132);
                const double v137 = static_cast<double>(v136);
                const double v138 = std::log2(v137);
                const float v139 = static_cast<float>(v138);
                const float v140 = (v139 / 0xc00000p-22f);
                v141 = v140;
            }

            v142 = v141;
        }

        const double v143 = static_cast<double>(input.m_controls.m_azimuthFactor[input.m_lane.m_index]);
        const bool v144 = (0x119799812dea11p-92 <= v143);
        double v146;
        if (v144)
        {
            const double v145 = static_cast<double>(input.m_controls.m_azimuthFactor[input.m_lane.m_index]);
            v146 = v145;
        }
        else
        {
            v146 = 0x119799812dea11p-92;
        }

        const bool v147 = (input.m_lane.m_index < 3);
        size_t v149;
        if (v147)
        {
            const size_t v148 = (static_cast<size_t>(input.m_lane.m_index) + static_cast<size_t>(1));
            v149 = v148;
        }
        else
        {
            v149 = 0;
        }

        const double v150 = static_cast<double>(input.m_controls.m_azimuthFactor[v149]);
        const bool v151 = (0x119799812dea11p-92 <= v150);
        double v156;
        if (v151)
        {
            const bool v152 = (input.m_lane.m_index < 3);
            size_t v154;
            if (v152)
            {
                const size_t v153 = (static_cast<size_t>(input.m_lane.m_index) + static_cast<size_t>(1));
                v154 = v153;
            }
            else
            {
                v154 = 0;
            }

            const double v155 = static_cast<double>(input.m_controls.m_azimuthFactor[v154]);
            v156 = v155;
        }
        else
        {
            v156 = 0x119799812dea11p-92;
        }

        const bool v157 = (v146 == v156);
        const bool v158 = (v157 == true);
        float v167;
        if (v158)
        {
            const float v159 = static_cast<float>(v146);
            v167 = v159;
        }
        else
        {
            const double v160 = static_cast<double>(input.m_lane.m_fraction);
            const double v161 = (v156 / v146);
            const double v162 = std::log(v161);
            const double v163 = (v160 * v162);
            const double v164 = std::exp(v163);
            const double v165 = (v146 * v164);
            const float v166 = static_cast<float>(v165);
            v167 = v166;
        }

        const double v168 = static_cast<double>(v167);
        const double v169 = static_cast<double>(input.m_frequency);
        const double v170 = std::log2(v169);
        const float v171 = static_cast<float>(v170);
        const float v172 = (v171 + 0xa00000p-20f);
        const double v173 = static_cast<double>(v172);
        const double v174 = (v168 * v173);
        const double v175 = (v174 + input.m_controls.m_azimuthOffset);
        const double v176 = std::floor(v175);
        const double v177 = (v175 - v176);
        const float v178 = static_cast<float>(v177);
        const double v179 = static_cast<double>(input.m_controls.m_pitchDepth[input.m_lane.m_index]);
        const bool v180 = (0x119799812dea11p-92 <= v179);
        double v182;
        if (v180)
        {
            const double v181 = static_cast<double>(input.m_controls.m_pitchDepth[input.m_lane.m_index]);
            v182 = v181;
        }
        else
        {
            v182 = 0x119799812dea11p-92;
        }

        const bool v183 = (input.m_lane.m_index < 3);
        size_t v185;
        if (v183)
        {
            const size_t v184 = (static_cast<size_t>(input.m_lane.m_index) + static_cast<size_t>(1));
            v185 = v184;
        }
        else
        {
            v185 = 0;
        }

        const double v186 = static_cast<double>(input.m_controls.m_pitchDepth[v185]);
        const bool v187 = (0x119799812dea11p-92 <= v186);
        double v192;
        if (v187)
        {
            const bool v188 = (input.m_lane.m_index < 3);
            size_t v190;
            if (v188)
            {
                const size_t v189 = (static_cast<size_t>(input.m_lane.m_index) + static_cast<size_t>(1));
                v190 = v189;
            }
            else
            {
                v190 = 0;
            }

            const double v191 = static_cast<double>(input.m_controls.m_pitchDepth[v190]);
            v192 = v191;
        }
        else
        {
            v192 = 0x119799812dea11p-92;
        }

        const bool v193 = (v182 == v192);
        const bool v194 = (v193 == true);
        float v203;
        if (v194)
        {
            const float v195 = static_cast<float>(v182);
            v203 = v195;
        }
        else
        {
            const double v196 = static_cast<double>(input.m_lane.m_fraction);
            const double v197 = (v192 / v182);
            const double v198 = std::log(v197);
            const double v199 = (v196 * v198);
            const double v200 = std::exp(v199);
            const double v201 = (v182 * v200);
            const float v202 = static_cast<float>(v201);
            v203 = v202;
        }

        const double v204 = static_cast<double>(v203);
        const double v205 = std::log(v204);
        const bool v206 = (input.m_lane.m_index < 3);
        size_t v208;
        if (v206)
        {
            const size_t v207 = (static_cast<size_t>(input.m_lane.m_index) + static_cast<size_t>(1));
            v208 = v207;
        }
        else
        {
            v208 = 0;
        }

        const float v209 = (input.m_controls.m_pitch[v208] - input.m_controls.m_pitch[input.m_lane.m_index]);
        const float v210 = (v209 * input.m_lane.m_fraction);
        const float v211 = (input.m_controls.m_pitch[input.m_lane.m_index] + v210);
        const double v212 = static_cast<double>(v211);
        const double v213 = (v205 * v212);
        const double v214 = std::exp(v213);
        const float v215 = static_cast<float>(v214);
        Output output;
        output.m_reduction = v107;
        output.m_radius = v142;
        output.m_azimuth = v178;
        output.m_pitchRatio = v215;
        return output;
    }

};
