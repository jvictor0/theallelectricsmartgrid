#pragma once

#include "SnapshotUIState.hpp"
#include "DeepVocoderFrame32.hpp"
#include "DeepVocoderFrameHost32.hpp"
#include "DeepVocoderNote32.hpp"
#include "DeepVocoderThreshold32.hpp"
#include "PartialMachineCapture32.hpp"
#include "PartialMachineCaptureHost32.hpp"
#include "SpectralTrackerCore.hpp"
#include "PhaseUtils.hpp"
#include "SampleTimer.hpp"
#include "Oversample.hpp"
#include "TheNonagon.hpp"
#include <algorithm>
#include <atomic>
#include <array>
#include <type_traits>
#include <optional>

// Analysis runs at the host rate: the engine-rate input is decimated inside,
// and atom frequencies stay in cycles per host sample. Voice pitches are in
// cycles per engine sample; the UI state uses cycles per host sample.
//
struct DeepVocoder
{
    static constexpr size_t x_oversample = SampleTimer::x_oversample;
    using InputDecimator = DownsamplerGeneric<float, 1, 8, x_oversample>;
    using GeneratedTracker = decltype(DeepVocoderNote32::State::m_tracker);
    using Tracker = SpectralTrackerCore<decltype(GeneratedTracker::m_model)>;
    using Atom = Tracker::Atom;
    using AtomPositions = decltype(GeneratedTracker::m_previousToCurrent);
    using VoiceStates = decltype(DeepVocoderNote32::State::m_voices);
    using Controls = decltype(DeepVocoderNote32::Input::m_controls);
    using Capture = SpectralCaptureStorage::Capture;
    using CaptureHost = std::conditional_t<x_oversample == 4, PartialMachineCapture32, PartialMachineCaptureHost32>;
    using FrameHop = std::conditional_t<x_oversample == 4, DeepVocoderFrame32<float, 1>, DeepVocoderFrameHost32<float, 1>>;
    static constexpr size_t x_tableSize = Tracker::x_tableSize;
    static constexpr size_t x_maxComponents = Tracker::x_maxComponents;
    static constexpr size_t x_H = Tracker::x_H;
    static constexpr size_t x_noAtom = Tracker::x_maxAtoms;
    static constexpr size_t x_numVoices = TheNonagonInternal::x_numVoices;

    static float MagnitudeThreshold(float omegaCenter, float omegaTest, float slopeUp, float slopeDown, float gainThreshold)
    {
        return DeepVocoderThreshold32::Evaluate(DeepVocoderThreshold32::Input{omegaCenter, omegaTest, slopeUp, slopeDown, gainThreshold});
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

    static_assert(x_numVoices == std::tuple_size_v<VoiceStates>);
    using VoiceControls = decltype(FrameHop::Input::m_controls);
    using TrackingInput = decltype(FrameHop::Input::m_tracking);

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

        TrackingInput Tracking() const
        {
            return {std::min(m_numAtoms, Tracker::x_maxAtoms), m_slewUp.m_expParam, m_slewDown.m_expParam};
        }
    };

    struct TrackerView
    {
        Tracker::TrackerView m_model;
        AtomPositions& m_previousToCurrent;
    };

    struct StateView
    {
        TrackerView m_tracker;
        VoiceStates& m_voices;
    };

    StateView BorrowVocoder(AtomPositions& positions)
    {
        return {{m_tracker.BorrowTracker(), positions}, m_voiceState};
    }

    static float AtomFrequency(const Atom& atom)
    {
        return std::get<5>(atom);
    }

    static float AtomMagnitude(const Atom& atom)
    {
        return std::get<6>(atom);
    }

    static Controls ReadControls(const VoiceInput& input)
    {
        return {input.m_gainThreshold.m_expParam, input.m_slopeUp.m_expParam, input.m_slopeDown.m_expParam,
            input.m_pitchRatioPre.m_expParam, input.m_pitchCenter, input.m_pitchRatioPost};
    }

    static VoiceControls ReadVoiceControls(const Input& input)
    {
        VoiceControls controls;
        for (size_t voice = 0; voice < x_numVoices; ++voice)
        {
            const auto values = ReadControls(input.m_voiceInput[voice]);
            controls[voice] = {values.m_gainThreshold, values.m_slopeUp, values.m_slopeDown,
                values.m_pitchPre, values.m_pitchCenter, values.m_pitchPost};
        }

        return controls;
    }

    void Process(float inputSample, const Input& input)
    {
        const float filtered = m_inputDecimator.Process(InputDecimator::Vector::Splat(inputSample))[0];
        if (CaptureHost::Process(m_capture, CaptureHost::Input{filtered}))
        {
            struct FrameView
            {
                const Capture& m_capture;
                SpectralCaptureStorage::HannWindow m_hann;
                StateView m_vocoder;
            };

            AtomPositions positions;
            FrameView state{m_capture, {}, BorrowVocoder(positions)};
            FrameHop::Process(state, FrameHop::Input{ReadVoiceControls(input), input.Tracking()});
        }
    }

    std::optional<float> TransformNote(size_t index, const Input& input)
    {
        assert(index < x_numVoices);
        AtomPositions positions;
        auto state = BorrowVocoder(positions);
        const auto pitch = DeepVocoderNote32::Process(state, DeepVocoderNote32::Input{
            index, ReadControls(input.m_voiceInput[index]), input.m_enabled, static_cast<float>(x_oversample)});
        return pitch.m_present ? std::optional<float>{pitch.m_value} : std::nullopt;
    }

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
            const auto& [controls, atomIndex] = m_voiceState[i];
            const auto& [gain, slopeUp, slopeDown, pitchPre, pitchCenter, pitchPost] = controls;
            uiState->m_voiceUIState[i].m_threshold.store(gain);
            uiState->m_voiceUIState[i].m_slopeUp.store(slopeUp);
            uiState->m_voiceUIState[i].m_slopeDown.store(slopeDown);
            uiState->m_voiceUIState[i].m_pitchCenter.store(pitchCenter * pitchPre * static_cast<float>(x_oversample));

            if (atomIndex != x_noAtom)
            {
                const auto& atom = m_tracker.m_atoms.m_entries[atomIndex];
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
    Capture m_capture;
    VoiceStates m_voiceState = []
    {
        VoiceStates voices;
        for (auto& voice : voices)
        {
            voice = {std::tuple{0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f}, x_noAtom};
        }

        return voices;
    }();
};
