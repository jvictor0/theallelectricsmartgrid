#pragma once

// Generated from PhaseTime.InverseRuntime.readPayloadFloat. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct TimeWarpInverseRead
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename State, typename Input>
    static double Process(State& state, [[maybe_unused]] const Input& input)
    {
        [[maybe_unused]] const auto v0 = state.LoadFrontier();
        bool v2;
        if (v0.m_present)
        {
            const bool v1 = (input.m_phase == v0.m_value.m_phase);
            v2 = v1;
        }
        else
        {
            v2 = false;
        }

        const bool v3 = (v2 == true);
        bool v118;
        double v119;
        if (v3)
        {
            bool v9;
            double v10;
            if (v0.m_present)
            {
                const bool v4 = (v0.m_value.m_time <= input.m_cutoff);
                bool v5;
                if (v4)
                {
                    v5 = true;
                }
                else
                {
                    v5 = false;
                }

                const bool v6 = (v5 == true);
                bool v7;
                double v8;
                if (v6)
                {
                    v7 = true;
                    v8 = v0.m_value.m_time;
                }
                else
                {
                    v7 = false;
                    v8 = double{};
                }

                v9 = v7;
                v10 = v8;
            }
            else
            {
                v9 = false;
                v10 = double{};
            }

            v118 = v9;
            v119 = v10;
        }
        else
        {
            const double v11 = std::floor(input.m_phase);
            const std::int64_t v12 = static_cast<std::int64_t>(v11);
            [[maybe_unused]] const auto v13 = state.LoadBase(v12);
            bool v116;
            double v117;
            if (v13.m_present)
            {
                [[maybe_unused]] const auto v14 = state.LoadCut(v12);
                bool v17;
                if (v14.m_present)
                {
                    const bool v15 = (v14.m_value <= input.m_phase);
                    bool v16;
                    if (v15)
                    {
                        v16 = true;
                    }
                    else
                    {
                        v16 = false;
                    }

                    v17 = v16;
                }
                else
                {
                    v17 = false;
                }

                const bool v18 = (v17 == true);
                double v37;
                bool v38;
                double v39;
                bool v40;
                double v41;
                if (v18)
                {
                    [[maybe_unused]] const auto v19 = state.LoadStartDelta(v12);
                    [[maybe_unused]] const auto v20 = state.LoadEndDelta(v12);
                    double v21;
                    if (v14.m_present)
                    {
                        v21 = v14.m_value;
                    }
                    else
                    {
                        v21 = input.m_phase;
                    }

                    bool v24;
                    double v25;
                    if (v19.m_present)
                    {
                        const double v22 = static_cast<double>(v19.m_value);
                        const double v23 = (v13.m_value + v22);
                        v24 = true;
                        v25 = v23;
                    }
                    else
                    {
                        v24 = false;
                        v25 = double{};
                    }

                    bool v28;
                    double v29;
                    if (v20.m_present)
                    {
                        const double v26 = static_cast<double>(v20.m_value);
                        const double v27 = (v13.m_value + v26);
                        v28 = true;
                        v29 = v27;
                    }
                    else
                    {
                        v28 = false;
                        v29 = double{};
                    }

                    v37 = v21;
                    v38 = v24;
                    v39 = v25;
                    v40 = v28;
                    v41 = v29;
                }
                else
                {
                    [[maybe_unused]] const auto v30 = state.LoadSeed();
                    [[maybe_unused]] const auto v31 = state.LoadFallback(v12);
                    double v36;
                    if (v30.m_present)
                    {
                        const bool v32 = (v30.m_value.m_index == v12);
                        double v34;
                        if (v32)
                        {
                            v34 = v30.m_value.m_phase;
                        }
                        else
                        {
                            const double v33 = static_cast<double>(v12);
                            v34 = v33;
                        }

                        v36 = v34;
                    }
                    else
                    {
                        const double v35 = static_cast<double>(v12);
                        v36 = v35;
                    }

                    v37 = v36;
                    v38 = true;
                    v39 = v13.m_value;
                    v40 = v31.m_present;
                    v41 = v31.m_value;
                }

                bool v114;
                double v115;
                if (v38)
                {
                    const bool v42 = (v40 == true);
                    double v72;
                    bool v73;
                    double v74;
                    if (v42)
                    {
                        const double v43 = std::floor(input.m_phase);
                        const std::int64_t v44 = static_cast<std::int64_t>(v43);
                        const std::int64_t v45 = (static_cast<std::int64_t>(v44) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const double v46 = static_cast<double>(v45);
                        v72 = v46;
                        v73 = v40;
                        v74 = v41;
                    }
                    else
                    {
                        bool v56;
                        if (v0.m_present)
                        {
                            const bool v47 = (v37 <= v0.m_value.m_phase);
                            bool v48;
                            if (v47)
                            {
                                v48 = true;
                            }
                            else
                            {
                                v48 = false;
                            }

                            bool v55;
                            if (v48)
                            {
                                const double v49 = std::floor(input.m_phase);
                                const std::int64_t v50 = static_cast<std::int64_t>(v49);
                                const std::int64_t v51 = (static_cast<std::int64_t>(v50) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const double v52 = static_cast<double>(v51);
                                const bool v53 = (v0.m_value.m_phase < v52);
                                bool v54;
                                if (v53)
                                {
                                    v54 = true;
                                }
                                else
                                {
                                    v54 = false;
                                }

                                v55 = v54;
                            }
                            else
                            {
                                v55 = false;
                            }

                            v56 = v55;
                        }
                        else
                        {
                            v56 = false;
                        }

                        const bool v57 = (v56 == true);
                        double v69;
                        bool v70;
                        double v71;
                        if (v57)
                        {
                            double v62;
                            if (v0.m_present)
                            {
                                v62 = v0.m_value.m_phase;
                            }
                            else
                            {
                                const double v58 = std::floor(input.m_phase);
                                const std::int64_t v59 = static_cast<std::int64_t>(v58);
                                const std::int64_t v60 = (static_cast<std::int64_t>(v59) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const double v61 = static_cast<double>(v60);
                                v62 = v61;
                            }

                            bool v63;
                            double v64;
                            if (v0.m_present)
                            {
                                v63 = true;
                                v64 = v0.m_value.m_time;
                            }
                            else
                            {
                                v63 = false;
                                v64 = double{};
                            }

                            v69 = v62;
                            v70 = v63;
                            v71 = v64;
                        }
                        else
                        {
                            const double v65 = std::floor(input.m_phase);
                            const std::int64_t v66 = static_cast<std::int64_t>(v65);
                            const std::int64_t v67 = (static_cast<std::int64_t>(v66) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                            const double v68 = static_cast<double>(v67);
                            v69 = v68;
                            v70 = false;
                            v71 = double{};
                        }

                        v72 = v69;
                        v73 = v70;
                        v74 = v71;
                    }

                    double v75;
                    if (v73)
                    {
                        v75 = v74;
                    }
                    else
                    {
                        v75 = v39;
                    }

                    const bool v76 = (input.m_phase < v37);
                    bool v77;
                    if (v76)
                    {
                        v77 = true;
                    }
                    else
                    {
                        v77 = false;
                    }

                    const bool v78 = !v77;
                    bool v82;
                    if (v78)
                    {
                        const bool v79 = (input.m_cutoff < v39);
                        bool v80;
                        if (v79)
                        {
                            v80 = true;
                        }
                        else
                        {
                            v80 = false;
                        }

                        const bool v81 = !v80;
                        v82 = v81;
                    }
                    else
                    {
                        v82 = false;
                    }

                    const bool v83 = !v82;
                    const bool v84 = (v83 == true);
                    bool v112;
                    double v113;
                    if (v84)
                    {
                        v112 = false;
                        v113 = double{};
                    }
                    else
                    {
                        const bool v85 = (input.m_phase == v37);
                        const bool v86 = (v85 == true);
                        bool v110;
                        double v111;
                        if (v86)
                        {
                            v110 = true;
                            v111 = v39;
                        }
                        else
                        {
                            const bool v87 = !v73;
                            bool v95;
                            if (v87)
                            {
                                v95 = true;
                            }
                            else
                            {
                                const bool v88 = (v72 < input.m_phase);
                                bool v89;
                                if (v88)
                                {
                                    v89 = true;
                                }
                                else
                                {
                                    v89 = false;
                                }

                                const bool v90 = !v89;
                                bool v93;
                                if (v90)
                                {
                                    const bool v91 = (v37 < v72);
                                    bool v92;
                                    if (v91)
                                    {
                                        v92 = true;
                                    }
                                    else
                                    {
                                        v92 = false;
                                    }

                                    v93 = v92;
                                }
                                else
                                {
                                    v93 = false;
                                }

                                const bool v94 = !v93;
                                v95 = v94;
                            }

                            const bool v96 = (v95 == true);
                            bool v108;
                            double v109;
                            if (v96)
                            {
                                v108 = false;
                                v109 = double{};
                            }
                            else
                            {
                                const double v97 = (input.m_phase - v37);
                                const double v98 = (v72 - v37);
                                const double v99 = (v97 / v98);
                                const double v100 = (v75 - v39);
                                const double v101 = (v99 * v100);
                                const double v102 = (v39 + v101);
                                const bool v103 = (v102 <= input.m_cutoff);
                                bool v104;
                                if (v103)
                                {
                                    v104 = true;
                                }
                                else
                                {
                                    v104 = false;
                                }

                                const bool v105 = (v104 == true);
                                bool v106;
                                double v107;
                                if (v105)
                                {
                                    v106 = true;
                                    v107 = v102;
                                }
                                else
                                {
                                    v106 = false;
                                    v107 = double{};
                                }

                                v108 = v106;
                                v109 = v107;
                            }

                            v110 = v108;
                            v111 = v109;
                        }

                        v112 = v110;
                        v113 = v111;
                    }

                    v114 = v112;
                    v115 = v113;
                }
                else
                {
                    v114 = false;
                    v115 = double{};
                }

                v116 = v114;
                v117 = v115;
            }
            else
            {
                v116 = false;
                v117 = double{};
            }

            v118 = v116;
            v119 = v117;
        }

        double v120;
        if (v118)
        {
            v120 = v119;
        }
        else
        {
            v120 = input.m_missing;
        }

        return v120;
    }

};
