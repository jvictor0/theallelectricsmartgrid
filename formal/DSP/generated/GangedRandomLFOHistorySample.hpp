#pragma once

// Generated from DSP.GangedRandomLFO.evaluateHistoryFloat. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include "GangedRandomLFOForecast.hpp"
struct GangedRandomLFOHistorySample
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        float m_source;
        float m_target;
        float m_shape;
        double m_waitingSamples;
        double m_movingIncrement;
        double m_elapsed;
    };

    template<typename Input>
    static float Evaluate([[maybe_unused]] const Input& input)
    {
        const double v0 = (input.m_elapsed / 0x10000000000000p-47);
        const double v1 = std::floor(v0);
        const double v2 = (v1 * 0x10000000000000p-47);
        const double v3 = (v2 - input.m_waitingSamples);
        const double v4 = (v3 * input.m_movingIncrement);
        GangedRandomLFOForecast::Input v5;
        v5.m_source = input.m_source;
        v5.m_target = input.m_target;
        v5.m_shape = input.m_shape;
        v5.m_progress = v4;
        [[maybe_unused]] const auto v6 = GangedRandomLFOForecast::Evaluate(v5);
        const double v7 = (v2 + 0x10000000000000p-47);
        const double v8 = (v7 - input.m_waitingSamples);
        const double v9 = (v8 * input.m_movingIncrement);
        GangedRandomLFOForecast::Input v10;
        v10.m_source = input.m_source;
        v10.m_target = input.m_target;
        v10.m_shape = input.m_shape;
        v10.m_progress = v9;
        [[maybe_unused]] const auto v11 = GangedRandomLFOForecast::Evaluate(v10);
        const double v12 = (input.m_elapsed - v2);
        const double v13 = (v12 / 0x10000000000000p-47);
        const float v14 = static_cast<float>(v13);
        const float v15 = (v11 - v6);
        const float v16 = (v15 * v14);
        const float v17 = (v6 + v16);
        return v17;
    }

};
