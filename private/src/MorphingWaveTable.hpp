#pragma once

#include "AdaptiveWaveTableBank.hpp"
#include "MorphingWaveTableRead.hpp"
#include <utility>

template<typename Number, size_t Size>
struct MorphingWaveTableGeneric
{
    using Vector = MultiChannelNumber<Number, Size>;
    using Bank = AdaptiveWaveTableBank<Number, Size>;

    struct PackedTablesView
    {
        const Bank& m_bank;

        const Bank& operator[](size_t) const
        {
            return m_bank;
        }
    };

    struct BanksView
    {
        PackedTablesView m_left;
        PackedTablesView m_right;
    };

    inline static const Bank& s_silence = x_silenceAdaptiveWaveTableBank<Number, Size>;
    Bank* m_leftBank = nullptr;
    Bank* m_rightBank = nullptr;

    Bank* SetLeftBank(Bank* bank)
    {
        return std::exchange(m_leftBank, bank);
    }

    Bank* SetRightBank(Bank* bank)
    {
        return std::exchange(m_rightBank, bank);
    }

    BanksView Banks() const
    {
        return {{m_leftBank ? *m_leftBank : s_silence}, {m_rightBank ? *m_rightBank : s_silence}};
    }

    Vector Evaluate(const Vector& phase, const Vector& freq, const Vector& maxFreq, const Vector& blend) const
    {
        using Kernel = MorphingWaveTableRead<Number, Size>;
        const struct
        {
            const AdaptiveWaveTableLevels& m_bands;
            struct
            {
                const Vector& m_phase;
                const Vector& m_frequency;
                const Vector& m_limit;
                const Vector& m_blend;
            } m_playback;
        } input{x_adaptiveWaveTableLevels, {phase, freq, maxFreq, blend}};

        auto banks = Banks();
        return Kernel::Process(banks, input);
    }

    Vector StartValue(const Vector& blend, const Vector& freq, const Vector& maxFreq) const
    {
        return Evaluate(Vector(), freq, maxFreq, blend);
    }

    Vector CenterValue(const Vector& blend, const Vector& freq, const Vector& maxFreq) const
    {
        return Evaluate(Vector::Splat(static_cast<Number>(0.5)), freq, maxFreq, blend);
    }
};

using MorphingWaveTable = MorphingWaveTableGeneric<float, 1>;
