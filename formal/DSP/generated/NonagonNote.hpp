#pragma once

// Generated from Nonagon.Runtime.readNote. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct NonagonNote
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        struct
        {
            struct
            {
                struct
                {
                    std::array<std::uint8_t, 3> m_high;
                    std::array<std::uint8_t, 3> m_total;
                } m_selectedSection;

                struct
                {
                    struct
                    {
                        size_t m_numerator;
                        size_t m_denominator;
                    } m_fraction;

                    std::int64_t m_octave;
                    double m_fractionOctaves;
                } m_value;

            } m_pitch;

            std::int64_t m_octave;
            size_t m_sourceVoice;
        } m_note;

    };

    struct Output
    {
        double m_volts;
        std::array<double, 3> m_timbre;
    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        const double v0 = static_cast<double>(input.m_note.m_pitch.m_value.m_octave);
        const double v1 = (v0 + input.m_note.m_pitch.m_value.m_fractionOctaves);
        const double v2 = static_cast<double>(input.m_note.m_octave);
        const double v3 = (v1 + v2);
        const std::uint8_t v4 = static_cast<std::uint8_t>(0);
        const bool v5 = (input.m_note.m_pitch.m_selectedSection.m_total[0] == v4);
        bool v6;
        if (v5)
        {
            v6 = true;
        }
        else
        {
            v6 = false;
        }

        const bool v7 = (v6 == true);
        double v13;
        if (v7)
        {
            v13 = 0.0;
        }
        else
        {
            const size_t v8 = static_cast<size_t>(input.m_note.m_pitch.m_selectedSection.m_high[0]);
            const double v9 = static_cast<double>(v8);
            const size_t v10 = static_cast<size_t>(input.m_note.m_pitch.m_selectedSection.m_total[0]);
            const double v11 = static_cast<double>(v10);
            const double v12 = (v9 / v11);
            v13 = v12;
        }

        const std::uint8_t v14 = static_cast<std::uint8_t>(0);
        const bool v15 = (input.m_note.m_pitch.m_selectedSection.m_total[1] == v14);
        bool v16;
        if (v15)
        {
            v16 = true;
        }
        else
        {
            v16 = false;
        }

        const bool v17 = (v16 == true);
        double v23;
        if (v17)
        {
            v23 = 0.0;
        }
        else
        {
            const size_t v18 = static_cast<size_t>(input.m_note.m_pitch.m_selectedSection.m_high[1]);
            const double v19 = static_cast<double>(v18);
            const size_t v20 = static_cast<size_t>(input.m_note.m_pitch.m_selectedSection.m_total[1]);
            const double v21 = static_cast<double>(v20);
            const double v22 = (v19 / v21);
            v23 = v22;
        }

        const std::uint8_t v24 = static_cast<std::uint8_t>(0);
        const bool v25 = (input.m_note.m_pitch.m_selectedSection.m_total[2] == v24);
        bool v26;
        if (v25)
        {
            v26 = true;
        }
        else
        {
            v26 = false;
        }

        const bool v27 = (v26 == true);
        double v33;
        if (v27)
        {
            v33 = 0.0;
        }
        else
        {
            const size_t v28 = static_cast<size_t>(input.m_note.m_pitch.m_selectedSection.m_high[2]);
            const double v29 = static_cast<double>(v28);
            const size_t v30 = static_cast<size_t>(input.m_note.m_pitch.m_selectedSection.m_total[2]);
            const double v31 = static_cast<double>(v30);
            const double v32 = (v29 / v31);
            v33 = v32;
        }

        Output output;
        output.m_volts = v3;
        output.m_timbre[0] = v13;
        output.m_timbre[1] = v23;
        output.m_timbre[2] = v33;
        return output;
    }

    template<typename Field0>
    struct InputView
    {
        const Field0& m_note;
    };

    template<typename Field0>
    static Output EvaluateFields(const Field0& field0)
    {
        return Evaluate(InputView<Field0>{field0});
    }

};
