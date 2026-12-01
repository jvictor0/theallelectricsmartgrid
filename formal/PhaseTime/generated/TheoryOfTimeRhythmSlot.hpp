#pragma once

// Generated from PhaseTime.TopologyRuntime.rhythmSlotIndex. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct TheoryOfTimeRhythmSlot
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Input>
    static size_t Evaluate([[maybe_unused]] const Input& input)
    {
        const std::int64_t v0 = CodegenInteger::FloorMod(input.m_position, input.m_size);
        const size_t v1 = static_cast<size_t>(v0);
        return v1;
    }

};
