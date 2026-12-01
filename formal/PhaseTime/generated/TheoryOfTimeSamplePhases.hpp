#pragma once

// Generated from PhaseTime.ClockRuntime.samplePhases. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct TheoryOfTimeSamplePhases
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Output
    {
        double m_unmodulated;
        double m_modulated;
        double m_increment;
        struct
        {
            bool m_present;
            double m_value;
        } m_turnaround{};

        bool m_started;
    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        const bool v0 = (input.m_running == true);
        double v17;
        double v18;
        double v19;
        bool v20;
        double v21;
        bool v22;
        if (v0)
        {
            bool v2;
            if (input.m_restart)
            {
                v2 = true;
            }
            else
            {
                const bool v1 = !input.m_wasRunning;
                v2 = v1;
            }

            const double v3 = (input.m_phase + input.m_offset);
            const bool v4 = (v2 == true);
            double v6;
            if (v4)
            {
                v6 = input.m_nominalIncrement;
            }
            else
            {
                const double v5 = (v3 - input.m_previousPhase);
                v6 = v5;
            }

            const bool v7 = !v2;
            bool v10;
            if (v7)
            {
                const bool v8 = (input.m_previousIncrement < 0.0);
                bool v9;
                if (v8)
                {
                    v9 = true;
                }
                else
                {
                    v9 = false;
                }

                v10 = v9;
            }
            else
            {
                v10 = false;
            }

            bool v13;
            if (v10)
            {
                const bool v11 = (0.0 <= v6);
                bool v12;
                if (v11)
                {
                    v12 = true;
                }
                else
                {
                    v12 = false;
                }

                v13 = v12;
            }
            else
            {
                v13 = false;
            }

            const bool v14 = (v13 == true);
            bool v15;
            double v16;
            if (v14)
            {
                v15 = true;
                v16 = input.m_previousPhase;
            }
            else
            {
                v15 = false;
                v16 = double{};
            }

            v17 = input.m_phase;
            v18 = v3;
            v19 = v6;
            v20 = v15;
            v21 = v16;
            v22 = v2;
        }
        else
        {
            v17 = 0.0;
            v18 = 0.0;
            v19 = 0.0;
            v20 = false;
            v21 = double{};
            v22 = false;
        }

        Output output;
        output.m_unmodulated = v17;
        output.m_modulated = v18;
        output.m_increment = v19;
        output.m_turnaround.m_present = v20;
        output.m_turnaround.m_value = v21;
        output.m_started = v22;
        return output;
    }

};
