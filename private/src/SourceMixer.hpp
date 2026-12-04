#pragma once

#include "Filter.hpp"
#include "TPTSVFFilter.hpp"
#include "SourceMixerSnapshot.hpp"
#include "PhaseUtils.hpp"
#include "AudioInputBuffer.hpp"
#include "SourceMixerColors.hpp"
#include "SampleTimer.hpp"
#include "ScopeWriter.hpp"
#include "SmartGridOneScopeEnums.hpp"
#include "Slew.hpp"

struct SourceMixer
{
    enum class MonitorPosition : uint8_t
    {
        Center,
        FrontLeft,
        FrontRight,
        RearLeft,
        RearRight,
        Muted,
    };

    static constexpr size_t x_numSources = 4;
    static constexpr size_t x_numPhysicalInputChannels = x_numSources;

    struct Pan
    {
        float m_x;
        float m_y;
    };

    static constexpr Pan MonitorPan(MonitorPosition position)
    {
        switch (position)
        {
            case MonitorPosition::FrontLeft: return {0, 1};
            case MonitorPosition::FrontRight: return {1, 1};
            case MonitorPosition::RearLeft: return {0, 0};
            case MonitorPosition::RearRight: return {1, 0};
            case MonitorPosition::Center:
            case MonitorPosition::Muted: return {0.5f, 0.5f};
        }

        assert(false);
        return {0.5f, 0.5f};
    }

    static SmartGrid::Color GetColor(size_t i)
    {
        if (i < SourceMixerColors::x_colors.size())
        {
            return SourceMixerColors::x_colors[i];
        }

        return SmartGrid::Color::White;
    }

    struct Source
    {
        struct Input
        {
            float m_input;
            PhaseUtils::ZeroedExpParam m_gain;
            PhaseUtils::ExpParam m_hpCutoff;
            PhaseUtils::ExpParam m_lpFactor;
            MonitorPosition m_monitorPosition = MonitorPosition::Muted;

            Input()
                : m_input{}
                , m_gain(8.0f)
                , m_hpCutoff(SampleTimer::HzToCycPerSamp(20.0), SampleTimer::HzToCycPerSamp(20000.0))
                , m_lpFactor(1.0, 1000.0)
            {
            }
        };

        struct UIState
        {
            std::atomic<uint32_t> m_color{SmartGrid::Color::White.To32Bit()};

            SmartGrid::Color Color()
            {
                return SmartGrid::Color::From32Bit(m_color.load());
            }
        };

        using Vector = MultiChannelNumber<float, 1>;

        Source()
            : m_output()
        {
        }

        void Process(const Input& input)
        {
            float gain = input.m_gain.m_expParam;
            float hpCutoff = input.m_hpCutoff.m_expParam;
            float lpFactor = input.m_lpFactor.m_expParam;
            Vector sample = Vector::Splat(input.m_input * gain);

            m_hpFilter.SetCutoffAndResonance(Vector::Splat(hpCutoff), Vector());
            m_lpFilter.SetCutoffAndResonance(Vector::Splat(hpCutoff * lpFactor), Vector());
            m_lpFilter.Process(sample);
            m_hpFilter.Process(m_lpFilter.GetLowPass());
            m_output = m_hpFilter.GetHighPass();

            m_preFilterScopeSample = sample[0];
            m_postFilterScopeSample = m_output[0];
        }

        Vector m_output;

        TPTSVFLowPassFilterGeneric<float, 1> m_lpFilter;
        TPTSVFHighPassFilterGeneric<float, 1> m_hpFilter;
        float m_preFilterScopeSample = 0.0f;
        float m_postFilterScopeSample = 0.0f;
    };

    struct Input
    {
        Source::Input m_sources[x_numSources];
        bool m_deepVocoderSend[x_numSources];

        Input()
        {
            for (size_t i = 0; i < x_numSources; ++i)
            {
                m_deepVocoderSend[i] = false;
            }
        }

        void SetInputs(const AudioInputBuffer& audioInputBuffer)
        {
            for (size_t i = 0; i < x_numSources; ++i)
            {
                m_sources[i].m_input = i < audioInputBuffer.m_numInputs ? audioInputBuffer.m_input[i] : 0.0f;
            }
        }
    };

    // Each stereo source shares one coefficient set. Pack the four independent
    // sources into response lanes instead of evaluating identical stereo lanes.
    //
    struct Snapshot : PowerResponseSnapshot<x_numSources>
    {
        TPTSVFHighPassFilterGeneric<float, x_numSources>::Snapshot m_hp;
        TPTSVFLowPassFilterGeneric<float, x_numSources>::Snapshot m_lp;

        struct PreparedResponse
        {
            decltype(m_hp)::PreparedResponse m_hp;
            decltype(m_lp)::PreparedResponse m_lp;
        };

        void PrepareResponse(PreparedResponse& response) const
        {
            m_hp.PrepareResponse(response.m_hp);
            m_lp.PrepareResponse(response.m_lp);
        }

        ResponseVector MagnitudeSquaredResponses(const Frequency& frequency, const PreparedResponse& response) const
        {
            return m_hp.MagnitudeSquaredResponses(frequency, response.m_hp)
                * m_lp.MagnitudeSquaredResponses(frequency, response.m_lp);
        }

        ResponseVector MagnitudeSquaredResponses(const Frequency& frequency) const override
        {
            return m_hp.MagnitudeSquaredResponses(frequency) * m_lp.MagnitudeSquaredResponses(frequency);
        }
    };


    struct UIState : TransferFunctionGeneric<Snapshot>
    {
        using TransferFunctionGeneric<Snapshot>::TransferFunctionGeneric;

        Source::UIState m_sources[x_numSources];
        
        SmartGrid::Color Color(size_t i)
        {
            if (i < x_numSources)
            {
                return m_sources[i].Color();
            }

            return SmartGrid::Color::White;
        }
    };

    SampledSnapshotWriter<UIState> m_responseSampler;

    Snapshot MakeSnapshot() const
    {
        const auto captured = SourceMixerSnapshot<float, x_numSources>::Process(*this);
        Snapshot snapshot;
        snapshot.m_hp = AdaptSVFCoefficients<decltype(snapshot.m_hp)::Coefficients>(captured.m_highPass);
        snapshot.m_lp = AdaptSVFCoefficients<decltype(snapshot.m_lp)::Coefficients>(captured.m_lowPass);
        return snapshot;
    }

    void SetupUIState(UIState* uiState)
    {
        m_responseSampler.Bind(uiState);
        for (size_t i = 0; i < x_numSources; ++i)
        {
            uiState->m_sources[i].m_color.store(GetColor(i).To32Bit());
        }
    }

    void Process(const Input& input)
    {
        MultiChannelNumber<float, x_numSources> preFilter;
        MultiChannelNumber<float, x_numSources> postFilter;
        for (size_t i = 0; i < x_numSources; ++i)
        {
            m_sources[i].Process(input.m_sources[i]);
            preFilter[i] = m_sources[i].m_preFilterScopeSample;
            postFilter[i] = m_sources[i].m_postFilterScopeSample;
        }

        m_responseSampler.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
        m_preFilterScopeWriter.Write(preFilter);
        m_postFilterScopeWriter.Write(postFilter);
    }

    float GetDeepVocoderInput(const Input& input)
    {
        float dvInput = 0.0f;
        for (size_t i = 0; i < x_numSources; ++i)
        {
            if (input.m_deepVocoderSend[i])
            {
                dvInput += 0.5f * m_sources[i].m_output[0];
            }
        }

        return dvInput;
    }

    bool IsVocoderEnabled(const Input& input)
    {
        for (size_t i = 0; i < x_numSources; ++i)
        {
            if (input.m_deepVocoderSend[i])
            {
                return true;
            }
        }
        
        return false;
    }

    void SetupScopeWriters(ScopeWriterInput<x_numSources>* scopeWriter)
    {
        m_preFilterScopeWriter = ScopeWriterHolderGeneric<x_numSources>(scopeWriter,
            static_cast<size_t>(SmartGridOne::QuadScopes::SourcePreFilter));
        m_postFilterScopeWriter = ScopeWriterHolderGeneric<x_numSources>(scopeWriter,
            static_cast<size_t>(SmartGridOne::QuadScopes::SourcePostFilter));
    }

    ScopeWriterHolderGeneric<x_numSources> m_preFilterScopeWriter;
    ScopeWriterHolderGeneric<x_numSources> m_postFilterScopeWriter;
    Source m_sources[x_numSources];
};
