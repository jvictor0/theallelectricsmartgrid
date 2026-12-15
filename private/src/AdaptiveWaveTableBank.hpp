#pragma once

#include "AdaptiveWaveTableBuildLevel.hpp"
#include "FourierStorage.hpp"
#include <algorithm>
#include <array>
#include <cassert>

// Immutable band limits are shared by all channel counts and sample types.
//
struct AdaptiveWaveTableLevels
{
    static constexpr size_t x_maxLevels = 25;
    // The final address is the silent band. Only the first x_maxLevels are synthesized.
    //
    static constexpr size_t x_storageLevels = x_maxLevels + 1;
    static constexpr size_t x_maxComponents = DiscreteFourierTransform::x_maxComponents;
    static constexpr size_t x_lookupSize = x_maxComponents + 1;
    size_t m_components[x_maxLevels]{};
    size_t m_lookup[x_lookupSize]{};

    constexpr AdaptiveWaveTableLevels()
    {
        float components = 3;
        m_components[0] = 1;
        for (size_t i = 1; i < x_maxLevels; ++i)
        {
            m_components[i] = std::min(static_cast<size_t>(components), x_maxComponents);
            components = std::max(components * 1.3f, static_cast<float>(static_cast<size_t>(components) + 1));
        }

        for (size_t count = 0; count < x_lookupSize; ++count)
        {
            size_t level = 0;
            while (level + 1 < x_maxLevels && m_components[level + 1] < count)
            {
                ++level;
            }

            m_lookup[count] = level;
        }
    }
};

inline constexpr AdaptiveWaveTableLevels x_adaptiveWaveTableLevels;

template<typename Number, size_t Size>
struct AdaptiveWaveTableBank
{
    using Table = BasicWaveTableGeneric<Number, Size, 10>;
    Table m_levels[AdaptiveWaveTableLevels::x_storageLevels];
};

template<typename Number, size_t Size>
inline const AdaptiveWaveTableBank<Number, Size> x_silenceAdaptiveWaveTableBank;

template<typename Number, size_t Size>
struct AdaptiveWaveTableSlot
{
    AdaptiveWaveTableBank<Number, Size>* m_bank = nullptr;
};

template<typename Number, size_t Size>
struct AdaptiveWaveTableBuilder
{
    using Bank = AdaptiveWaveTableBank<Number, Size>;
    using Fourier = FourierStorage<Number, Size, 1024, 1024>;
    using Vector = typename Fourier::Vector;
    using Harmonics = std::array<Vector, Fourier::Spectrum::x_maxComponents>;

    Harmonics m_harmonics;
    typename Fourier::Spectrum m_spectrum;
    typename Fourier::Workspace m_workspace;
    size_t m_next = 0;

    void Reset()
    {
        m_next = 0;
    }

    bool IsReady() const
    {
        return m_next == AdaptiveWaveTableLevels::x_maxLevels;
    }

    void BuildNext(Bank& bank)
    {
        assert(!IsReady());
        struct State
        {
            size_t& m_next;
            typename Fourier::InverseView m_ports;
        };

        struct Input
        {
            const Harmonics& m_harmonics;
            const size_t (&m_limits)[AdaptiveWaveTableLevels::x_maxLevels];
        };

        State state{m_next, {{m_spectrum}, bank.m_levels[m_next], m_workspace}};
        AdaptiveWaveTableBuildLevel<Number, Size>::Process(state,
            Input{m_harmonics, x_adaptiveWaveTableLevels.m_components});
    }
};
