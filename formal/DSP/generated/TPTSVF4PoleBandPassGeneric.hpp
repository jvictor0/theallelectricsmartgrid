#pragma once

// Generated from DSP.TPTSVF4Pole.Runtime.processBandPass. Do not edit.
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
struct TPTSVF4PoleBandPassGeneric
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
        const Vector v8 = (-m_state.m_stage1.m_ic1);
        const Vector v9 = Vector::FusedMultiplyAdd(v2, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v8);
        m_state.m_stage1.m_ic1 = v9;
        const Vector v10 = (-m_state.m_stage1.m_ic2);
        const Vector v11 = Vector::FusedMultiplyAdd(v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v10);
        m_state.m_stage1.m_ic2 = v11;
        const Vector v16 = (v2 - m_state.m_stage2.m_ic2);
        const Vector v17 = (m_state.m_stage2.m_a1 * m_state.m_stage2.m_ic1);
        const Vector v18 = Vector::FusedMultiplyAdd(m_state.m_stage2.m_a2, v16, v17);
        const Vector v19 = Vector::FusedMultiplyAdd(m_state.m_stage2.m_a2, m_state.m_stage2.m_ic1, m_state.m_stage2.m_ic2);
        const Vector v20 = Vector::FusedMultiplyAdd(m_state.m_stage2.m_a3, v16, v19);
        const Vector v24 = (-m_state.m_stage2.m_ic1);
        const Vector v25 = Vector::FusedMultiplyAdd(v18, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v24);
        m_state.m_stage2.m_ic1 = v25;
        m_output.m_x = v18;
        const Vector v26 = (-m_state.m_stage2.m_ic2);
        const Vector v27 = Vector::FusedMultiplyAdd(v20, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v26);
        m_state.m_stage2.m_ic2 = v27;
    }

    // Response generated from DSP.TPTSVF4Pole.Runtime.Snapshot.bandPassMagnitudeSquared.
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
        const Vector v33 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v34 = (-v33);
        const Vector v35 = Vector::FusedMultiplyAdd(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v34);
        const Vector v40 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a1);
        const Vector v41 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a3);
        const Vector v42 = (v40 * v41);
        const Vector v43 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const Vector v44 = (v42 + v43);
        const Vector v45 = (v33 + v33);
        const Vector v46 = (v44 - v45);
        const Vector v47 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v35);
        const Vector v48 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * snapshot.m_stage1.m_a2);
        const Vector v49 = (v47 + v48);
        const Vector v50 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const Vector v51 = (v46 - v50);
        const Vector v52 = (v51 - v35);
        const Vector v53 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v52);
        const Vector v54 = (v49 + v53);
        const Vector v55 = (v54 * v32);
        const Vector v56 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v57 = (-v56);
        const Vector v58 = Vector::FusedMultiplyAdd(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v57);
        const Vector v63 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a1);
        const Vector v64 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a3);
        const Vector v65 = (v63 * v64);
        const Vector v66 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const Vector v67 = (v65 + v66);
        const Vector v68 = (v56 + v56);
        const Vector v69 = (v67 - v68);
        const Vector v70 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v58);
        const Vector v71 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * snapshot.m_stage1.m_a2);
        const Vector v72 = (v70 + v71);
        const Vector v73 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const Vector v74 = (v69 - v73);
        const Vector v75 = (v74 - v58);
        const Vector v76 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v75);
        const Vector v77 = (v72 + v76);
        const Vector v78 = (v77 * v32);
        const Vector v79 = (v55 * v78);
        const Vector v80 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v79);
        const Vector v81 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v82 = (-v81);
        const Vector v83 = Vector::FusedMultiplyAdd(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v82);
        const Vector v88 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a1);
        const Vector v89 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a3);
        const Vector v90 = (v88 * v89);
        const Vector v91 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const Vector v92 = (v90 + v91);
        const Vector v93 = (v81 + v81);
        const Vector v94 = (v92 - v93);
        const Vector v95 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v83);
        const Vector v96 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * snapshot.m_stage1.m_a2);
        const Vector v97 = (v95 + v96);
        const Vector v98 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const Vector v99 = (v94 - v98);
        const Vector v100 = (v99 - v83);
        const Vector v101 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v100);
        const Vector v102 = (v97 + v101);
        const Vector v103 = (v102 * v32);
        const Vector v104 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v105 = (-v104);
        const Vector v106 = Vector::FusedMultiplyAdd(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v105);
        const Vector v111 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a1);
        const Vector v112 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a3);
        const Vector v113 = (v111 * v112);
        const Vector v114 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const Vector v115 = (v113 + v114);
        const Vector v116 = (v104 + v104);
        const Vector v117 = (v115 - v116);
        const Vector v118 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v106);
        const Vector v119 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * snapshot.m_stage1.m_a2);
        const Vector v120 = (v118 + v119);
        const Vector v121 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const Vector v122 = (v117 - v121);
        const Vector v123 = (v122 - v106);
        const Vector v124 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v123);
        const Vector v125 = (v120 + v124);
        const Vector v126 = (v125 * v32);
        const Vector v127 = (v103 * v126);
        const Vector v128 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v127);
        const Vector v129 = (v15 - v31);
        const Vector v130 = (v15 - v31);
        const Vector v131 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v138 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a1);
        const Vector v139 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a3);
        const Vector v140 = (v138 * v139);
        const Vector v141 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const Vector v142 = (v140 + v141);
        const Vector v143 = (v131 + v131);
        const Vector v144 = (v142 - v143);
        const Vector v145 = (v144 * v32);
        const Vector v146 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const Vector v153 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a1);
        const Vector v154 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage1.m_a3);
        const Vector v155 = (v153 * v154);
        const Vector v156 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const Vector v157 = (v155 + v156);
        const Vector v158 = (v146 + v146);
        const Vector v159 = (v157 - v158);
        const Vector v160 = (v159 * v32);
        const Vector v161 = (v145 * v160);
        const Vector v162 = Vector::FusedMultiplyAdd(v129, v130, v161);
        const Vector v163 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v128, v162, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v164 = (v80 / v163);
        const Vector v165 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v168 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v169 = Vector::FusedMultiplyAdd(v168, snapshot.m_stage2.m_a3, v165);
        const Vector v179 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v180 = (v169 * v179);
        const Vector v181 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v186 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v187 = Vector::FusedMultiplyAdd(snapshot.m_stage2.m_a1, v186, v181);
        const Vector v195 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v196 = (v187 * v195);
        const Vector v197 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v198 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v199 = (-v198);
        const Vector v200 = Vector::FusedMultiplyAdd(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v199);
        const Vector v205 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v206 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v207 = (v205 * v206);
        const Vector v208 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const Vector v209 = (v207 + v208);
        const Vector v210 = (v198 + v198);
        const Vector v211 = (v209 - v210);
        const Vector v212 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v200);
        const Vector v213 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * snapshot.m_stage2.m_a2);
        const Vector v214 = (v212 + v213);
        const Vector v215 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const Vector v216 = (v211 - v215);
        const Vector v217 = (v216 - v200);
        const Vector v218 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v217);
        const Vector v219 = (v214 + v218);
        const Vector v220 = (v219 * v197);
        const Vector v221 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v222 = (-v221);
        const Vector v223 = Vector::FusedMultiplyAdd(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v222);
        const Vector v228 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v229 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v230 = (v228 * v229);
        const Vector v231 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const Vector v232 = (v230 + v231);
        const Vector v233 = (v221 + v221);
        const Vector v234 = (v232 - v233);
        const Vector v235 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v223);
        const Vector v236 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * snapshot.m_stage2.m_a2);
        const Vector v237 = (v235 + v236);
        const Vector v238 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const Vector v239 = (v234 - v238);
        const Vector v240 = (v239 - v223);
        const Vector v241 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v240);
        const Vector v242 = (v237 + v241);
        const Vector v243 = (v242 * v197);
        const Vector v244 = (v220 * v243);
        const Vector v245 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v244);
        const Vector v246 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v247 = (-v246);
        const Vector v248 = Vector::FusedMultiplyAdd(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v247);
        const Vector v253 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v254 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v255 = (v253 * v254);
        const Vector v256 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const Vector v257 = (v255 + v256);
        const Vector v258 = (v246 + v246);
        const Vector v259 = (v257 - v258);
        const Vector v260 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v248);
        const Vector v261 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * snapshot.m_stage2.m_a2);
        const Vector v262 = (v260 + v261);
        const Vector v263 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const Vector v264 = (v259 - v263);
        const Vector v265 = (v264 - v248);
        const Vector v266 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v265);
        const Vector v267 = (v262 + v266);
        const Vector v268 = (v267 * v197);
        const Vector v269 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v270 = (-v269);
        const Vector v271 = Vector::FusedMultiplyAdd(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v270);
        const Vector v276 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v277 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v278 = (v276 * v277);
        const Vector v279 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const Vector v280 = (v278 + v279);
        const Vector v281 = (v269 + v269);
        const Vector v282 = (v280 - v281);
        const Vector v283 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v271);
        const Vector v284 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * snapshot.m_stage2.m_a2);
        const Vector v285 = (v283 + v284);
        const Vector v286 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const Vector v287 = (v282 - v286);
        const Vector v288 = (v287 - v271);
        const Vector v289 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v288);
        const Vector v290 = (v285 + v289);
        const Vector v291 = (v290 * v197);
        const Vector v292 = (v268 * v291);
        const Vector v293 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v292);
        const Vector v294 = (v180 - v196);
        const Vector v295 = (v180 - v196);
        const Vector v296 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v303 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v304 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v305 = (v303 * v304);
        const Vector v306 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const Vector v307 = (v305 + v306);
        const Vector v308 = (v296 + v296);
        const Vector v309 = (v307 - v308);
        const Vector v310 = (v309 * v197);
        const Vector v311 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const Vector v318 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a1);
        const Vector v319 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_stage2.m_a3);
        const Vector v320 = (v318 * v319);
        const Vector v321 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const Vector v322 = (v320 + v321);
        const Vector v323 = (v311 + v311);
        const Vector v324 = (v322 - v323);
        const Vector v325 = (v324 * v197);
        const Vector v326 = (v310 * v325);
        const Vector v327 = Vector::FusedMultiplyAdd(v294, v295, v326);
        const Vector v328 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v293, v327, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v329 = (v245 / v328);
        const Vector v330 = (v164 * v329);
        return v330;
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
        const Vector v15 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * input.m_stage1.m_a2);
        const Vector v16 = (v14 + v15);
        const Vector v17 = (input.m_stage1.m_k * input.m_stage1.m_a2);
        const Vector v18 = (v13 - v17);
        const Vector v19 = (v18 - v2);
        const Vector v20 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v19);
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
        const Vector v37 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * input.m_stage2.m_a2);
        const Vector v38 = (v36 + v37);
        const Vector v39 = (input.m_stage2.m_k * input.m_stage2.m_a2);
        const Vector v40 = (v35 - v39);
        const Vector v41 = (v40 - v24);
        const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v41);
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
        const Vector v5 = (snapshot.m_stage1.m_imaginary * v4);
        const Vector v6 = (snapshot.m_stage1.m_imaginary * v4);
        const Vector v7 = (v5 * v6);
        const Vector v8 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v7);
        const Vector v9 = (snapshot.m_stage1.m_imaginary * v4);
        const Vector v10 = (snapshot.m_stage1.m_imaginary * v4);
        const Vector v11 = (v9 * v10);
        const Vector v12 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v11);
        const Vector v13 = (v1 - v3);
        const Vector v14 = (v1 - v3);
        const Vector v15 = (snapshot.m_stage1.m_middle * v4);
        const Vector v16 = (snapshot.m_stage1.m_middle * v4);
        const Vector v17 = (v15 * v16);
        const Vector v18 = Vector::FusedMultiplyAdd(v13, v14, v17);
        const Vector v19 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v12, v18, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v20 = (v8 / v19);
        const Vector v21 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v22 = (snapshot.m_stage2.m_dc * v21);
        const Vector v23 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v24 = (snapshot.m_stage2.m_nyquist * v23);
        const Vector v25 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v26 = (snapshot.m_stage2.m_imaginary * v25);
        const Vector v27 = (snapshot.m_stage2.m_imaginary * v25);
        const Vector v28 = (v26 * v27);
        const Vector v29 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v28);
        const Vector v30 = (snapshot.m_stage2.m_imaginary * v25);
        const Vector v31 = (snapshot.m_stage2.m_imaginary * v25);
        const Vector v32 = (v30 * v31);
        const Vector v33 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v32);
        const Vector v34 = (v22 - v24);
        const Vector v35 = (v22 - v24);
        const Vector v36 = (snapshot.m_stage2.m_middle * v25);
        const Vector v37 = (snapshot.m_stage2.m_middle * v25);
        const Vector v38 = (v36 * v37);
        const Vector v39 = Vector::FusedMultiplyAdd(v34, v35, v38);
        const Vector v40 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v33, v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v41 = (v29 / v40);
        const Vector v42 = (v20 * v41);
        return v42;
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

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVF4PoleBandPassGeneric<Number, Size>, &TPTSVF4PoleBandPassGeneric<Number, Size>::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
