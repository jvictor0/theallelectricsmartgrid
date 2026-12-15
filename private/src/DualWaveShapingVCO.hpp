#pragma once

#include "MachinePadConfig.hpp"

#include "DualVCOInit.hpp"
#include "DualVCOMapping.hpp"
#include "DualVCOPrepared.hpp"
#include "GangedRandomLFOResetProcessor.hpp"
#include "RandomSeed.hpp"
#include "MultiChannelNumber.hpp"
#include "PhaseUtils.hpp"
#include "SmartGridOneEncoders.hpp"
#include "ScopeWriter.hpp"
#include "SmartGridOneScopeEnums.hpp"
#include "VectorPhaseShaper.hpp"
#include <cassert>
#include <utility>

// Two cross phase-modulated vector phase shapers, crossfaded and bit crushed.
// Processes one sample per call for every channel.
//
template <size_t Size>
struct DualWaveShapingVCOGeneric : MachinePadConfig
{
    using Vector = MultiChannelNumber<float, Size>;
    using VCO = VectorPhaseShaperGeneric<Size>;

    using Bank = typename VCO::Bank;
    using Module = DualVCOMapping<float, Size>;
    using Prepared = DualVCOPrepared<float, Size>;
    using Initialize = DualVCOInit<float, Size>;
    typename Module::State m_state{};
    Vector m_output;

    template<class Observe>
    decltype(auto) VisitOscillator(size_t index, Observe&& observe)
    {
        auto& core = m_state.m_processor.m_core.m_core;
        return index == 0 ? observe(core.m_first) : observe(core.m_second);
    }

    template<class Observe>
    decltype(auto) VisitOscillator(size_t index, Observe&& observe) const
    {
        const auto& core = m_state.m_processor.m_core.m_core;
        return index == 0 ? observe(core.m_first) : observe(core.m_second);
    }

    SampleTopGeneric<Size> GetTop(size_t index) const
    {
        return VisitOscillator(index, [](const auto& oscillator)
        {
            const auto& top = oscillator.m_core.m_top;
            return SampleTopGeneric<Size>{MultiChannelBool<Size>::FromComparison(top.m_crossed.Load() != 0.0f),
                top.m_offset};
        });
    }

    float MorphValue(size_t oscillator, size_t lane) const
    {
        const auto& core = m_state.m_processor.m_core;
        return oscillator == 0 ? core.m_firstMorph.m_playback.m_output[lane]
            : core.m_secondMorph.m_playback.m_output[lane];
    }

    template<class Observe>
    decltype(auto) VisitMorph(size_t oscillator, Observe&& observe)
    {
        auto& core = m_state.m_processor.m_core;
        return oscillator == 0 ? observe(core.m_firstMorph) : observe(core.m_secondMorph);
    }

    void SetMorphSeed(size_t oscillator, uint64_t seed)
    {
        using Reset = GangedRandomLFOResetProcessor<float, Size>;
        VisitMorph(oscillator, [seed](auto& morph)
        {
            Reset::Process(morph, typename Reset::Input{seed});
        });
    }

    Bank* SetLeftBank(size_t oscillator, Bank* bank)
    {
        return VisitOscillator(oscillator, [&](auto& state)
        {
            return std::exchange(state.m_core.m_banks.m_left.m_bank, bank);
        });
    }

    Bank* SetRightBank(size_t oscillator, Bank* bank)
    {
        return VisitOscillator(oscillator, [&](auto& state)
        {
            return std::exchange(state.m_core.m_banks.m_right.m_bank, bank);
        });
    }

    ScopeWriterHolderGeneric<Size> m_scopeWriter[2];

    // Frequencies are in cycles per sample at the processing rate.
    //
    struct Input
    {
        Vector m_v[2];
        Vector m_d[2];
        Vector m_morphHarmonics[2];
        Vector m_crossModIndex[2];
        Vector m_baseFreq;
        Vector m_offsetFreqFactor;
        Vector m_detune;
        Vector m_fade;
        Vector m_bitCrushAmount;

        Input()
            : m_v{Vector::Splat(0.5), Vector::Splat(0.5)}
            , m_d{Vector::Splat(0.5), Vector::Splat(0.5)}
            , m_morphHarmonics{Vector::Splat(0), Vector::Splat(0)}
            , m_crossModIndex{Vector::Splat(0), Vector::Splat(0)}
            , m_baseFreq(Vector::Splat(0))
            , m_offsetFreqFactor(Vector::Splat(1))
            , m_detune(Vector::Splat(1))
            , m_fade(Vector::Splat(0))
            , m_bitCrushAmount(Vector::Splat(0))
        {
        }
    };

    DualWaveShapingVCOGeneric()
        : m_output(Vector::Splat(0))
    {
        Initialize::Process(m_state, typename Initialize::Input{NextRandomSeed(), NextRandomSeed()});
    }

    void SetScopeWriters(ScopeWriterInput<Size>* scopeWriter, size_t track)
    {
        m_scopeWriter[0] = ScopeWriterHolderGeneric<Size>(scopeWriter,
            SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::VCO1), track));
        m_scopeWriter[1] = ScopeWriterHolderGeneric<Size>(scopeWriter,
            SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::VCO2), track));
    }

    Vector Process(const Input& input)
    {
        Vector modOut[2];
        return Process(input, modOut);
    }

    Vector Process(const Input& input, Vector (&modOut)[2])
    {
        static_assert(1.0f / 32.0f <= VCO::x_maxFreq && VCO::x_maxFreq <= 1.0f);
#ifndef NDEBUG
        // The track pitch slew supplies the base pitch. The module supplies
        // the two exponentiated pitch factors and the normalized Harmonics controls.
        // These bounds match the per-lane Lean HarmonicInputBounds contract.
        //
        for (size_t lane = 0; lane < Size; ++lane)
        {
            const float base = input.m_baseFreq[lane];
            assert(base == 0.0f || (0x1p-96f <= base && base <= 0x1p96f));
        }

        CheckControls(input.m_offsetFreqFactor, input.m_detune, input.m_morphHarmonics[0],
            input.m_morphHarmonics[1], input.m_bitCrushAmount);
#endif
        using Frame = typename Prepared::template Input<Vector, AdaptiveWaveTableLevels>;
        const Frame frame{{{input.m_baseFreq}, Vector::Splat(VCO::x_maxFreq),
            Vector::Splat(VCO::x_dScalePerFreq), {x_adaptiveWaveTableLevels}, SampleTimer::x_samplePeriod, Size},
            {input.m_v[0], input.m_v[1], input.m_d[0], input.m_d[1], input.m_morphHarmonics[0],
                input.m_morphHarmonics[1], input.m_crossModIndex[0], input.m_crossModIndex[1],
                input.m_fade, input.m_bitCrushAmount, input.m_offsetFreqFactor, input.m_detune}};
        return Publish(Prepared::Process(m_state, frame), modOut);
    }

#ifndef NDEBUG
    static void CheckControls(const Vector& offset, const Vector& detune, const Vector& harmonicsFirst,
        const Vector& harmonicsSecond, const Vector& bitCrush)
    {
        for (size_t lane = 0; lane < Size; ++lane)
        {
            assert(0.5f <= offset[lane] && offset[lane] <= 8.0f);
            assert(0.5f <= detune[lane] && detune[lane] <= 2.0f);
            assert(0.0f <= harmonicsFirst[lane] && harmonicsFirst[lane] <= 1.0f);
            assert(0.0f <= harmonicsSecond[lane] && harmonicsSecond[lane] <= 1.0f);
            assert(0.0f <= bitCrush[lane] && bitCrush[lane] <= 1.0f);
        }
    }
#endif

    template<typename Output>
    Vector Publish(const Output& result, Vector (&modOut)[2])
    {
        modOut[0] = result.m_firstModulation;
        modOut[1] = result.m_secondModulation;
        m_output = result.m_sample;
        WriteScopes();
        return m_output;
    }

    void WriteScopes()
    {
        for (size_t j = 0; j < 2; ++j)
        {
            VisitOscillator(j, [&](const auto& oscillator)
            {
                auto& writer = m_scopeWriter[j];
                writer.Write(oscillator.m_sample);
                const auto& top = oscillator.m_core.m_top;
                const auto triggered = MultiChannelBool<Size>::FromComparison(top.m_crossed.Load() != 0.0f);
                writer.RecordStarts(triggered, top.m_offset);
            });
        }
    }

    Vector Process(const SmartGridOneEncoders& encoders, size_t track, const Vector& baseFreq,
        Vector (&modOut)[2])
    {
        assert(track < SmartGridOneLayout::x_numTrios);
        static_assert(1.0f / 32.0f <= VCO::x_maxFreq && VCO::x_maxFreq <= 1.0f);
#ifndef NDEBUG
        for (size_t lane = 0; lane < Size; ++lane)
        {
            const float base = baseFreq[lane];
            assert(base == 0.0f || (0x1p-96f <= base && base <= 0x1p96f));
        }
#endif
        using Frame = typename Module::template Input<SmartGridOneEncoders::ContinuousView<Vector>, Vector, AdaptiveWaveTableLevels>;
        const Frame frame{encoders.BorrowContinuousView<Vector>(), {track, {{baseFreq}, Vector::Splat(VCO::x_maxFreq),
            Vector::Splat(VCO::x_dScalePerFreq), {x_adaptiveWaveTableLevels}, SampleTimer::x_samplePeriod, Size}}};
        const auto result = Module::Process(m_state, frame);
#ifndef NDEBUG
        const auto& controls = m_state.m_processor.m_spec;
        CheckControls(controls.m_offsetFreqFactor, controls.m_detune, controls.m_harmonicsFirst,
            controls.m_harmonicsSecond, controls.m_bitCrushAmount);
#endif
        return Publish(result, modOut);
    }
};

using DualWaveShapingVCO = DualWaveShapingVCOGeneric<1>;
using TrioDualWaveShapingVCO = DualWaveShapingVCOGeneric<3>;
