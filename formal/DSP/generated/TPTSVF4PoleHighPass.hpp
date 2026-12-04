#pragma once

// Generated from DSP.TPTSVF4Pole.Runtime.processHighPassFloat. Do not edit.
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
struct TPTSVF4PoleHighPass
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            double m_k;
            double m_a1;
            double m_a2;
            double m_a3;
            double m_ic1;
            double m_ic2;
        } m_stage1;

        struct
        {
            double m_k;
            double m_a1;
            double m_a2;
            double m_a3;
            double m_ic1;
            double m_ic2;
        } m_stage2;

    };

    struct Input
    {
        double m_x;
    };

    struct Output
    {
        double m_x;
    };

    State m_state;
    Output m_output;

    void Process(Input& input)
    {
        const double v0 = (input.m_x - m_state.m_stage1.m_ic2);
        const double v1 = (m_state.m_stage1.m_a1 * m_state.m_stage1.m_ic1);
        const double v2 = std::fma(m_state.m_stage1.m_a2, v0, v1);
        const double v3 = std::fma(m_state.m_stage1.m_a2, m_state.m_stage1.m_ic1, m_state.m_stage1.m_ic2);
        const double v4 = std::fma(m_state.m_stage1.m_a3, v0, v3);
        const double v5 = (-m_state.m_stage1.m_k);
        const double v6 = std::fma(v5, v2, input.m_x);
        const double v7 = (v6 - v4);
        const double v8 = (-m_state.m_stage1.m_ic1);
        const double v9 = std::fma(v2, 0x10000000000000p-51, v8);
        m_state.m_stage1.m_ic1 = v9;
        const double v10 = (-m_state.m_stage1.m_ic2);
        const double v11 = std::fma(v4, 0x10000000000000p-51, v10);
        m_state.m_stage1.m_ic2 = v11;
        const double v16 = (v7 - m_state.m_stage2.m_ic2);
        const double v17 = (m_state.m_stage2.m_a1 * m_state.m_stage2.m_ic1);
        const double v18 = std::fma(m_state.m_stage2.m_a2, v16, v17);
        const double v19 = std::fma(m_state.m_stage2.m_a2, m_state.m_stage2.m_ic1, m_state.m_stage2.m_ic2);
        const double v20 = std::fma(m_state.m_stage2.m_a3, v16, v19);
        const double v21 = (-m_state.m_stage2.m_k);
        const double v22 = std::fma(v21, v18, v7);
        const double v23 = (v22 - v20);
        m_output.m_x = v23;
        const double v24 = (-m_state.m_stage2.m_ic1);
        const double v25 = std::fma(v18, 0x10000000000000p-51, v24);
        m_state.m_stage2.m_ic1 = v25;
        const double v26 = (-m_state.m_stage2.m_ic2);
        const double v27 = std::fma(v20, 0x10000000000000p-51, v26);
        m_state.m_stage2.m_ic2 = v27;
    }

    // Response generated from DSP.TPTSVF4Pole.Runtime.Snapshot.highPassMagnitudeSquaredFloat.
    //

    using Frequency = ::ResponseFrequencyGeneric<double>;

    struct Snapshot
    {
        struct
        {
            double m_k;
            double m_a1;
            double m_a2;
            double m_a3;
        } m_stage1;

        struct
        {
            double m_k;
            double m_a1;
            double m_a2;
            double m_a3;
        } m_stage2;

    };

    static double MagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const double v0 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const double v3 = (1.0 - snapshot.m_stage1.m_a1);
        const double v4 = std::fma(v3, snapshot.m_stage1.m_a3, v0);
        const double v14 = (input.m_cosHalf * input.m_cosHalf);
        const double v15 = (v4 * v14);
        const double v16 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const double v21 = (1.0 - snapshot.m_stage1.m_a3);
        const double v22 = std::fma(snapshot.m_stage1.m_a1, v21, v16);
        const double v30 = (input.m_sinHalf * input.m_sinHalf);
        const double v31 = (v22 * v30);
        const double v32 = (input.m_sinHalf * input.m_cosHalf);
        const double v33 = (-v31);
        const double v34 = (-v31);
        const double v35 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const double v36 = (-v35);
        const double v37 = std::fma(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v36);
        const double v42 = (1.0 - snapshot.m_stage1.m_a1);
        const double v43 = (1.0 - snapshot.m_stage1.m_a3);
        const double v44 = (v42 * v43);
        const double v45 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const double v46 = (v44 + v45);
        const double v47 = (v35 + v35);
        const double v48 = (v46 - v47);
        const double v49 = (0.0 * v37);
        const double v50 = (0.0 * snapshot.m_stage1.m_a2);
        const double v51 = (v49 + v50);
        const double v52 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const double v53 = (v48 - v52);
        const double v54 = (v53 - v37);
        const double v55 = (1.0 * v54);
        const double v56 = (v51 + v55);
        const double v57 = (v56 * v32);
        const double v58 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const double v59 = (-v58);
        const double v60 = std::fma(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v59);
        const double v65 = (1.0 - snapshot.m_stage1.m_a1);
        const double v66 = (1.0 - snapshot.m_stage1.m_a3);
        const double v67 = (v65 * v66);
        const double v68 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const double v69 = (v67 + v68);
        const double v70 = (v58 + v58);
        const double v71 = (v69 - v70);
        const double v72 = (0.0 * v60);
        const double v73 = (0.0 * snapshot.m_stage1.m_a2);
        const double v74 = (v72 + v73);
        const double v75 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const double v76 = (v71 - v75);
        const double v77 = (v76 - v60);
        const double v78 = (1.0 * v77);
        const double v79 = (v74 + v78);
        const double v80 = (v79 * v32);
        const double v81 = (v57 * v80);
        const double v82 = std::fma(v33, v34, v81);
        const double v83 = (-v31);
        const double v84 = (-v31);
        const double v85 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const double v86 = (-v85);
        const double v87 = std::fma(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v86);
        const double v92 = (1.0 - snapshot.m_stage1.m_a1);
        const double v93 = (1.0 - snapshot.m_stage1.m_a3);
        const double v94 = (v92 * v93);
        const double v95 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const double v96 = (v94 + v95);
        const double v97 = (v85 + v85);
        const double v98 = (v96 - v97);
        const double v99 = (0.0 * v87);
        const double v100 = (0.0 * snapshot.m_stage1.m_a2);
        const double v101 = (v99 + v100);
        const double v102 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const double v103 = (v98 - v102);
        const double v104 = (v103 - v87);
        const double v105 = (1.0 * v104);
        const double v106 = (v101 + v105);
        const double v107 = (v106 * v32);
        const double v108 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const double v109 = (-v108);
        const double v110 = std::fma(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v109);
        const double v115 = (1.0 - snapshot.m_stage1.m_a1);
        const double v116 = (1.0 - snapshot.m_stage1.m_a3);
        const double v117 = (v115 * v116);
        const double v118 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const double v119 = (v117 + v118);
        const double v120 = (v108 + v108);
        const double v121 = (v119 - v120);
        const double v122 = (0.0 * v110);
        const double v123 = (0.0 * snapshot.m_stage1.m_a2);
        const double v124 = (v122 + v123);
        const double v125 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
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
            const double v136 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
            const double v143 = (1.0 - snapshot.m_stage1.m_a1);
            const double v144 = (1.0 - snapshot.m_stage1.m_a3);
            const double v145 = (v143 * v144);
            const double v146 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
            const double v147 = (v145 + v146);
            const double v148 = (v136 + v136);
            const double v149 = (v147 - v148);
            const double v150 = (v149 * v32);
            const double v151 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
            const double v158 = (1.0 - snapshot.m_stage1.m_a1);
            const double v159 = (1.0 - snapshot.m_stage1.m_a3);
            const double v160 = (v158 * v159);
            const double v161 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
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
        const double v170 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const double v173 = (1.0 - snapshot.m_stage2.m_a1);
        const double v174 = std::fma(v173, snapshot.m_stage2.m_a3, v170);
        const double v184 = (input.m_cosHalf * input.m_cosHalf);
        const double v185 = (v174 * v184);
        const double v186 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const double v191 = (1.0 - snapshot.m_stage2.m_a3);
        const double v192 = std::fma(snapshot.m_stage2.m_a1, v191, v186);
        const double v200 = (input.m_sinHalf * input.m_sinHalf);
        const double v201 = (v192 * v200);
        const double v202 = (input.m_sinHalf * input.m_cosHalf);
        const double v203 = (-v201);
        const double v204 = (-v201);
        const double v205 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const double v206 = (-v205);
        const double v207 = std::fma(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v206);
        const double v212 = (1.0 - snapshot.m_stage2.m_a1);
        const double v213 = (1.0 - snapshot.m_stage2.m_a3);
        const double v214 = (v212 * v213);
        const double v215 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const double v216 = (v214 + v215);
        const double v217 = (v205 + v205);
        const double v218 = (v216 - v217);
        const double v219 = (0.0 * v207);
        const double v220 = (0.0 * snapshot.m_stage2.m_a2);
        const double v221 = (v219 + v220);
        const double v222 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const double v223 = (v218 - v222);
        const double v224 = (v223 - v207);
        const double v225 = (1.0 * v224);
        const double v226 = (v221 + v225);
        const double v227 = (v226 * v202);
        const double v228 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const double v229 = (-v228);
        const double v230 = std::fma(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v229);
        const double v235 = (1.0 - snapshot.m_stage2.m_a1);
        const double v236 = (1.0 - snapshot.m_stage2.m_a3);
        const double v237 = (v235 * v236);
        const double v238 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const double v239 = (v237 + v238);
        const double v240 = (v228 + v228);
        const double v241 = (v239 - v240);
        const double v242 = (0.0 * v230);
        const double v243 = (0.0 * snapshot.m_stage2.m_a2);
        const double v244 = (v242 + v243);
        const double v245 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const double v246 = (v241 - v245);
        const double v247 = (v246 - v230);
        const double v248 = (1.0 * v247);
        const double v249 = (v244 + v248);
        const double v250 = (v249 * v202);
        const double v251 = (v227 * v250);
        const double v252 = std::fma(v203, v204, v251);
        const double v253 = (-v201);
        const double v254 = (-v201);
        const double v255 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const double v256 = (-v255);
        const double v257 = std::fma(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v256);
        const double v262 = (1.0 - snapshot.m_stage2.m_a1);
        const double v263 = (1.0 - snapshot.m_stage2.m_a3);
        const double v264 = (v262 * v263);
        const double v265 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const double v266 = (v264 + v265);
        const double v267 = (v255 + v255);
        const double v268 = (v266 - v267);
        const double v269 = (0.0 * v257);
        const double v270 = (0.0 * snapshot.m_stage2.m_a2);
        const double v271 = (v269 + v270);
        const double v272 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const double v273 = (v268 - v272);
        const double v274 = (v273 - v257);
        const double v275 = (1.0 * v274);
        const double v276 = (v271 + v275);
        const double v277 = (v276 * v202);
        const double v278 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const double v279 = (-v278);
        const double v280 = std::fma(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v279);
        const double v285 = (1.0 - snapshot.m_stage2.m_a1);
        const double v286 = (1.0 - snapshot.m_stage2.m_a3);
        const double v287 = (v285 * v286);
        const double v288 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const double v289 = (v287 + v288);
        const double v290 = (v278 + v278);
        const double v291 = (v289 - v290);
        const double v292 = (0.0 * v280);
        const double v293 = (0.0 * snapshot.m_stage2.m_a2);
        const double v294 = (v292 + v293);
        const double v295 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const double v296 = (v291 - v295);
        const double v297 = (v296 - v280);
        const double v298 = (1.0 * v297);
        const double v299 = (v294 + v298);
        const double v300 = (v299 * v202);
        const double v301 = (v277 * v300);
        const double v302 = std::fma(v253, v254, v301);
        const bool v303 = (0.0 < v302);
        double v338;
        if (v303)
        {
            const double v304 = (v185 - v201);
            const double v305 = (v185 - v201);
            const double v306 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
            const double v313 = (1.0 - snapshot.m_stage2.m_a1);
            const double v314 = (1.0 - snapshot.m_stage2.m_a3);
            const double v315 = (v313 * v314);
            const double v316 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
            const double v317 = (v315 + v316);
            const double v318 = (v306 + v306);
            const double v319 = (v317 - v318);
            const double v320 = (v319 * v202);
            const double v321 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
            const double v328 = (1.0 - snapshot.m_stage2.m_a1);
            const double v329 = (1.0 - snapshot.m_stage2.m_a3);
            const double v330 = (v328 * v329);
            const double v331 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
            const double v332 = (v330 + v331);
            const double v333 = (v321 + v321);
            const double v334 = (v332 - v333);
            const double v335 = (v334 * v202);
            const double v336 = (v320 * v335);
            const double v337 = std::fma(v304, v305, v336);
            v338 = v337;
        }
        else
        {
            v338 = 1.0;
        }

        const double v339 = (v252 / v338);
        const double v340 = (v169 * v339);
        return v340;
    }

    // Coefficients generated from DSP.TPTSVF4Pole.Runtime.tuneCertifiedFloat.
    //

    struct LogicalSpec
    {
        struct
        {
            double m_cutoff;
            double m_q;
        } m_stage1;

        struct
        {
            double m_cutoff;
            double m_q;
        } m_stage2;

    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const double v0 = Math4096::TanPi(MultiChannelNumber<double, 1>::Splat(spec.m_stage1.m_cutoff))[0];
        const double v1 = (1.0 / spec.m_stage1.m_q);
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
        const double v27 = Math4096::TanPi(MultiChannelNumber<double, 1>::Splat(spec.m_stage2.m_cutoff))[0];
        const double v28 = (1.0 / spec.m_stage2.m_q);
        const double v33 = (v27 + v28);
        const double v34 = std::fma(v27, v33, 1.0);
        const double v35 = (1.0 / v34);
        const double v37 = (v27 + v28);
        const double v38 = std::fma(v27, v37, 1.0);
        const double v39 = (1.0 / v38);
        const double v40 = (v27 * v39);
        const double v41 = (v27 + v28);
        const double v42 = std::fma(v27, v41, 1.0);
        const double v43 = (1.0 / v42);
        const double v44 = (v27 * v43);
        const double v45 = (v27 * v44);
        m_state.m_stage1.m_k = v1;
        m_state.m_stage1.m_a1 = v8;
        m_state.m_stage1.m_a2 = v13;
        m_state.m_stage1.m_a3 = v18;
        m_state.m_stage2.m_k = v28;
        m_state.m_stage2.m_a1 = v35;
        m_state.m_stage2.m_a2 = v40;
        m_state.m_stage2.m_a3 = v45;
    }

    // Snapshot generated from DSP.TPTSVF4Pole.Runtime.snapshotFloat.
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

    using NumberType = decltype(State{}.m_stage1.m_k);
    static constexpr size_t x_numChannels = 1;

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVF4PoleHighPass, &TPTSVF4PoleHighPass::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
