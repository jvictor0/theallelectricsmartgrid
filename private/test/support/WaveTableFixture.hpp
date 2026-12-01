#pragma once

#include "AdaptiveWaveTableBank.hpp"
#include <cmath>
#include <memory>

// Supply the same explicit waveform in each audible band for oscillator tests.
//
template<size_t Size, typename Waveform>
std::unique_ptr<AdaptiveWaveTableBank<float, Size>> MakeWaveTableFixture(const Waveform& waveform)
{
    using Bank = AdaptiveWaveTableBank<float, Size>;
    using Table = typename Bank::Table;
    using Vector = typename Table::Vector;
    auto bank = std::make_unique<Bank>();
    auto& first = bank->m_levels[0];
    const double angularStep = 2.0 * std::acos(-1.0) / Table::x_tableSize;
    for (size_t sample = 0; sample < Table::x_tableSize; ++sample)
    {
        first.m_table[sample] = Vector::Splat(static_cast<float>(waveform(angularStep * sample)));
    }

    for (size_t level = 1; level < AdaptiveWaveTableLevels::x_maxLevels; ++level)
    {
        bank->m_levels[level] = first;
    }

    return bank;
}
