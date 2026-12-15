#pragma once

#include "MultibandSaturator4BandCoreGeneric.hpp"
#include "MultibandSaturatorCutoffs.hpp"
#include "MultibandSaturatorPackedTuning.hpp"
#include "MultibandSaturatorTuning.hpp"
#include "MultibandSaturatorSnapshot.hpp"
#include <type_traits>
#include "PhaseUtils.hpp"
#include "Metering.hpp"
#include "SampleTimer.hpp"
#include <algorithm>

template<size_t NumBands, size_t NumChannels>
struct MultibandSaturatorMeter
{
    static_assert(NumBands == 4, "the generated mastering core has four bands");
    static_assert(NumChannels > 0, "shared response capture reads the first audio channel");
    using Core = MultibandSaturator4BandCoreGeneric<float, NumChannels>;
    using Vector = typename Core::Vector;
    using ResponseCore = MultibandSaturator4BandCoreGeneric<float, 1>;
    using Snapshot = GeneratedResponseSnapshot<ResponseCore, &ResponseCore::MagnitudeSquared>;

    Vector m_output{};
    float m_sub = 0;
    MeterGeneric<float, NumChannels> m_meter[NumBands];
    MeterGeneric<float, NumChannels> m_masterMeter;

    struct UIState : TransferFunctionGeneric<Snapshot>
    {
        using TransferFunctionGeneric<Snapshot>::TransferFunctionGeneric;

        MeterReaderGeneric<float, NumChannels> m_meterReader[NumBands];
        MeterReaderGeneric<float, NumChannels> m_masterMeterReader;

        void Process()
        {
            for (auto& meter : m_meterReader)
            {
                meter.Process();
            }

            m_masterMeterReader.Process();
        }
    };

    SampledSnapshotWriter<UIState> m_responseSampler;

    void SetupUIState(UIState* uiState)
    {
        m_responseSampler.Bind(uiState);
        for (size_t i = 0; i < NumBands; ++i)
        {
            uiState->m_meterReader[i].SetMeter(&m_meter[i]);
        }

        uiState->m_masterMeterReader.SetMeter(&m_masterMeter);
    }

    // App coefficients are shared between audio channels. The single UI curve
    // describes common-channel input, including when mono bass is enabled.
    //
    template<typename State>
    Snapshot MakeSnapshot(const State& state) const
    {
        const auto captured = MultibandSaturatorSnapshot<float, NumChannels>::Process(state);
        const auto& tree = captured.m_splitter.m_tree;
        Snapshot snapshot;
        using Section = decltype(snapshot.m_splitter.m_tree.m_value);
        snapshot.m_splitter.m_tree.m_value = AdaptSVFCoefficients<Section>(tree.m_value);
        using LowSection = decltype(snapshot.m_splitter.m_tree.m_low.m_value);
        snapshot.m_splitter.m_tree.m_low.m_value = AdaptSVFCoefficients<LowSection>(tree.m_low.m_value);
        using HighSection = decltype(snapshot.m_splitter.m_tree.m_high.m_value);
        snapshot.m_splitter.m_tree.m_high.m_value = AdaptSVFCoefficients<HighSection>(tree.m_high.m_value);
        for (size_t band = 0; band < NumBands; ++band)
        {
            snapshot.m_bandGain[band] = captured.m_bandGain[band];
        }

        snapshot.m_masterGain = captured.m_masterGain;
        return snapshot;
    }

    template<typename State>
    void PopulateUIStateSample(const State& state)
    {
        m_responseSampler.PopulateUIStateSample([&]
        {
            return MakeSnapshot(state);
        });
    }

    template<typename Output>
    Vector Publish(const Output& result)
    {
        for (size_t band = 0; band < NumBands; ++band)
        {
            m_meter[band].RecordSaturated(result.m_bands[band].m_before, result.m_bands[band].m_after);
        }

        m_masterMeter.RecordSaturated(result.m_master.m_before, result.m_master.m_after);
        m_output = result.m_master.m_after;
        m_sub = result.m_sub[0];
        return m_output;
    }
};

template<size_t NumBands, size_t NumChannels>
struct MultibandSaturator : MultibandSaturatorMeter<NumBands, NumChannels>
{
    using Meter = MultibandSaturatorMeter<NumBands, NumChannels>;
    using Core = typename Meter::Core;
    using Vector = typename Meter::Vector;
    using UIState = typename Meter::UIState;
    using Cutoffs = MultibandSaturatorCutoffs<float, 4>;
    static constexpr bool x_packedTuning = NumChannels == 4;
    using Tuning = std::conditional_t<x_packedTuning, MultibandSaturatorPackedTuning<float, NumChannels>,
        MultibandSaturatorTuning<float, NumChannels>>;

    Core m_core{};

    typename Meter::Snapshot MakeSnapshot() const
    {
        return Meter::MakeSnapshot(m_core.m_state);
    }

    void PopulateUIStateSample()
    {
        Meter::PopulateUIStateSample(m_core.m_state);
    }

    struct Input
    {
        PhaseUtils::ExpParam m_gain[NumBands];
        PhaseUtils::ExpParam m_masterGain;
        PhaseUtils::ExpParam m_bassFreq;
        PhaseUtils::ExpParam m_crossoverFreqFactor[NumBands - 2];

        Input()
        {
            for (size_t i = 0; i < NumBands; ++i)
            {
                m_gain[i] = PhaseUtils::ExpParam(1.0 / 16.0f, 2.0f);
                m_gain[i].m_expParam = 1.0;
            }

            m_masterGain = PhaseUtils::ExpParam(1.0 / 4.0f, 2.0f);
            m_masterGain.m_expParam = 1.0;

            // The crossover range is defined in cycles per host sample, so it keeps
            // its frequencies in Hz at any engine rate.
            //
            m_bassFreq = PhaseUtils::ExpParam(
                SampleTimer::HzToCycPerSamp(SampleTimer::CycPerHostSampToHz(0.5 / 1024.0f)),
                SampleTimer::HzToCycPerSamp(SampleTimer::CycPerHostSampToHz(0.5 / (std::pow(1024, static_cast<float>(NumBands - 2) / (NumBands - 1))))));
            m_bassFreq.Update(0.5);

            for (size_t i = 0; i < NumBands - 2; ++i)
            {
                m_crossoverFreqFactor[i] = PhaseUtils::ExpParam(1.0, 32.0f);
                m_crossoverFreqFactor[i].Update(0.5);
            }
        }

        void PopulateUIState(UIState* uiState)
        {
            uiState->Process();
        }

    };

    void SetCoefficients(const Input& input)
    {
        if constexpr (x_packedTuning)
        {
            Tuning::Process(m_core, input.m_bassFreq.m_expParam,
                input.m_crossoverFreqFactor[0].m_expParam, input.m_crossoverFreqFactor[1].m_expParam,
                input.m_gain[0].m_expParam, input.m_gain[1].m_expParam,
                input.m_gain[2].m_expParam, input.m_gain[3].m_expParam, input.m_masterGain.m_expParam);
        }
        else
        {
            typename Tuning::Input controls{};
            controls.m_masterGain = input.m_masterGain.m_expParam;
            for (size_t band = 0; band < NumBands; ++band)
            {
                controls.m_bandGain[band] = input.m_gain[band].m_expParam;
            }

            // The tuner expects a bank produced by Cutoffs in the same float precision.
            //
            Cutoffs::Process(controls.m_bank, Cutoffs::Input{
                input.m_bassFreq.m_expParam,
                input.m_crossoverFreqFactor[0].m_expParam,
                input.m_crossoverFreqFactor[1].m_expParam});
            Tuning::Process(m_core, controls);
        }
    }

    Vector Process(const Input& input, const Vector& in, bool monoTheBass)
    {
        SetCoefficients(input);
        PopulateUIStateSample();
        typename Core::Input sample{in, monoTheBass};
        m_core.Process(sample);
        return this->Publish(m_core.m_output);
    }

};
