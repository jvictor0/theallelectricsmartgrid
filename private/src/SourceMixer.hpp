#pragma once

#include "Filter.hpp"
#include "TPTSVFFilter.hpp"
#include "SourceMixerSnapshot.hpp"
#include "SourceMixerStrip.hpp"
#include "SourceMixerInit.hpp"
#include "SourceMixerModule.hpp"
#include "SourceMixerVocoderFeed.hpp"
#include "SmartGridOneEncoders.hpp"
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
        static constexpr float x_minCutoff = SampleTimer::HzToCycPerSamp(20.0);

        struct LiveInput
        {
            float m_input = 0.0f;
            MonitorPosition m_monitorPosition = MonitorPosition::Muted;
        };

        struct Input : LiveInput
        {
            float m_gain = 0.0f;
            float m_hpCutoff = x_minCutoff;
            float m_lpFactor = 1.0f;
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

        void Publish(Vector preFilter, Vector postFilter)
        {
            m_output = postFilter;
            m_preFilterScopeSample = preFilter[0];
            m_postFilterScopeSample = postFilter[0];
        }

        Vector m_output;

        float m_preFilterScopeSample = 0.0f;
        float m_postFilterScopeSample = 0.0f;
    };

    template<typename StripInput>
    struct MixerInput
    {
        StripInput m_sources[x_numSources];
        bool m_deepVocoderSend[x_numSources]{};

        void SetInputs(const AudioInputBuffer& audioInputBuffer)
        {
            for (size_t i = 0; i < x_numSources; ++i)
            {
                m_sources[i].m_input = i < audioInputBuffer.m_numInputs ? audioInputBuffer.m_input[i] : 0.0f;
            }
        }
    };

    using Input = MixerInput<Source::Input>;
    using LiveInput = MixerInput<Source::LiveInput>;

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
        const auto captured = SourceMixerSnapshot<float, x_numSources>::Process(m_state.m_processor);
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

    using Module = SourceMixerModule<float, 1>;
    Module::State m_state{};

    SourceMixer()
    {
        using Initialize = SourceMixerInit<float, 1>;
        Initialize::Process(m_state, Initialize::Input{Source::x_minCutoff});
    }

    void Process(Input& input)
    {
        using Strip = SourceMixerStrip<float, 1>;
        for (size_t i = 0; i < x_numSources; ++i)
        {
            const auto& source = input.m_sources[i];
            const auto result = Strip::Process(m_state.m_processor.m_sources[i].m_state,
                Strip::Input{source.m_input, source.m_gain, source.m_hpCutoff, source.m_lpFactor});
            m_sources[i].Publish(result.m_preFilter, result.m_postFilter);
        }

        PublishScopes();
    }

    void Process(const LiveInput& input, const SmartGridOneEncoders& encoders)
    {
        Module::Input<SmartGridOneEncoders::ContinuousView<float>> frame{encoders.BorrowContinuousView<float>(), {}};
        for (size_t i = 0; i < x_numSources; ++i)
        {
            frame.m_live.m_samples[i] = input.m_sources[i].m_input;
        }

        const auto result = Module::Process(m_state, frame);
        m_sources[0].Publish(result.m_first.m_preFilter, result.m_first.m_postFilter);
        m_sources[1].Publish(result.m_second.m_preFilter, result.m_second.m_postFilter);
        m_sources[2].Publish(result.m_third.m_preFilter, result.m_third.m_postFilter);
        m_sources[3].Publish(result.m_fourth.m_preFilter, result.m_fourth.m_postFilter);
        PublishScopes();
    }

    void PublishScopes()
    {
        MultiChannelNumber<float, x_numSources> preFilter;
        MultiChannelNumber<float, x_numSources> postFilter;
        for (size_t i = 0; i < x_numSources; ++i)
        {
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

    template<typename StripInput>
    SourceMixerVocoderFeed::Output ReadVocoderFeed(const MixerInput<StripInput>& input) const
    {
        struct Channels
        {
            const Source (&m_sources)[x_numSources];

            float operator[](size_t index) const
            {
                return m_sources[index].m_output[0];
            }
        } channels{m_sources};

        const SourceMixerVocoderFeed::Input<Channels, bool[x_numSources]> feed{{channels}, {input.m_deepVocoderSend}};
        return SourceMixerVocoderFeed::Process(feed);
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
