#pragma once

#include "SnapshotUIState.hpp"
#include "Filter.hpp"
#include "DeepVocoderAnalysis32.hpp"
#include "SpectralTrackerCore.hpp"
#include "PhaseUtils.hpp"
#include "SampleTimer.hpp"
#include "Oversample.hpp"
#include "TheNonagon.hpp"
#include <algorithm>
#include <atomic>
#include <limits>
#include <optional>

// Analysis runs at the host rate: the engine-rate input is decimated inside,
// and atom frequencies stay in cycles per host sample. Voice pitches are in
// cycles per engine sample; the UI state uses cycles per host sample.
//
struct DeepVocoder
{
    static constexpr size_t x_oversample = SampleTimer::x_oversample;
    using InputDecimator = DownsamplerGeneric<float, 1, 8, x_oversample>;
    using Tracker = SpectralTrackerCore<decltype(DeepVocoderAnalysis32::State::m_model)>;
    using Atom = Tracker::Atom;
    using AnalysisInput = DeepVocoderAnalysis32::Input;
    using AtomPositions = decltype(DeepVocoderAnalysis32::State::m_previousToCurrent);
    static constexpr size_t x_tableSize = Tracker::x_tableSize;
    static constexpr size_t x_maxComponents = Tracker::x_maxComponents;
    static constexpr size_t x_H = Tracker::x_H;
    static constexpr size_t x_noAtom = Tracker::x_maxAtoms;
    static constexpr size_t x_numVoices = TheNonagonInternal::x_numVoices;

    static float MagnitudeThreshold(float omegaCenter, float omegaTest, float slopeUp, float slopeDown, float gainThreshold)
    {
        float omegaRatioUp = omegaTest / omegaCenter;
        float omegaRatioDown = omegaCenter / omegaTest;
        float omegaRatio = std::max(omegaRatioUp, omegaRatioDown);
        float slope = omegaRatioUp > omegaRatioDown ? slopeUp : slopeDown;
        float factor = std::powf(omegaRatio, slope);
        return gainThreshold * factor;
    }

    struct VoiceInput
    {
        PhaseUtils::ExpParam m_gainThreshold;
        PhaseUtils::ExpParam m_slopeUp;
        PhaseUtils::ExpParam m_slopeDown;
        PhaseUtils::ExpParam m_pitchRatioPre;
        float m_pitchCenter;
        float m_pitchRatioPost;

        VoiceInput()
            : m_gainThreshold(0.001f, 0.2f)
            , m_slopeUp(1.0f / 16.0f, 16.0f)
            , m_slopeDown(1.0f / 16.0f, 16.0f)
            , m_pitchRatioPre(1.0f / 16.0f, 8.0f)
            , m_pitchCenter(0.0f)
            , m_pitchRatioPost(1.0f)
        {
        }
    };

    struct Input
    {
        PhaseUtils::ExpParam m_slewUp;
        PhaseUtils::ExpParam m_slewDown;
        bool m_enabled;
        VoiceInput m_voiceInput[x_numVoices];
        size_t m_numAtoms;

        Input()
            : m_slewUp(SampleTimer::SecondsToHostSamples(0.1) / x_H, SampleTimer::SecondsToHostSamples(10.0) / x_H)
            , m_slewDown(SampleTimer::SecondsToHostSamples(0.5) / x_H, SampleTimer::SecondsToHostSamples(60.0) / x_H)
            , m_enabled(false)
            , m_numAtoms(64)
        {
        }

        void SetSlew(float slewUpKnob, float slewDownKnob)
        {
            m_slewUp.Update(slewUpKnob);
            m_slewDown.Update(slewDownKnob);
        }

        AnalysisInput MakeSpectralInput() const
        {
            const float attack = OPLowPassFilter::AlphaFromNatFreqApprox(
                1.0f / (2.0f * static_cast<float>(M_PI) * m_slewUp.m_expParam))[0];
            const float decay = OPLowPassFilter::AlphaFromNatFreqApprox(
                1.0f / (2.0f * static_cast<float>(M_PI) * m_slewDown.m_expParam))[0];
            return {{1e-4f}, {std::min(m_numAtoms, Tracker::x_maxAtoms), attack, decay}};
        }
    };

    struct TrackerView
    {
        Tracker::TrackerView m_model;
        AtomPositions& m_previousToCurrent;
    };

    static float AtomFrequency(const Atom& atom)
    {
        return std::get<5>(atom);
    }

    static float AtomMagnitude(const Atom& atom)
    {
        return std::get<6>(atom);
    }

    static float EngineOmega(const Atom& atom)
    {
        return AtomFrequency(atom) / static_cast<float>(x_oversample);
    }

    void Process(float inputSample, const Input& input)
    {
        m_inputDecimator.Process(InputDecimator::Vector::Splat(inputSample));
        ++m_inputSubSample;
        if (m_inputSubSample == x_oversample)
        {
            m_inputSubSample = 0;
            ProcessHostFrame(m_inputDecimator.GetOutput()[0], input);
        }
    }

    void ProcessHostFrame(float inputSample, const Input& input)
    {
        m_buffer[m_index % x_tableSize] = inputSample;
        ++m_index;
        if (m_index % x_H == 0)
        {
            Tracker::Window buffer;
            for (size_t i = 0; i < x_tableSize; ++i)
            {
                buffer.m_table[i] = m_buffer[(m_index + i) % x_tableSize] * Math4096::Hann(i);
            }

            m_tracker.m_analysis.Transform(buffer, m_tracker.m_workspace);
            AtomPositions previousToCurrent;
            TrackerView view{m_tracker.BorrowTracker(), previousToCurrent};
            DeepVocoderAnalysis32::Process(view, input.MakeSpectralInput());
            UpdateTrackedVoices(input, previousToCurrent);
        }
    }

    void UpdateTrackedVoices(const Input& input, const AtomPositions& previousToCurrent)
    {
        for (size_t i = 0; i < x_numVoices; ++i)
        {
            auto& voice = m_voiceState[i];
            voice.SetInput(input.m_voiceInput[i]);
            if (voice.m_atomIndex != x_noAtom)
            {
                voice.m_atomIndex = previousToCurrent[voice.m_atomIndex];
            }

            voice.m_atomicRatio = AtomicRatio(i);
        }
    }

    float AtomicRatio(size_t index) const
    {
        const auto& voice = m_voiceState[index];
        if (voice.m_atomIndex == x_noAtom)
        {
            return 1.0f;
        }

        const auto& atom = m_tracker.m_atoms.m_entries[voice.m_atomIndex];
        float threshold = MagnitudeThreshold(voice.m_pitchCenter * voice.m_pitchRatioPre,
            EngineOmega(atom), voice.m_slopeUp, voice.m_slopeDown, voice.m_gainThreshold);
        return std::max(1.0f, AtomMagnitude(atom) / threshold);
    }

    std::optional<float> TransformNote(size_t index, const Input& input)
    {
        // A triggered note must use its current inputs, independently of FFT analysis cadence.
        //
        auto& voice = m_voiceState[index];
        voice.SetInput(input.m_voiceInput[index]);
        voice.m_atomIndex = x_noAtom;
        if (!input.m_enabled)
        {
            return voice.m_pitchCenter * voice.m_pitchRatioPost;
        }

        float targetOmega = voice.m_pitchCenter * voice.m_pitchRatioPre;
        float bestScore = std::numeric_limits<float>::min();
        for (size_t i = 0; i < m_tracker.m_count; ++i)
        {
            const auto& atom = m_tracker.m_atoms.m_entries[i];
            float threshold = MagnitudeThreshold(targetOmega, EngineOmega(atom),
                voice.m_slopeUp, voice.m_slopeDown, voice.m_gainThreshold);
            float magnitude = AtomMagnitude(atom);
            if (magnitude < threshold)
            {
                continue;
            }

            float score = magnitude / threshold;
            if (bestScore < score)
            {
                bestScore = score;
                voice.m_atomIndex = i;
            }
        }

        if (voice.m_atomIndex == x_noAtom)
        {
            return std::nullopt;
        }

        return EngineOmega(m_tracker.m_atoms.m_entries[voice.m_atomIndex]) * voice.m_pitchRatioPost;
    }

    struct VoiceState
    {
        float m_gainThreshold;
        float m_slopeUp;
        float m_slopeDown;
        float m_pitchCenter;
        float m_pitchRatioPre;
        float m_pitchRatioPost;
        float m_atomicRatio;
        size_t m_atomIndex;

        VoiceState()
            : m_gainThreshold(0.0f)
            , m_slopeUp(1.0f)
            , m_slopeDown(1.0f)
            , m_pitchCenter(0.0f)
            , m_pitchRatioPre(1.0f)
            , m_pitchRatioPost(1.0f)
            , m_atomicRatio(1.0f)
            , m_atomIndex(x_noAtom)
        {
        }

        void SetInput(const VoiceInput& input)
        {
            m_gainThreshold = input.m_gainThreshold.m_expParam;
            m_slopeUp = input.m_slopeUp.m_expParam;
            m_slopeDown = input.m_slopeDown.m_expParam;
            m_pitchCenter = input.m_pitchCenter;
            m_pitchRatioPre = input.m_pitchRatioPre.m_expParam;
            m_pitchRatioPost = input.m_pitchRatioPost;
        }
    };

    struct UISnapshot
    {
        size_t m_numFrequencies;
        float m_frequencies[x_maxComponents];
        float m_magnitudes[x_maxComponents];
    };

    struct UIState : SnapshotUIState<UISnapshot>
    {
        struct VoiceUIState
        {
            std::atomic<float> m_threshold;
            std::atomic<float> m_slopeUp;
            std::atomic<float> m_slopeDown;
            std::atomic<float> m_pitchCenter;
            std::atomic<float> m_usedOmega;
            std::atomic<float> m_atomMagnitude;

            float MagnitudeThreshold(float testFrequency) const
            {
                float omegaCenter = m_pitchCenter.load();
                if (omegaCenter <= 0.0f)
                {
                    return 0.0f;
                }

                return DeepVocoder::MagnitudeThreshold(omegaCenter, testFrequency, m_slopeUp.load(), m_slopeDown.load(), m_threshold.load());
            }
        };
        
        VoiceUIState m_voiceUIState[x_numVoices];

        UIState()
            : m_voiceUIState{}
        {
            for (size_t i = 0; i < x_numVoices; ++i)
            {
                m_voiceUIState[i].m_threshold.store(0.0f);
                m_voiceUIState[i].m_slopeUp.store(1.0f);
                m_voiceUIState[i].m_slopeDown.store(1.0f);
                m_voiceUIState[i].m_pitchCenter.store(0.0f);
                m_voiceUIState[i].m_usedOmega.store(0.0f);
                m_voiceUIState[i].m_atomMagnitude.store(0.0f);
            }
        }

        float GetThreshold(size_t index)
        {
            return m_voiceUIState[index].m_threshold.load();
        }

        float GetSlopeUp(size_t index)
        {
            return m_voiceUIState[index].m_slopeUp.load();
        }

        float GetSlopeDown(size_t index)
        {
            return m_voiceUIState[index].m_slopeDown.load();
        }

        float GetPitchCenter(size_t index)
        {
            return m_voiceUIState[index].m_pitchCenter.load();
        }

        size_t GetNumFrequencies() const
        {
            return GetCurrentSnapshot().m_numFrequencies;
        }

        float GetFrequency(size_t index) const
        {
            return GetCurrentSnapshot().m_frequencies[index];
        }

        float GetMagnitude(size_t index) const
        {
            return GetCurrentSnapshot().m_magnitudes[index];
        }

        float GetUsedOmega(size_t index)
        {
            return m_voiceUIState[index].m_usedOmega.load();
        }

        float GetAtomMagnitude(size_t index)
        {
            return m_voiceUIState[index].m_atomMagnitude.load();
        }
    };

    void PopulateUIState(UIState* uiState)
    {
        for (size_t i = 0; i < x_numVoices; ++i)
        {
            uiState->m_voiceUIState[i].m_threshold.store(m_voiceState[i].m_gainThreshold);
            uiState->m_voiceUIState[i].m_slopeUp.store(m_voiceState[i].m_slopeUp);
            uiState->m_voiceUIState[i].m_slopeDown.store(m_voiceState[i].m_slopeDown);
            uiState->m_voiceUIState[i].m_pitchCenter.store(m_voiceState[i].m_pitchCenter * m_voiceState[i].m_pitchRatioPre * static_cast<float>(x_oversample));
            
            if (m_voiceState[i].m_atomIndex != x_noAtom)
            {
                const auto& atom = m_tracker.m_atoms.m_entries[m_voiceState[i].m_atomIndex];
                uiState->m_voiceUIState[i].m_usedOmega.store(AtomFrequency(atom));
                uiState->m_voiceUIState[i].m_atomMagnitude.store(AtomMagnitude(atom));
            }
            else
            {
                uiState->m_voiceUIState[i].m_usedOmega.store(-1.0);
                uiState->m_voiceUIState[i].m_atomMagnitude.store(0.0f);
            }
        }

        UISnapshot& snapshot = uiState->BeginSnapshot();
        size_t numFreqs = m_tracker.m_count;

        for (size_t i = 0; i < numFreqs; ++i)
        {
            snapshot.m_frequencies[i] = AtomFrequency(m_tracker.m_atoms.m_entries[i]);
            snapshot.m_magnitudes[i] = AtomMagnitude(m_tracker.m_atoms.m_entries[i]);
        }

        snapshot.m_numFrequencies = numFreqs;
        uiState->CommitSnapshot();
    }

    Tracker m_tracker;
    InputDecimator m_inputDecimator;
    size_t m_inputSubSample = 0;
    float m_buffer[x_tableSize]{};
    size_t m_index = 0;
    VoiceState m_voiceState[x_numVoices];
};
