#pragma once

// Generated from PhaseTime.TheoryOfTimeRuntime.stepMidi. Do not edit.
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

struct Phasor2TickStep
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        double m_divisions;
        double m_lastPhase;
    };

    struct Input
    {
        double m_engineRate;
        double m_frequency;
        double m_phase;
        bool m_wasRunning;
        bool m_running;
        bool m_started;
    };

    struct Output
    {
        bool m_start;
        bool m_stop;
        bool m_clock;
    };

    template<typename State>
    static Output Process(State& state, [[maybe_unused]] const Input& input)
    {
        const double v0 = state.m_divisions;
        const double v1 = state.m_lastPhase;
        const bool v2 = (input.m_started == true);
        double v33;
        if (v2)
        {
            const bool v3 = (input.m_frequency <= 0.0);
            double v32;
            if (v3)
            {
                v32 = 0x18000000000000p-48;
            }
            else
            {
                const double v4 = (0x1b000000000000p-47 / input.m_engineRate);
                const double v5 = (v4 / input.m_frequency);
                const double v6 = (v5 / 0x18000000000000p-48);
                const bool v7 = (v6 < 1.0);
                double v8;
                if (v7)
                {
                    v8 = 1.0;
                }
                else
                {
                    v8 = v6;
                }

                const double v9 = std::log2(v8);
                const double v10 = std::floor(v9);
                const double v11 = (v9 - v10);
                const bool v12 = (v11 < 0x10000000000000p-53);
                double v14;
                if (v12)
                {
                    v14 = v10;
                }
                else
                {
                    const double v13 = (v10 + 1.0);
                    v14 = v13;
                }

                const double v15 = MultiChannelNumber<double, 1>::Splat(v14).Exp2()[0];
                const double v16 = (0x18000000000000p-48 * v15);
                const double v17 = (0x12000000000000p-47 / input.m_engineRate);
                const double v18 = (0x12000000000000p-46 / input.m_engineRate);
                const double v19 = (input.m_frequency * v16);
                const bool v20 = (v19 < v17);
                double v31;
                if (v20)
                {
                    const double v21 = (0x10000000000000p-51 * v16);
                    v31 = v21;
                }
                else
                {
                    const double v22 = (input.m_frequency * v16);
                    const bool v23 = (v18 < v22);
                    bool v24;
                    if (v23)
                    {
                        v24 = true;
                    }
                    else
                    {
                        v24 = false;
                    }

                    bool v27;
                    if (v24)
                    {
                        const bool v25 = (0.0 < v14);
                        bool v26;
                        if (v25)
                        {
                            v26 = true;
                        }
                        else
                        {
                            v26 = false;
                        }

                        v27 = v26;
                    }
                    else
                    {
                        v27 = false;
                    }

                    const bool v28 = (v27 == true);
                    double v30;
                    if (v28)
                    {
                        const double v29 = (v16 / 0x10000000000000p-51);
                        v30 = v29;
                    }
                    else
                    {
                        v30 = v16;
                    }

                    v31 = v30;
                }

                v32 = v31;
            }

            v33 = v32;
        }
        else
        {
            v33 = v0;
        }

        const bool v34 = (input.m_started == true);
        double v35;
        if (v34)
        {
            v35 = 0.0;
        }
        else
        {
            v35 = v1;
        }

        bool v42;
        if (input.m_running)
        {
            const double v36 = (input.m_phase * v33);
            const double v37 = std::floor(v36);
            const double v38 = (v35 * v33);
            const double v39 = std::floor(v38);
            const bool v40 = (v37 == v39);
            const bool v41 = !v40;
            v42 = v41;
        }
        else
        {
            v42 = false;
        }

        const bool v43 = (input.m_running == true);
        bool v49;
        if (v43)
        {
            const double v44 = input.m_phase;
            state.m_divisions = v33;
            state.m_lastPhase = v44;
            const bool v45 = !input.m_running;
            bool v46;
            if (v45)
            {
                v46 = input.m_wasRunning;
            }
            else
            {
                v46 = false;
            }

            v49 = v46;
        }
        else
        {
            const bool v47 = !input.m_running;
            bool v48;
            if (v47)
            {
                v48 = input.m_wasRunning;
            }
            else
            {
                v48 = false;
            }

            v49 = v48;
        }

        Output output;
        output.m_start = input.m_started;
        output.m_stop = v49;
        output.m_clock = v42;
        return output;
    }

};
