#pragma once

// Generated from DSP.TPTSVF4Pole.Runtime.processHighPass. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "Math.hpp"

#include "ResponseFrequency.hpp"
#include "GeneratedFilterUI.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct TPTSVF4PoleHighPassGeneric
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
            Vector m_ic1;
            Vector m_ic2;
        } m_stage1;

        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
            Vector m_ic1;
            Vector m_ic2;
        } m_stage2;

    };

    struct Input
    {
        Vector m_x;
    };

    struct Output
    {
        Vector m_x;
    };

    State m_state;
    Output m_output;

    void Process(Input& input)
    {
        const Vector v0 = (input.m_x - m_state.m_stage1.m_ic2);
        const Vector v1 = (m_state.m_stage1.m_a1 * m_state.m_stage1.m_ic1);
        const Vector v2 = Vector::FusedMultiplyAdd(m_state.m_stage1.m_a2, v0, v1);
        const Vector v3 = Vector::FusedMultiplyAdd(m_state.m_stage1.m_a2, m_state.m_stage1.m_ic1, m_state.m_stage1.m_ic2);
        const Vector v4 = Vector::FusedMultiplyAdd(m_state.m_stage1.m_a3, v0, v3);
        const Vector v5 = (-m_state.m_stage1.m_k);
        const Vector v6 = Vector::FusedMultiplyAdd(v5, v2, input.m_x);
        const Vector v7 = (v6 - v4);
        const Vector v8 = (-m_state.m_stage1.m_ic1);
        const Vector v9 = Vector::FusedMultiplyAdd(v2, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v8);
        m_state.m_stage1.m_ic1 = v9;
        const Vector v10 = (-m_state.m_stage1.m_ic2);
        const Vector v11 = Vector::FusedMultiplyAdd(v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v10);
        m_state.m_stage1.m_ic2 = v11;
        const Vector v16 = (v7 - m_state.m_stage2.m_ic2);
        const Vector v17 = (m_state.m_stage2.m_a1 * m_state.m_stage2.m_ic1);
        const Vector v18 = Vector::FusedMultiplyAdd(m_state.m_stage2.m_a2, v16, v17);
        const Vector v19 = Vector::FusedMultiplyAdd(m_state.m_stage2.m_a2, m_state.m_stage2.m_ic1, m_state.m_stage2.m_ic2);
        const Vector v20 = Vector::FusedMultiplyAdd(m_state.m_stage2.m_a3, v16, v19);
        const Vector v21 = (-m_state.m_stage2.m_k);
        const Vector v22 = Vector::FusedMultiplyAdd(v21, v18, v7);
        const Vector v23 = (v22 - v20);
        m_output.m_x = v23;
        const Vector v24 = (-m_state.m_stage2.m_ic1);
        const Vector v25 = Vector::FusedMultiplyAdd(v18, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v24);
        m_state.m_stage2.m_ic1 = v25;
        const Vector v26 = (-m_state.m_stage2.m_ic2);
        const Vector v27 = Vector::FusedMultiplyAdd(v20, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v26);
        m_state.m_stage2.m_ic2 = v27;
    }

    // Response generated from DSP.TPTSVF4Pole.Runtime.Snapshot.highPassMagnitudeSquared.
    //

    using Frequency = ::ResponseFrequencyGeneric<Vector>;

    struct Snapshot
    {
        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
        } m_stage1;

        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
        } m_stage2;

    };

    static Vector MagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const Vector v0 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v3 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a1);
        const Vector v4 = Vector::FusedMultiplyAdd(v3, snapshot.m_stage1.m_a3, v0);
        const Vector v14 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v15 = (v4 * v14);
        const Vector v16 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v21 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a3);
        const Vector v22 = Vector::FusedMultiplyAdd(snapshot.m_stage1.m_a1, v21, v16);
        const Vector v30 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v31 = (v22 * v30);
        const Vector v32 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v33 = (-v31);
        const Vector v34 = (-v31);
        const Vector v35 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v36 = (-v35);
        const Vector v37 = Vector::FusedMultiplyAdd(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v36);
        const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a1);
        const Vector v43 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a3);
        const Vector v44 = (v42 * v43);
        const Vector v45 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const Vector v46 = (v44 + v45);
        const Vector v47 = (v35 + v35);
        const Vector v48 = (v46 - v47);
        const Vector v49 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v37);
        const Vector v50 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_stage1.m_a2);
        const Vector v51 = (v49 + v50);
        const Vector v52 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const Vector v53 = (v48 - v52);
        const Vector v54 = (v53 - v37);
        const Vector v55 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v54);
        const Vector v56 = (v51 + v55);
        const Vector v57 = (v56 * v32);
        const Vector v58 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v59 = (-v58);
        const Vector v60 = Vector::FusedMultiplyAdd(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v59);
        const Vector v65 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a1);
        const Vector v66 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a3);
        const Vector v67 = (v65 * v66);
        const Vector v68 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const Vector v69 = (v67 + v68);
        const Vector v70 = (v58 + v58);
        const Vector v71 = (v69 - v70);
        const Vector v72 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v60);
        const Vector v73 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_stage1.m_a2);
        const Vector v74 = (v72 + v73);
        const Vector v75 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const Vector v76 = (v71 - v75);
        const Vector v77 = (v76 - v60);
        const Vector v78 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v77);
        const Vector v79 = (v74 + v78);
        const Vector v80 = (v79 * v32);
        const Vector v81 = (v57 * v80);
        const Vector v82 = Vector::FusedMultiplyAdd(v33, v34, v81);
        const Vector v83 = (-v31);
        const Vector v84 = (-v31);
        const Vector v85 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v86 = (-v85);
        const Vector v87 = Vector::FusedMultiplyAdd(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v86);
        const Vector v92 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a1);
        const Vector v93 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a3);
        const Vector v94 = (v92 * v93);
        const Vector v95 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const Vector v96 = (v94 + v95);
        const Vector v97 = (v85 + v85);
        const Vector v98 = (v96 - v97);
        const Vector v99 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v87);
        const Vector v100 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_stage1.m_a2);
        const Vector v101 = (v99 + v100);
        const Vector v102 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const Vector v103 = (v98 - v102);
        const Vector v104 = (v103 - v87);
        const Vector v105 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v104);
        const Vector v106 = (v101 + v105);
        const Vector v107 = (v106 * v32);
        const Vector v108 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v109 = (-v108);
        const Vector v110 = Vector::FusedMultiplyAdd(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v109);
        const Vector v115 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a1);
        const Vector v116 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a3);
        const Vector v117 = (v115 * v116);
        const Vector v118 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const Vector v119 = (v117 + v118);
        const Vector v120 = (v108 + v108);
        const Vector v121 = (v119 - v120);
        const Vector v122 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v110);
        const Vector v123 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_stage1.m_a2);
        const Vector v124 = (v122 + v123);
        const Vector v125 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const Vector v126 = (v121 - v125);
        const Vector v127 = (v126 - v110);
        const Vector v128 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v127);
        const Vector v129 = (v124 + v128);
        const Vector v130 = (v129 * v32);
        const Vector v131 = (v107 * v130);
        const Vector v132 = Vector::FusedMultiplyAdd(v83, v84, v131);
        const Vector v133 = (v15 - v31);
        const Vector v134 = (v15 - v31);
        const Vector v135 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v142 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a1);
        const Vector v143 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a3);
        const Vector v144 = (v142 * v143);
        const Vector v145 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const Vector v146 = (v144 + v145);
        const Vector v147 = (v135 + v135);
        const Vector v148 = (v146 - v147);
        const Vector v149 = (v148 * v32);
        const Vector v150 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v157 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a1);
        const Vector v158 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a3);
        const Vector v159 = (v157 * v158);
        const Vector v160 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const Vector v161 = (v159 + v160);
        const Vector v162 = (v150 + v150);
        const Vector v163 = (v161 - v162);
        const Vector v164 = (v163 * v32);
        const Vector v165 = (v149 * v164);
        const Vector v166 = Vector::FusedMultiplyAdd(v133, v134, v165);
        const Vector v167 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v132, v166, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v168 = (v82 / v167);
        const Vector v169 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v172 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v173 = Vector::FusedMultiplyAdd(v172, snapshot.m_stage2.m_a3, v169);
        const Vector v183 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v184 = (v173 * v183);
        const Vector v185 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v190 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v191 = Vector::FusedMultiplyAdd(snapshot.m_stage2.m_a1, v190, v185);
        const Vector v199 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v200 = (v191 * v199);
        const Vector v201 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v202 = (-v200);
        const Vector v203 = (-v200);
        const Vector v204 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v205 = (-v204);
        const Vector v206 = Vector::FusedMultiplyAdd(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v205);
        const Vector v211 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v212 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v213 = (v211 * v212);
        const Vector v214 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const Vector v215 = (v213 + v214);
        const Vector v216 = (v204 + v204);
        const Vector v217 = (v215 - v216);
        const Vector v218 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v206);
        const Vector v219 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_stage2.m_a2);
        const Vector v220 = (v218 + v219);
        const Vector v221 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const Vector v222 = (v217 - v221);
        const Vector v223 = (v222 - v206);
        const Vector v224 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v223);
        const Vector v225 = (v220 + v224);
        const Vector v226 = (v225 * v201);
        const Vector v227 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v228 = (-v227);
        const Vector v229 = Vector::FusedMultiplyAdd(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v228);
        const Vector v234 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v235 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v236 = (v234 * v235);
        const Vector v237 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const Vector v238 = (v236 + v237);
        const Vector v239 = (v227 + v227);
        const Vector v240 = (v238 - v239);
        const Vector v241 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v229);
        const Vector v242 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_stage2.m_a2);
        const Vector v243 = (v241 + v242);
        const Vector v244 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const Vector v245 = (v240 - v244);
        const Vector v246 = (v245 - v229);
        const Vector v247 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v246);
        const Vector v248 = (v243 + v247);
        const Vector v249 = (v248 * v201);
        const Vector v250 = (v226 * v249);
        const Vector v251 = Vector::FusedMultiplyAdd(v202, v203, v250);
        const Vector v252 = (-v200);
        const Vector v253 = (-v200);
        const Vector v254 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v255 = (-v254);
        const Vector v256 = Vector::FusedMultiplyAdd(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v255);
        const Vector v261 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v262 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v263 = (v261 * v262);
        const Vector v264 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const Vector v265 = (v263 + v264);
        const Vector v266 = (v254 + v254);
        const Vector v267 = (v265 - v266);
        const Vector v268 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v256);
        const Vector v269 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_stage2.m_a2);
        const Vector v270 = (v268 + v269);
        const Vector v271 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const Vector v272 = (v267 - v271);
        const Vector v273 = (v272 - v256);
        const Vector v274 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v273);
        const Vector v275 = (v270 + v274);
        const Vector v276 = (v275 * v201);
        const Vector v277 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v278 = (-v277);
        const Vector v279 = Vector::FusedMultiplyAdd(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v278);
        const Vector v284 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v285 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v286 = (v284 * v285);
        const Vector v287 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const Vector v288 = (v286 + v287);
        const Vector v289 = (v277 + v277);
        const Vector v290 = (v288 - v289);
        const Vector v291 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v279);
        const Vector v292 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_stage2.m_a2);
        const Vector v293 = (v291 + v292);
        const Vector v294 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const Vector v295 = (v290 - v294);
        const Vector v296 = (v295 - v279);
        const Vector v297 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v296);
        const Vector v298 = (v293 + v297);
        const Vector v299 = (v298 * v201);
        const Vector v300 = (v276 * v299);
        const Vector v301 = Vector::FusedMultiplyAdd(v252, v253, v300);
        const Vector v302 = (v184 - v200);
        const Vector v303 = (v184 - v200);
        const Vector v304 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v311 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v312 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v313 = (v311 * v312);
        const Vector v314 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const Vector v315 = (v313 + v314);
        const Vector v316 = (v304 + v304);
        const Vector v317 = (v315 - v316);
        const Vector v318 = (v317 * v201);
        const Vector v319 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v326 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v327 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v328 = (v326 * v327);
        const Vector v329 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const Vector v330 = (v328 + v329);
        const Vector v331 = (v319 + v319);
        const Vector v332 = (v330 - v331);
        const Vector v333 = (v332 * v201);
        const Vector v334 = (v318 * v333);
        const Vector v335 = Vector::FusedMultiplyAdd(v302, v303, v334);
        const Vector v336 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v301, v335, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v337 = (v251 / v336);
        const Vector v338 = (v168 * v337);
        return v338;
    }

    struct PreparedResponse
    {
        struct
        {
            Vector m_dc;
            Vector m_nyquist;
            Vector m_middle;
            Vector m_imaginary;
        } m_stage1;

        struct
        {
            Vector m_dc;
            Vector m_nyquist;
            Vector m_middle;
            Vector m_imaginary;
        } m_stage2;

    };

    static PreparedResponse PrepareResponse(const Snapshot& input)
    {
        const Vector v0 = (input.m_stage1.m_a2 * input.m_stage1.m_a2);
        const Vector v1 = (-v0);
        const Vector v2 = Vector::FusedMultiplyAdd(input.m_stage1.m_a1, input.m_stage1.m_a3, v1);
        const Vector v3 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_stage1.m_a1);
        const Vector v4 = Vector::FusedMultiplyAdd(v3, input.m_stage1.m_a3, v0);
        const Vector v5 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_stage1.m_a3);
        const Vector v6 = Vector::FusedMultiplyAdd(input.m_stage1.m_a1, v5, v0);
        const Vector v7 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_stage1.m_a1);
        const Vector v8 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_stage1.m_a3);
        const Vector v9 = (v7 * v8);
        const Vector v10 = (input.m_stage1.m_a1 * input.m_stage1.m_a3);
        const Vector v11 = (v9 + v10);
        const Vector v12 = (v0 + v0);
        const Vector v13 = (v11 - v12);
        const Vector v14 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v2);
        const Vector v15 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * input.m_stage1.m_a2);
        const Vector v16 = (v14 + v15);
        const Vector v17 = (input.m_stage1.m_k * input.m_stage1.m_a2);
        const Vector v18 = (v13 - v17);
        const Vector v19 = (v18 - v2);
        const Vector v20 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v19);
        const Vector v21 = (v16 + v20);
        const Vector v22 = (input.m_stage2.m_a2 * input.m_stage2.m_a2);
        const Vector v23 = (-v22);
        const Vector v24 = Vector::FusedMultiplyAdd(input.m_stage2.m_a1, input.m_stage2.m_a3, v23);
        const Vector v25 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_stage2.m_a1);
        const Vector v26 = Vector::FusedMultiplyAdd(v25, input.m_stage2.m_a3, v22);
        const Vector v27 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_stage2.m_a3);
        const Vector v28 = Vector::FusedMultiplyAdd(input.m_stage2.m_a1, v27, v22);
        const Vector v29 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_stage2.m_a1);
        const Vector v30 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_stage2.m_a3);
        const Vector v31 = (v29 * v30);
        const Vector v32 = (input.m_stage2.m_a1 * input.m_stage2.m_a3);
        const Vector v33 = (v31 + v32);
        const Vector v34 = (v22 + v22);
        const Vector v35 = (v33 - v34);
        const Vector v36 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v24);
        const Vector v37 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * input.m_stage2.m_a2);
        const Vector v38 = (v36 + v37);
        const Vector v39 = (input.m_stage2.m_k * input.m_stage2.m_a2);
        const Vector v40 = (v35 - v39);
        const Vector v41 = (v40 - v24);
        const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v41);
        const Vector v43 = (v38 + v42);
        PreparedResponse result{};
        result.m_stage1.m_dc = v4;
        result.m_stage1.m_nyquist = v6;
        result.m_stage1.m_middle = v13;
        result.m_stage1.m_imaginary = v21;
        result.m_stage2.m_dc = v26;
        result.m_stage2.m_nyquist = v28;
        result.m_stage2.m_middle = v35;
        result.m_stage2.m_imaginary = v43;
        return result;
    }

    static Vector MagnitudeSquaredPrepared(const PreparedResponse& snapshot, const Frequency& input)
    {
        const Vector v0 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v1 = (snapshot.m_stage1.m_dc * v0);
        const Vector v2 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v3 = (snapshot.m_stage1.m_nyquist * v2);
        const Vector v4 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v5 = (-v3);
        const Vector v6 = (-v3);
        const Vector v7 = (snapshot.m_stage1.m_imaginary * v4);
        const Vector v8 = (snapshot.m_stage1.m_imaginary * v4);
        const Vector v9 = (v7 * v8);
        const Vector v10 = Vector::FusedMultiplyAdd(v5, v6, v9);
        const Vector v11 = (-v3);
        const Vector v12 = (-v3);
        const Vector v13 = (snapshot.m_stage1.m_imaginary * v4);
        const Vector v14 = (snapshot.m_stage1.m_imaginary * v4);
        const Vector v15 = (v13 * v14);
        const Vector v16 = Vector::FusedMultiplyAdd(v11, v12, v15);
        const Vector v17 = (v1 - v3);
        const Vector v18 = (v1 - v3);
        const Vector v19 = (snapshot.m_stage1.m_middle * v4);
        const Vector v20 = (snapshot.m_stage1.m_middle * v4);
        const Vector v21 = (v19 * v20);
        const Vector v22 = Vector::FusedMultiplyAdd(v17, v18, v21);
        const Vector v23 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v16, v22, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v24 = (v10 / v23);
        const Vector v25 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v26 = (snapshot.m_stage2.m_dc * v25);
        const Vector v27 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v28 = (snapshot.m_stage2.m_nyquist * v27);
        const Vector v29 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v30 = (-v28);
        const Vector v31 = (-v28);
        const Vector v32 = (snapshot.m_stage2.m_imaginary * v29);
        const Vector v33 = (snapshot.m_stage2.m_imaginary * v29);
        const Vector v34 = (v32 * v33);
        const Vector v35 = Vector::FusedMultiplyAdd(v30, v31, v34);
        const Vector v36 = (-v28);
        const Vector v37 = (-v28);
        const Vector v38 = (snapshot.m_stage2.m_imaginary * v29);
        const Vector v39 = (snapshot.m_stage2.m_imaginary * v29);
        const Vector v40 = (v38 * v39);
        const Vector v41 = Vector::FusedMultiplyAdd(v36, v37, v40);
        const Vector v42 = (v26 - v28);
        const Vector v43 = (v26 - v28);
        const Vector v44 = (snapshot.m_stage2.m_middle * v29);
        const Vector v45 = (snapshot.m_stage2.m_middle * v29);
        const Vector v46 = (v44 * v45);
        const Vector v47 = Vector::FusedMultiplyAdd(v42, v43, v46);
        const Vector v48 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v41, v47, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v49 = (v35 / v48);
        const Vector v50 = (v24 * v49);
        return v50;
    }

    // Coefficients generated from DSP.TPTSVF4Pole.Runtime.tuneCertified.
    //

    struct LogicalSpec
    {
        struct
        {
            Vector m_cutoff;
            Vector m_q;
        } m_stage1;

        struct
        {
            Vector m_cutoff;
            Vector m_q;
        } m_stage2;

    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const Vector v0 = Math4096::TanPi(spec.m_stage1.m_cutoff);
        const Vector v1 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / spec.m_stage1.m_q);
        const Vector v6 = (v0 + v1);
        const Vector v7 = Vector::FusedMultiplyAdd(v0, v6, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v8 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v7);
        const Vector v10 = (v0 + v1);
        const Vector v11 = Vector::FusedMultiplyAdd(v0, v10, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v12 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v11);
        const Vector v13 = (v0 * v12);
        const Vector v14 = (v0 + v1);
        const Vector v15 = Vector::FusedMultiplyAdd(v0, v14, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v16 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v15);
        const Vector v17 = (v0 * v16);
        const Vector v18 = (v0 * v17);
        const Vector v27 = Math4096::TanPi(spec.m_stage2.m_cutoff);
        const Vector v28 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / spec.m_stage2.m_q);
        const Vector v33 = (v27 + v28);
        const Vector v34 = Vector::FusedMultiplyAdd(v27, v33, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v35 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v34);
        const Vector v37 = (v27 + v28);
        const Vector v38 = Vector::FusedMultiplyAdd(v27, v37, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v39 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v38);
        const Vector v40 = (v27 * v39);
        const Vector v41 = (v27 + v28);
        const Vector v42 = Vector::FusedMultiplyAdd(v27, v41, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v43 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v42);
        const Vector v44 = (v27 * v43);
        const Vector v45 = (v27 * v44);
        m_state.m_stage1.m_k = v1;
        m_state.m_stage1.m_a1 = v8;
        m_state.m_stage1.m_a2 = v13;
        m_state.m_stage1.m_a3 = v18;
        m_state.m_stage2.m_k = v28;
        m_state.m_stage2.m_a1 = v35;
        m_state.m_stage2.m_a2 = v40;
        m_state.m_stage2.m_a3 = v45;
    }

    // Snapshot generated from DSP.TPTSVF4Pole.Runtime.snapshot.
    //

    Snapshot MakeSnapshot() const
    {
        Snapshot result{};
        result.m_stage1.m_k = m_state.m_stage1.m_k;
        result.m_stage1.m_a1 = m_state.m_stage1.m_a1;
        result.m_stage1.m_a2 = m_state.m_stage1.m_a2;
        result.m_stage1.m_a3 = m_state.m_stage1.m_a3;
        result.m_stage2.m_k = m_state.m_stage2.m_k;
        result.m_stage2.m_a1 = m_state.m_stage2.m_a1;
        result.m_stage2.m_a2 = m_state.m_stage2.m_a2;
        result.m_stage2.m_a3 = m_state.m_stage2.m_a3;
        return result;
    }

    using NumberType = Number;
    static constexpr size_t x_numChannels = Size;

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVF4PoleHighPassGeneric<Number, Size>, &TPTSVF4PoleHighPassGeneric<Number, Size>::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
