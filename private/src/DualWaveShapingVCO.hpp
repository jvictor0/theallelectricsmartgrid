#pragma once

#include "MachinePadConfig.hpp"

#include "BitCrush.hpp"
#include "DualWaveShapingVCOStep.hpp"
#include "GangedRandomLFO.hpp"
#include "MultiChannelNumber.hpp"
#include "PhaseUtils.hpp"
#include "SmartGridOneEncoders.hpp"
#include "ScopeWriter.hpp"
#include "SmartGridOneScopeEnums.hpp"
#include "VectorPhaseShaper.hpp"
#include <cassert>

// Two cross phase-modulated vector phase shapers, crossfaded and bit crushed.
// Processes one sample per call for every channel.
//
template <size_t Size>
struct DualWaveShapingVCOGeneric : MachinePadConfig
{
    using Vector = MultiChannelNumber<float, Size>;
    using VCO = VectorPhaseShaperGeneric<Size>;

    VCO m_vco[2];
    GangedRandomLFO<Size> m_morphRandom[2];
    BitRateReducerGeneric<Size> m_bitRateReducer;
    Vector m_output;

    // Encoder mappings
    //
    PhaseUtils::ExpParamGeneric<float, Size> m_offsetFreqFactorParam;
    PhaseUtils::ExpParamGeneric<float, Size> m_detuneParam;
    PhaseUtils::ZeroedExpParamGeneric<float, Size> m_crossModIndexParam[2];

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
        , m_offsetFreqFactorParam(4.0f)
        , m_detuneParam(1.03f)
    {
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
        // The track pitch slew supplies the base pitch. SetEncoderParams supplies
        // the two exponentiated pitch factors and the normalized Harmonics controls.
        // These bounds match the per-lane Lean HarmonicInputBounds contract.
        //
        for (size_t lane = 0; lane < Size; ++lane)
        {
            const float base = input.m_baseFreq[lane];
            assert(base == 0.0f || (0x1p-96f <= base && base <= 0x1p96f));
            assert(0.5f <= input.m_offsetFreqFactor[lane] && input.m_offsetFreqFactor[lane] <= 8.0f);
            assert(0.5f <= input.m_detune[lane] && input.m_detune[lane] <= 2.0f);
            assert(0.0f <= input.m_morphHarmonics[0][lane] && input.m_morphHarmonics[0][lane] <= 1.0f);
            assert(0.0f <= input.m_morphHarmonics[1][lane] && input.m_morphHarmonics[1][lane] <= 1.0f);
            assert(0.0f <= input.m_bitCrushAmount[lane] && input.m_bitCrushAmount[lane] <= 1.0f);
        }
#endif
        using Core = DualWaveShapingVCOStep<float, Size>;
        struct OscillatorInput
        {
            struct
            {
                const Vector& m_dKnob;
                const Vector& m_vKnob;
            } m_knobs;

            const Vector& m_harmonics;
            const Vector& m_crossModIndex;
        };

        const struct
        {
            OscillatorInput m_first;
            OscillatorInput m_second;
            const Vector& m_baseFreq;
            const Vector& m_offsetFreqFactor;
            const Vector& m_detune;
            const Vector& m_fade;
            const Vector& m_bitCrushAmount;
            Vector m_maxFreq;
            Vector m_scalePerFrequency;
            const AdaptiveWaveTableLevels& m_bands;
            double m_period;
            size_t m_count;
        } coreInput{
            {{input.m_d[0], input.m_v[0]}, input.m_morphHarmonics[0], input.m_crossModIndex[0]},
            {{input.m_d[1], input.m_v[1]}, input.m_morphHarmonics[1], input.m_crossModIndex[1]},
            input.m_baseFreq, input.m_offsetFreqFactor, input.m_detune, input.m_fade, input.m_bitCrushAmount,
            Vector::Splat(VCO::x_maxFreq), Vector::Splat(VCO::x_dScalePerFreq), x_adaptiveWaveTableLevels,
            SampleTimer::x_samplePeriod, Size};

        struct OscillatorState
        {
            typename VCO::StateView m_core;
            Vector& m_sample;
            Vector& m_frequency;
            Vector& m_phaseMod;
        };

        struct
        {
            OscillatorState m_first;
            OscillatorState m_second;
            typename BitRateReducerGeneric<Size>::State& m_reducer;
        } coreState{
            {m_vco[0].StepState(), m_vco[0].m_out, m_vco[0].m_freq, m_vco[0].m_phaseMod},
            {m_vco[1].StepState(), m_vco[1].m_out, m_vco[1].m_freq, m_vco[1].m_phaseMod},
            m_bitRateReducer};

        struct StateView
        {
            decltype(coreState)& m_core;
            typename GangedRandomLFO<Size>::StateView m_firstMorph;
            typename GangedRandomLFO<Size>::StateView m_secondMorph;
        };

        StateView state{coreState, m_morphRandom[0].BorrowProcessor(), m_morphRandom[1].BorrowProcessor()};
        const auto result = Core::Process(state, coreInput);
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
            m_scopeWriter[j].Write(m_vco[j].m_out);
            m_scopeWriter[j].RecordStarts(m_vco[j].m_top);
        }
    }

    void SetEncoderParams(
        SmartGridOneEncoders& encoders,
        Input& input,
        size_t track,
        const Vector& baseFreq)
    {
        using Param = SmartGridOneEncoders::Param;

        input.m_baseFreq = baseFreq;
        input.m_morphHarmonics[0] = encoders.GetValue<Size>(Param::Harmonics1, track);
        input.m_morphHarmonics[1] = encoders.GetValue<Size>(Param::Harmonics2, track);

        input.m_v[0] = encoders.GetValue<Size>(Param::VPSV1, track);
        input.m_v[1] = encoders.GetValue<Size>(Param::VPSV2, track);
        input.m_d[0] = encoders.GetValue<Size>(Param::VPSD1, track);
        input.m_d[1] = encoders.GetValue<Size>(Param::VPSD2, track);
        input.m_crossModIndex[0] = m_crossModIndexParam[0].Update(encoders.GetValue<Size>(Param::PhaseMod1, track));
        input.m_crossModIndex[1] = m_crossModIndexParam[1].Update(encoders.GetValue<Size>(Param::PhaseMod2, track));

        input.m_fade = encoders.GetValue<Size>(Param::OscillatorMix, track);
        input.m_bitCrushAmount = encoders.GetValue<Size>(Param::BitReduction, track);
        input.m_offsetFreqFactor = m_offsetFreqFactorParam.Update(encoders.GetValue<Size>(Param::PitchOffset, track));
        input.m_detune = m_detuneParam.Update(encoders.GetValue<Size>(Param::OscillatorDetune, track));
    }
};

using DualWaveShapingVCO = DualWaveShapingVCOGeneric<1>;
using TrioDualWaveShapingVCO = DualWaveShapingVCOGeneric<3>;
