#include "doctest.h"
#include "../support/GlobalEnv.hpp"
#include "MorphingWaveTable.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <memory>

template<typename Number, size_t Size>
void CheckIndependentWaveTablePhases()
{
    using Table = BasicWaveTableGeneric<Number, Size, 5>;
    using Vector = typename Table::Vector;
    Table table;
    BasicWaveTableGeneric<Number, 1, 5> mono[Size];
    for (size_t index = 0; index < Table::x_tableSize; ++index)
    {
        for (size_t lane = 0; lane < Size; ++lane)
        {
            Number value = static_cast<Number>(std::sin(0.7 * index + lane));
            table.m_table[index][lane] = value;
            mono[lane].m_table[index] = value;
        }
    }

    for (size_t sample = 0; sample < 500; ++sample)
    {
        Vector phase;
        for (size_t lane = 0; lane < Size; ++lane)
        {
            phase[lane] = static_cast<Number>(-2.0 + sample * 0.013 + lane * 0.21);
        }

        Vector linear = table.EvaluateLinear(phase);
        Vector cubic = table.EvaluateCubic(phase);
        for (size_t lane = 0; lane < Size; ++lane)
        {
            Number wrapped = phase[lane] - std::floor(phase[lane]);
            DOCTEST_CHECK(linear[lane] == doctest::Approx(mono[lane].EvaluateLinear(wrapped)[0]).epsilon(2e-6).scale(1));
            DOCTEST_CHECK(cubic[lane] == doctest::Approx(mono[lane].EvaluateCubic(wrapped)[0]).epsilon(2e-6).scale(1));
        }
    }
}

DOCTEST_TEST_CASE("BasicWaveTableGeneric evaluates independent wrapped phases")
{
    CheckIndependentWaveTablePhases<float, 3>();
    CheckIndependentWaveTablePhases<float, 4>();
    CheckIndependentWaveTablePhases<double, 3>();
    CheckIndependentWaveTablePhases<double, 4>();
}

template<typename Number, size_t Size>
std::unique_ptr<AdaptiveWaveTableBank<Number, Size>> BuildTestBank(size_t firstLane)
{
    auto builder = std::make_unique<AdaptiveWaveTableBuilder<Number, Size>>();
    auto bank = std::make_unique<AdaptiveWaveTableBank<Number, Size>>();
    for (size_t bin = 2; bin < builder->m_harmonics.size(); ++bin)
    {
        for (size_t lane = 0; lane < Size; ++lane)
        {
            builder->m_harmonics[bin][lane] = static_cast<Number>(std::cos(0.2 * bin * (1 + lane + firstLane)) / bin);
        }
    }

    while (!builder->IsReady())
    {
        builder->BuildNext(*bank);
    }

    return bank;
}

template<typename Number, size_t Size>
void CheckAdaptiveWaveTableLanes()
{
    using Bank = AdaptiveWaveTableBank<Number, Size>;
    using Table = typename Bank::Table;
    using Vector = typename Table::Vector;
    constexpr size_t x_levelCount = AdaptiveWaveTableLevels::x_maxLevels;
    auto leftBank = BuildTestBank<Number, Size>(0);
    auto rightBank = std::make_unique<Bank>();
    std::array<std::unique_ptr<AdaptiveWaveTableBank<Number, 1>>, Size> monoBanks;
    for (size_t lane = 0; lane < Size; ++lane)
    {
        monoBanks[lane] = BuildTestBank<Number, 1>(lane);
        for (size_t level = 0; level < x_levelCount; ++level)
        {
            const auto& mono = monoBanks[lane]->m_levels[level].m_table;
            const auto& packed = leftBank->m_levels[level].m_table;
            auto& right = rightBank->m_levels[level].m_table;
            for (size_t index = 0; index < Table::x_tableSize; ++index)
            {
                DOCTEST_CHECK(packed[index][lane] == doctest::Approx(mono[index][0]).epsilon(2e-6).scale(1));
                right[index][lane] = packed[index][(lane + 1) % Size];
            }
        }
    }

    MorphingWaveTableGeneric<Number, Size> morph;
    DOCTEST_CHECK(morph.SetLeftBank(leftBank.get()) == nullptr);
    DOCTEST_CHECK(morph.SetRightBank(rightBank.get()) == nullptr);
    std::array<MorphingWaveTableGeneric<Number, 1>, Size> mono;
    for (size_t lane = 0; lane < Size; ++lane)
    {
        mono[lane].SetLeftBank(monoBanks[lane].get());
        mono[lane].SetRightBank(monoBanks[(lane + 1) % Size].get());
    }

    for (size_t sample = 0; sample < 300; ++sample)
    {
        Vector phase, freq, limit, blend;
        for (size_t lane = 0; lane < Size; ++lane)
        {
            phase[lane] = static_cast<Number>(std::fmod(0.013 * sample + lane * 0.21, 1.0));
            freq[lane] = static_cast<Number>(0.001 * (lane + 1));
            limit[lane] = freq[lane] * static_cast<Number>(sample * 2.13 + lane * 0.7);
            blend[lane] = static_cast<Number>((sample + lane) % 17) / 16;
        }

        const Vector morphed = morph.Evaluate(phase, freq, limit, blend);
        for (size_t lane = 0; lane < Size; ++lane)
        {
            const auto expected = mono[lane].Evaluate(phase[lane], freq[lane], limit[lane], blend[lane]);
            DOCTEST_CHECK(morphed[lane] == doctest::Approx(expected[0]).epsilon(2e-6).scale(1));
        }
    }
}

DOCTEST_TEST_CASE("Adaptive and morphing generic tables preserve independent lane spectra and table ownership")
{
    GlobalEnv::ResetPerTest();
    CheckAdaptiveWaveTableLanes<float, 3>();
    CheckAdaptiveWaveTableLanes<double, 4>();
}

DOCTEST_TEST_CASE("Adaptive wavetable playback selects level boundaries and mutes above the frequency limit")
{
    auto bank = std::make_unique<AdaptiveWaveTableBank<float, 4>>();
    const auto& cutoffs = x_adaptiveWaveTableLevels.m_components;
    for (size_t level = 0; level < std::size(cutoffs); ++level)
    {
        std::fill(std::begin(bank->m_levels[level].m_table), std::end(bank->m_levels[level].m_table),
            QuadFloat::Splat(static_cast<float>(level + 1)));
    }

    MorphingWaveTableGeneric<float, 4> morph;
    morph.SetLeftBank(bank.get());
    const auto maxLevel = std::find(std::begin(cutoffs), std::end(cutoffs), AdaptiveWaveTableLevels::x_maxComponents);
    const float maxBand = static_cast<float>(maxLevel - std::begin(cutoffs) + 1);
    for (size_t level = 0; level + 1 < std::size(cutoffs); ++level)
    {
        const float lower = static_cast<float>(cutoffs[level]);
        const float upper = static_cast<float>(cutoffs[level + 1]);
        if (lower == upper)
        {
            continue;
        }

        const auto result = morph.Evaluate(QuadFloat{}, QuadFloat::Splat(1),
            QuadFloat(lower, (lower + upper) * 0.5f, 0.5f, 10000.0f), QuadFloat{});
        DOCTEST_CHECK(result[0] == static_cast<float>(level + 1));
        DOCTEST_CHECK(result[1] == static_cast<float>(level) + 1.5f);
        DOCTEST_CHECK(result[2] == 0.0f);
        DOCTEST_CHECK(result[3] == maxBand);
    }

    DOCTEST_CHECK(morph.Evaluate(QuadFloat{}, QuadFloat{}, QuadFloat::Splat(0.5f), QuadFloat{}) == QuadFloat::Splat(maxBand));
}
