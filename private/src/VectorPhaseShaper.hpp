#pragma once
#include <cstddef>
#include <cmath>
#include "plugin.hpp"
#include "PhaseUtils.hpp"
#include "SampleTimer.hpp"
#include "MorphingWaveTable.hpp"
#include "Math.hpp"
#include "MultiChannelNumber.hpp"
#include "SampleTop.hpp"
#include "VectorPhaseClock.hpp"
#include "VectorPhaseControls.hpp"
#include "VectorPhaseDutyScale.hpp"
#include "VectorPhaseReadPhase.hpp"
#include "VectorPhaseShaperStep.hpp"
#include "VectorPhaseWarp.hpp"

// Each channel reads its own pair of wavetables; the phase distortion runs
// across all channels at once.
//
template <size_t Size>
struct VectorPhaseShaperGeneric
{
    using Vector = MultiChannelNumber<float, Size>;
    using WaveTable = MorphingWaveTableGeneric<float, Size>;
    using Bank = typename WaveTable::Bank;
    static constexpr float x_maxFreq = SampleTimer::HzToCycPerSamp(19200.0);
    static constexpr float x_dScalePerFreq = 8.0 / SampleTimer::HzToCycPerSamp(19000.0);

    WaveTable m_morphingWaveTable;
    Vector m_phase;
    Vector m_freq;
    Vector m_vKnob;
    Vector m_v;
    Vector m_dKnob;
    Vector m_d;
    Vector m_out;
    Vector m_dScale;
    Vector m_phaseMod;
    SampleTopGeneric<Size> m_top;

    struct Input
    {
        Vector m_freq;
        Vector m_v;
        Vector m_d;
        Vector m_phaseMod;
        Vector m_morphHarmonics;
        Vector m_wtBlend;
        float m_maxFreq;

        Input()
            : m_freq(Vector::Splat(0))
            , m_v(Vector::Splat(0.5))
            , m_d(Vector::Splat(0.5))
            , m_phaseMod(Vector::Splat(0))
            , m_morphHarmonics(Vector::Splat(1))
            , m_wtBlend(Vector::Splat(0))
            , m_maxFreq(x_maxFreq)
        {
        }
    };

    struct StateView
    {
        struct
        {
            Vector& m_phase;
        } m_clock;

        struct
        {
            Vector& m_dKnob;
            Vector& m_d;
            Vector& m_vKnob;
            Vector& m_v;
        } m_controls;

        struct
        {
            struct
            {
                MultiChannelBool<Size>& m_triggered;

                void operator=(const Vector& crossed) const
                {
                    m_triggered = MultiChannelBool<Size>::FromComparison(crossed.Load() != 0.0f);
                }
            } m_crossed;

            typename SampleTopGeneric<Size>::OffsetVector& m_offset;
        } m_top;

        Vector& m_dutyScale;
        typename WaveTable::BanksView m_banks;
    };

    StateView StepState()
    {
        return {{m_phase}, {m_dKnob, m_d, m_vKnob, m_v}, {{m_top.m_triggered}, m_top.m_offset},
            m_dScale, m_morphingWaveTable.Banks()};
    }

    void Process(const Input& input)
    {
        using Kernel = VectorPhaseShaperStep<float, Size>;
        const struct
        {
            const Vector& m_frequency;
            const Vector& m_phaseMod;
            struct
            {
                const Vector& m_dKnob;
                const Vector& m_vKnob;
            } m_knobs;
            Vector m_scalePerFrequency;
            const Vector& m_harmonicLimit;
            const Vector& m_blend;
            const AdaptiveWaveTableLevels& m_bands;
        } stepInput{input.m_freq, input.m_phaseMod, {input.m_d, input.m_v}, Vector::Splat(x_dScalePerFreq),
            input.m_morphHarmonics, input.m_wtBlend, x_adaptiveWaveTableLevels};

        auto state = StepState();
        const auto result = Kernel::Process(state, stepInput);
        m_freq = input.m_freq;
        m_phaseMod = input.m_phaseMod;
        m_out = result.m_sample;
    }

    VectorPhaseShaperGeneric()
        : m_phase(Vector::Splat(0))
        , m_freq(Vector::Splat(0))
        , m_vKnob(Vector::Splat(NAN))
        , m_v(Vector::Splat(0))
        , m_dKnob(Vector::Splat(NAN))
        , m_d(Vector::Splat(0))
        , m_out(Vector::Splat(0))
        , m_dScale(Vector::Splat(1))
        , m_phaseMod(Vector::Splat(0))
    {
        SetDV(Vector::Splat(0.5), Vector::Splat(0.5));
    }

    // At maximum V, keep 4 * freq / d at 19 kHz by narrowing the D range.
    // Since minimum D is (1 - dScale) / 2, dScale = 1 - 8 * freq / limit.
    // Once D reaches 0.5, higher fundamentals can exceed the read-rate limit.
    //
    void SetDScale()
    {
        m_dScale = VectorPhaseDutyScale<float, Size>::Prepare({m_freq, Vector::Splat(x_dScalePerFreq)}).m_scale;
    }

    void SetDV(const Vector& d, const Vector& v)
    {
        using Controls = VectorPhaseControls<float, Size>;
        const typename Controls::Input input{d, v};
        Controls::Process(*this, input);
    }

    void UpdatePhase()
    {
        using Clock = VectorPhaseClock<float, Size>;
        const typename Clock::Input input{m_freq};
        const auto top = Clock::Process(*this, input);
        m_top = {MultiChannelBool<Size>::FromComparison(top.m_crossed.Load() != 0.0f), top.m_offset};
    }

    static Vector PhiVPSQuinticElbow(const Vector& t, const Vector& v, const Vector& d)
    {
        return VectorPhaseWarp<float, Size>::Prepare({t, v, d}).m_phase;
    }

    void Evaluate(const Input& input)
    {
        const Vector phi = VectorPhaseReadPhase<float, Size>::Prepare({
            m_phase, m_phaseMod, m_v, m_d, m_dScale}).m_phase;

        for (size_t i = 0; i < Size; ++i)
        {
            assert(0 <= phi[i]);
            assert(phi[i] < 1);
        }

        m_out = -m_morphingWaveTable.Evaluate(phi, m_freq, input.m_morphHarmonics, input.m_wtBlend);
    }

    Bank* SetLeftBank(Bank* bank)
    {
        return m_morphingWaveTable.SetLeftBank(bank);
    }

    Bank* SetRightBank(Bank* bank)
    {
        return m_morphingWaveTable.SetRightBank(bank);
    }
};

using VectorPhaseShaperInternal = VectorPhaseShaperGeneric<1>;
using TrioVectorPhaseShaper = VectorPhaseShaperGeneric<3>;
