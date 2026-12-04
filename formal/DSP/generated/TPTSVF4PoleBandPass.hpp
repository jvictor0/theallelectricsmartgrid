#pragma once

// Generated from DSP.TPTSVF4Pole.Runtime.processBandPassFloat. Do not edit.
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
struct TPTSVF4PoleBandPass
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
        const double v8 = (-m_state.m_stage1.m_ic1);
        const double v9 = std::fma(v2, 0x10000000000000p-51, v8);
        m_state.m_stage1.m_ic1 = v9;
        const double v10 = (-m_state.m_stage1.m_ic2);
        const double v11 = std::fma(v4, 0x10000000000000p-51, v10);
        m_state.m_stage1.m_ic2 = v11;
        const double v16 = (v2 - m_state.m_stage2.m_ic2);
        const double v17 = (m_state.m_stage2.m_a1 * m_state.m_stage2.m_ic1);
        const double v18 = std::fma(m_state.m_stage2.m_a2, v16, v17);
        const double v19 = std::fma(m_state.m_stage2.m_a2, m_state.m_stage2.m_ic1, m_state.m_stage2.m_ic2);
        const double v20 = std::fma(m_state.m_stage2.m_a3, v16, v19);
        const double v24 = (-m_state.m_stage2.m_ic1);
        const double v25 = std::fma(v18, 0x10000000000000p-51, v24);
        m_state.m_stage2.m_ic1 = v25;
        m_output.m_x = v18;
        const double v26 = (-m_state.m_stage2.m_ic2);
        const double v27 = std::fma(v20, 0x10000000000000p-51, v26);
        m_state.m_stage2.m_ic2 = v27;
    }

    // Response generated from DSP.TPTSVF4Pole.Runtime.Snapshot.bandPassMagnitudeSquaredFloat.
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
        const double v33 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const double v34 = (-v33);
        const double v35 = std::fma(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v34);
        const double v40 = (1.0 - snapshot.m_stage1.m_a1);
        const double v41 = (1.0 - snapshot.m_stage1.m_a3);
        const double v42 = (v40 * v41);
        const double v43 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const double v44 = (v42 + v43);
        const double v45 = (v33 + v33);
        const double v46 = (v44 - v45);
        const double v47 = (0.0 * v35);
        const double v48 = (1.0 * snapshot.m_stage1.m_a2);
        const double v49 = (v47 + v48);
        const double v50 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const double v51 = (v46 - v50);
        const double v52 = (v51 - v35);
        const double v53 = (0.0 * v52);
        const double v54 = (v49 + v53);
        const double v55 = (v54 * v32);
        const double v56 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const double v57 = (-v56);
        const double v58 = std::fma(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v57);
        const double v63 = (1.0 - snapshot.m_stage1.m_a1);
        const double v64 = (1.0 - snapshot.m_stage1.m_a3);
        const double v65 = (v63 * v64);
        const double v66 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const double v67 = (v65 + v66);
        const double v68 = (v56 + v56);
        const double v69 = (v67 - v68);
        const double v70 = (0.0 * v58);
        const double v71 = (1.0 * snapshot.m_stage1.m_a2);
        const double v72 = (v70 + v71);
        const double v73 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const double v74 = (v69 - v73);
        const double v75 = (v74 - v58);
        const double v76 = (0.0 * v75);
        const double v77 = (v72 + v76);
        const double v78 = (v77 * v32);
        const double v79 = (v55 * v78);
        const double v80 = std::fma(0.0, 0.0, v79);
        const double v81 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const double v82 = (-v81);
        const double v83 = std::fma(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v82);
        const double v88 = (1.0 - snapshot.m_stage1.m_a1);
        const double v89 = (1.0 - snapshot.m_stage1.m_a3);
        const double v90 = (v88 * v89);
        const double v91 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const double v92 = (v90 + v91);
        const double v93 = (v81 + v81);
        const double v94 = (v92 - v93);
        const double v95 = (0.0 * v83);
        const double v96 = (1.0 * snapshot.m_stage1.m_a2);
        const double v97 = (v95 + v96);
        const double v98 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
        const double v99 = (v94 - v98);
        const double v100 = (v99 - v83);
        const double v101 = (0.0 * v100);
        const double v102 = (v97 + v101);
        const double v103 = (v102 * v32);
        const double v104 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
        const double v105 = (-v104);
        const double v106 = std::fma(snapshot.m_stage1.m_a1, snapshot.m_stage1.m_a3, v105);
        const double v111 = (1.0 - snapshot.m_stage1.m_a1);
        const double v112 = (1.0 - snapshot.m_stage1.m_a3);
        const double v113 = (v111 * v112);
        const double v114 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
        const double v115 = (v113 + v114);
        const double v116 = (v104 + v104);
        const double v117 = (v115 - v116);
        const double v118 = (0.0 * v106);
        const double v119 = (1.0 * snapshot.m_stage1.m_a2);
        const double v120 = (v118 + v119);
        const double v121 = (snapshot.m_stage1.m_k * snapshot.m_stage1.m_a2);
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
            const double v132 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
            const double v139 = (1.0 - snapshot.m_stage1.m_a1);
            const double v140 = (1.0 - snapshot.m_stage1.m_a3);
            const double v141 = (v139 * v140);
            const double v142 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
            const double v143 = (v141 + v142);
            const double v144 = (v132 + v132);
            const double v145 = (v143 - v144);
            const double v146 = (v145 * v32);
            const double v147 = (snapshot.m_stage1.m_a2 * snapshot.m_stage1.m_a2);
            const double v154 = (1.0 - snapshot.m_stage1.m_a1);
            const double v155 = (1.0 - snapshot.m_stage1.m_a3);
            const double v156 = (v154 * v155);
            const double v157 = (snapshot.m_stage1.m_a1 * snapshot.m_stage1.m_a3);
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
        const double v166 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const double v169 = (1.0 - snapshot.m_stage2.m_a1);
        const double v170 = std::fma(v169, snapshot.m_stage2.m_a3, v166);
        const double v180 = (input.m_cosHalf * input.m_cosHalf);
        const double v181 = (v170 * v180);
        const double v182 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const double v187 = (1.0 - snapshot.m_stage2.m_a3);
        const double v188 = std::fma(snapshot.m_stage2.m_a1, v187, v182);
        const double v196 = (input.m_sinHalf * input.m_sinHalf);
        const double v197 = (v188 * v196);
        const double v198 = (input.m_sinHalf * input.m_cosHalf);
        const double v199 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const double v200 = (-v199);
        const double v201 = std::fma(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v200);
        const double v206 = (1.0 - snapshot.m_stage2.m_a1);
        const double v207 = (1.0 - snapshot.m_stage2.m_a3);
        const double v208 = (v206 * v207);
        const double v209 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const double v210 = (v208 + v209);
        const double v211 = (v199 + v199);
        const double v212 = (v210 - v211);
        const double v213 = (0.0 * v201);
        const double v214 = (1.0 * snapshot.m_stage2.m_a2);
        const double v215 = (v213 + v214);
        const double v216 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const double v217 = (v212 - v216);
        const double v218 = (v217 - v201);
        const double v219 = (0.0 * v218);
        const double v220 = (v215 + v219);
        const double v221 = (v220 * v198);
        const double v222 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const double v223 = (-v222);
        const double v224 = std::fma(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v223);
        const double v229 = (1.0 - snapshot.m_stage2.m_a1);
        const double v230 = (1.0 - snapshot.m_stage2.m_a3);
        const double v231 = (v229 * v230);
        const double v232 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const double v233 = (v231 + v232);
        const double v234 = (v222 + v222);
        const double v235 = (v233 - v234);
        const double v236 = (0.0 * v224);
        const double v237 = (1.0 * snapshot.m_stage2.m_a2);
        const double v238 = (v236 + v237);
        const double v239 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const double v240 = (v235 - v239);
        const double v241 = (v240 - v224);
        const double v242 = (0.0 * v241);
        const double v243 = (v238 + v242);
        const double v244 = (v243 * v198);
        const double v245 = (v221 * v244);
        const double v246 = std::fma(0.0, 0.0, v245);
        const double v247 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const double v248 = (-v247);
        const double v249 = std::fma(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v248);
        const double v254 = (1.0 - snapshot.m_stage2.m_a1);
        const double v255 = (1.0 - snapshot.m_stage2.m_a3);
        const double v256 = (v254 * v255);
        const double v257 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const double v258 = (v256 + v257);
        const double v259 = (v247 + v247);
        const double v260 = (v258 - v259);
        const double v261 = (0.0 * v249);
        const double v262 = (1.0 * snapshot.m_stage2.m_a2);
        const double v263 = (v261 + v262);
        const double v264 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const double v265 = (v260 - v264);
        const double v266 = (v265 - v249);
        const double v267 = (0.0 * v266);
        const double v268 = (v263 + v267);
        const double v269 = (v268 * v198);
        const double v270 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
        const double v271 = (-v270);
        const double v272 = std::fma(snapshot.m_stage2.m_a1, snapshot.m_stage2.m_a3, v271);
        const double v277 = (1.0 - snapshot.m_stage2.m_a1);
        const double v278 = (1.0 - snapshot.m_stage2.m_a3);
        const double v279 = (v277 * v278);
        const double v280 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
        const double v281 = (v279 + v280);
        const double v282 = (v270 + v270);
        const double v283 = (v281 - v282);
        const double v284 = (0.0 * v272);
        const double v285 = (1.0 * snapshot.m_stage2.m_a2);
        const double v286 = (v284 + v285);
        const double v287 = (snapshot.m_stage2.m_k * snapshot.m_stage2.m_a2);
        const double v288 = (v283 - v287);
        const double v289 = (v288 - v272);
        const double v290 = (0.0 * v289);
        const double v291 = (v286 + v290);
        const double v292 = (v291 * v198);
        const double v293 = (v269 * v292);
        const double v294 = std::fma(0.0, 0.0, v293);
        const bool v295 = (0.0 < v294);
        double v330;
        if (v295)
        {
            const double v296 = (v181 - v197);
            const double v297 = (v181 - v197);
            const double v298 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
            const double v305 = (1.0 - snapshot.m_stage2.m_a1);
            const double v306 = (1.0 - snapshot.m_stage2.m_a3);
            const double v307 = (v305 * v306);
            const double v308 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
            const double v309 = (v307 + v308);
            const double v310 = (v298 + v298);
            const double v311 = (v309 - v310);
            const double v312 = (v311 * v198);
            const double v313 = (snapshot.m_stage2.m_a2 * snapshot.m_stage2.m_a2);
            const double v320 = (1.0 - snapshot.m_stage2.m_a1);
            const double v321 = (1.0 - snapshot.m_stage2.m_a3);
            const double v322 = (v320 * v321);
            const double v323 = (snapshot.m_stage2.m_a1 * snapshot.m_stage2.m_a3);
            const double v324 = (v322 + v323);
            const double v325 = (v313 + v313);
            const double v326 = (v324 - v325);
            const double v327 = (v326 * v198);
            const double v328 = (v312 * v327);
            const double v329 = std::fma(v296, v297, v328);
            v330 = v329;
        }
        else
        {
            v330 = 1.0;
        }

        const double v331 = (v246 / v330);
        const double v332 = (v165 * v331);
        return v332;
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

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVF4PoleBandPass, &TPTSVF4PoleBandPass::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
