#pragma once

#include "SmartGridInclude.hpp"
#include <JuceHeader.h>
#include <limits>
#include <vector>
#include "PathDrawer.hpp"
#include "SmartGridOneMainVisualizerComponent.hpp"
#include "SmartGridOneModulators.hpp"
#include "SmartGridOneScopeEnums.hpp"
#include "ModulatorTimeAxisComponent.hpp"

struct ScopeComponent : public ModulatorTimeAxisComponent
{
    enum class ScopeType
    {
        Audio,
        Control,
    };

    static constexpr size_t x_voicesPerTrack = 3;
    ScopeReaderFactory m_scopeReaderFactory;
    static constexpr size_t x_numAudioSamples = 1024;
    static constexpr size_t x_numControlSamples = 256;
    std::atomic<size_t>* m_voiceIx;
    size_t m_scopeIx;
    ScopeWriter* m_scopeWriter;
    TheNonagonSquiggleBoyInternal::UIState* m_uiState;

    int* m_voiceOffset;
    ScopeType m_scopeType;

    ScopeComponent(
        size_t scopeIx,
        ScopeWriter* scopeWriter,
        int* voiceOffset,
        ScopeType scopeType,
        TheNonagonSquiggleBoyInternal::UIState* uiState)
        : ModulatorTimeAxisComponent()
        , m_scopeReaderFactory(scopeWriter, uiState->m_squiggleBoyUIState.m_activeTrack.load(), scopeIx,
            scopeType == ScopeType::Control ? x_numControlSamples : x_numAudioSamples)
        , m_voiceIx(&uiState->m_squiggleBoyUIState.m_activeTrack)
        , m_scopeIx(scopeIx)
        , m_scopeWriter(scopeWriter)
        , m_uiState(uiState)
        , m_voiceOffset(voiceOffset)
        , m_scopeType(scopeType)
    {
        if (scopeType == ScopeType::Control)
        {
            Configure(uiState, Mode::Voice, SmartGridOne::ControlScopeToModulatorIndex(scopeIx), voiceOffset);
        }
    }

    void Draw(juce::Graphics& g, juce::Rectangle<int> boundsRect) override
    {
        if (DrawTimeAxis(g, boundsRect))
        {
            return;
        }

        // Fill background
        //
        g.fillAll(juce::Colours::black);

        auto bounds = boundsRect.toFloat();
        auto width = bounds.getWidth();
        auto height = bounds.getHeight();

        float yScale = m_scopeType == ScopeType::Audio ? 0.5f : 0.9f;
        float yOffset = m_scopeType == ScopeType::Audio ? 0.5f : 0.05f;
        PathDrawer pathDrawer(height, width, bounds.getX(), bounds.getY());

        // Draw center line
        //
        g.setColour(juce::Colours::darkgrey);
        g.drawLine(bounds.getX(), bounds.getY() + height * 0.5f,
                bounds.getX() + width, bounds.getY() + height * 0.5f, 1.0f);

        int voiceOffset = *m_voiceOffset;
        int numLoops = voiceOffset == -1 ? x_voicesPerTrack : 1;
        size_t voiceIxFixed = m_voiceIx->load() * x_voicesPerTrack;

        for (int i = 0; i < numLoops; ++i)
        {
            size_t voiceIx = voiceIxFixed;

            if (voiceOffset != -1)
            {
                voiceIx += voiceOffset;
            }
            else
            {
                voiceIx += i;
                if (m_uiState->m_nonagonUIState.m_muted[voiceIx].load())
                {
                    continue;
                }
            }

            m_scopeReaderFactory.SetVoiceIx(voiceIx % x_voicesPerTrack);
            m_scopeReaderFactory.SetScopeIx(SmartGridOne::VoiceScopeIndex(m_scopeIx, voiceIx / x_voicesPerTrack));
            ScopeReader scopeReader = m_scopeReaderFactory.Create();

            SmartGrid::Color color = TheNonagonSmartGrid::VoiceColor(voiceIx);
            juce::Colour juceColor(color.m_red, color.m_green, color.m_blue);
            pathDrawer.DrawScopePath(g, juceColor, scopeReader, yScale, yOffset);

            SmartGrid::Color markerColor = color;
            if (m_scopeType == ScopeType::Control)
            {
                size_t modulatorIx = SmartGridOne::ControlScopeToModulatorIndex(m_scopeIx);
                markerColor = GetModulatorColor(static_cast<VoiceModulator>(modulatorIx));
                if (markerColor == SmartGrid::Color::Off)
                {
                    markerColor = color;
                }
            }

            juce::Colour markerJuceColor(markerColor.m_red, markerColor.m_green, markerColor.m_blue);
            pathDrawer.DrawScopeMarker(g, markerJuceColor, scopeReader, yScale, yOffset);
        }
    }

    void OnClick(const juce::MouseEvent& event) override
    {
        ++(*m_voiceOffset);
        if (*m_voiceOffset == static_cast<int>(x_voicesPerTrack))
        {
            *m_voiceOffset = -1;
        }
    }
};

struct PolyphonicScopeComponent : public ModulatorTimeAxisComponent
{
    static constexpr size_t x_numXSamples = ScopeComponent::x_numControlSamples;

    ScopeWriter* m_scopeWriter;
    size_t m_scopeIx;
    size_t m_numVoices;
    SmartGrid::Color m_color;
    float m_yScale;
    float m_yOffset;

    PolyphonicScopeComponent(
        ScopeWriter* scopeWriter,
        size_t scopeIx,
        size_t numVoices,
        SmartGrid::Color color,
        float yScale,
        float yOffset)
        : ModulatorTimeAxisComponent()
        , m_scopeWriter(scopeWriter)
        , m_scopeIx(scopeIx)
        , m_numVoices(numVoices)
        , m_color(color)
        , m_yScale(yScale)
        , m_yOffset(yOffset)
    {
    }

    PolyphonicScopeComponent(TheNonagonSquiggleBoyInternal::UIState* uiState, QuadModulator modulator)
        : PolyphonicScopeComponent(&uiState->m_squiggleBoyUIState.m_quadScopeWriter,
            SmartGridOneModulatorHistory::GetControlScope(*uiState, ModulatorRef(modulator, 0)).m_lane,
            4, GetModulatorColor(modulator),
            0.9f,
            0.05f)
    {
        Configure(uiState, Mode::Quad, static_cast<size_t>(modulator), nullptr);
    }

    void Draw(juce::Graphics& g, juce::Rectangle<int> boundsRect) override
    {
        if (DrawTimeAxis(g, boundsRect))
        {
            return;
        }

        g.fillAll(juce::Colours::black);

        auto bounds = boundsRect.toFloat();
        auto width = bounds.getWidth();
        auto height = bounds.getHeight();

        PathDrawer pathDrawer(height, width, bounds.getX(), bounds.getY());
        juce::Colour juceColor(m_color.m_red, m_color.m_green, m_color.m_blue);

        for (size_t voiceIx = 0; voiceIx < m_numVoices; ++voiceIx)
        {
            ScopeReaderFactory factory(m_scopeWriter, voiceIx, m_scopeIx, x_numXSamples);
            ScopeReader scopeReader = factory.Create();
            pathDrawer.DrawScopePath(g, juceColor, scopeReader, m_yScale, m_yOffset);
            pathDrawer.DrawScopeMarker(g, juceColor, scopeReader, m_yScale, m_yOffset);
        }
    }
};

struct SoundStageComponent : public SmartGridOneMainVisualizerComponent
{
    static constexpr size_t x_scopeIx = 4;
    static constexpr size_t x_numVoices = 9;

    TheNonagonSquiggleBoyInternal::UIState* m_uiState;
    
    SoundStageComponent(TheNonagonSquiggleBoyInternal::UIState* uiState)
        : SmartGridOneMainVisualizerComponent()
        , m_uiState(uiState)
    {
    }

    void Draw(juce::Graphics& g, juce::Rectangle<int> boundsRect) override
    {
        // Fill background
        //
        g.fillAll(juce::Colours::black);
        
        // Get bounds for drawing
        //
        auto bounds = boundsRect.toFloat();
        auto width = bounds.getWidth();
        auto height = bounds.getHeight();
        auto border = 0.15;

        for (size_t i = 0; i < x_numVoices; ++i)
        {
            float xPos = m_uiState->m_squiggleBoyUIState.m_xPos[i].load();
            float yPos = m_uiState->m_squiggleBoyUIState.m_yPos[i].load();
            float volume = m_uiState->m_squiggleBoyUIState.m_trackMeterReader[i / SquiggleBoy::x_voicesPerTrack].GetRMSLinear(i % SquiggleBoy::x_voicesPerTrack);
            auto centerX = width * xPos * (1 - border) + border * width / 2;
            auto centerY = height * (1 - yPos) * (1 - border) + border * height / 2;

            float radius = (0.01 + 0.5 * volume) * std::min(width, height);

            SmartGrid::Color color = TheNonagonSmartGrid::VoiceColor(i);
            g.setColour(juce::Colour(color.m_red, color.m_green, color.m_blue));
            g.fillEllipse(centerX - radius, centerY - radius, radius * 2, radius * 2);
        }
    }
};

struct MelodyRollComponent : public SmartGridOneMainVisualizerComponent
{
    NonagonNoteWriter* m_nonagonNoteWriter;

    MelodyRollComponent(NonagonNoteWriter* nonagonNoteWriter)
        : SmartGridOneMainVisualizerComponent()
        , m_nonagonNoteWriter(nonagonNoteWriter)
    {
    }

    void Draw(juce::Graphics& g, juce::Rectangle<int> boundsRect) override
    {
        // Fill background
        //
        g.fillAll(juce::Colours::black);

        // Get bounds for drawing
        //
        auto bounds = boundsRect.toFloat();
        auto width = bounds.getWidth();
        auto height = bounds.getHeight();

        float maxPitch;
        float minPitch;
        float curPosition;

        ssize_t startIndex;
        ssize_t endIndex;
    
        while (true)
        {
            startIndex = m_nonagonNoteWriter->GetLastStartIndex();

            maxPitch = m_nonagonNoteWriter->GetMaxPitch();
            minPitch = m_nonagonNoteWriter->GetMinPitch();
            curPosition = m_nonagonNoteWriter->GetCurPosition();
            endIndex = m_nonagonNoteWriter->GetIndex();

            if (startIndex == m_nonagonNoteWriter->GetLastStartIndex())
            {
                break;
            }
        }

        for (ssize_t ix = endIndex - 1; ix >= 0; --ix)
        {
            if (endIndex - ix > NonagonNoteWriter::x_numEvents)
            {
                break;
            }

            NonagonNoteWriter::EventData eventData = m_nonagonNoteWriter->Get(ix);
            if (ix < startIndex && eventData.m_startPosition <= curPosition)
            {
                break;
            }

            float endPosition = eventData.m_endPosition;
            if (endPosition == -1)
            {
                endPosition = curPosition;
            }

            float pitch = eventData.m_voltPerOct;
            float position = eventData.m_startPosition;

            float screenY = maxPitch == minPitch ? height * 0.5f : height * (1 - (pitch - minPitch) / (maxPitch - minPitch));
            float border = 0.05;
            screenY = screenY * (1 - border) + height * border / 2;

            float screenXStart = width * position;
            float screenXEnd = width * endPosition;

            SmartGrid::Color color = TheNonagonSmartGrid::VoiceColor(eventData.m_voiceIx);
            g.setColour(juce::Colour(color.m_red, color.m_green, color.m_blue));
            g.drawLine(screenXStart, screenY, screenXEnd, screenY, 1.0f);
        }
    }
};

struct AnalyserComponent : public SmartGridOneMainVisualizerComponent
{
    enum class FilterOverlay
    {
        Voice,
        None,
    };

    static constexpr size_t x_voicesPerTrack = 3;
    TrioWindowedFFT m_windowedFFT;
    std::atomic<size_t>* m_voiceIx;

    int* m_voiceOffset;

    TheNonagonSquiggleBoyInternal::UIState* m_uiState;
    SquiggleBoyWithEncoderBank::UIState::VoiceFilterUIState* m_voiceFilterUIState;

    bool m_logX;
    FilterOverlay m_filterOverlay;
    SampledResponsePlot m_responsePlot;

    AnalyserComponent(
        const TrioWindowedFFT& windowedFFT,
        int* voiceOffset, 
        TheNonagonSquiggleBoyInternal::UIState* uiState)
        : AnalyserComponent(windowedFFT, voiceOffset, uiState, FilterOverlay::Voice)
    {
    }

    AnalyserComponent(
        const TrioWindowedFFT& windowedFFT,
        int* voiceOffset,
        TheNonagonSquiggleBoyInternal::UIState* uiState,
        FilterOverlay filterOverlay)
        : SmartGridOneMainVisualizerComponent()
        , m_voiceIx(&uiState->m_squiggleBoyUIState.m_activeTrack)
        , m_voiceOffset(voiceOffset)
        , m_uiState(uiState)
        , m_voiceFilterUIState(uiState->m_squiggleBoyUIState.m_voiceFilterUIState)
        , m_logX(true)
        , m_filterOverlay(filterOverlay)
    {
        m_windowedFFT = windowedFFT;
    }

    virtual void PrepareResponse(const PathDrawer& drawer, size_t track)
    {
        if (m_filterOverlay == FilterOverlay::Voice)
        {
            drawer.PrepareSampledResponse(m_responsePlot, m_voiceFilterUIState[track]);
        }
    }

    virtual void DrawResponse(juce::Graphics& g, PathDrawer& drawer, SmartGrid::Color color, size_t lane)
    {
        if (m_filterOverlay == FilterOverlay::Voice)
        {
            color = color.Interpolate(SmartGrid::Color::White, 0.5f);
            drawer.DrawSampledFrequencyResponse(g, juce::Colour(color.m_red, color.m_green, color.m_blue),
                m_responsePlot, lane);
        }
    }

    void Draw(juce::Graphics& g, juce::Rectangle<int> boundsRect) override
    {
        g.fillAll(juce::Colours::black);

        auto bounds = boundsRect.toFloat();
        auto width = bounds.getWidth();
        auto height = bounds.getHeight();

        int voiceOffset = *m_voiceOffset;

        size_t baseVoiceIx = m_voiceIx->load() * x_voicesPerTrack;
        m_windowedFFT.Compute(SmartGridOne::VoiceScopeIndex(m_windowedFFT.m_scopeIx, baseVoiceIx / x_voicesPerTrack));
        size_t numLoops = 1;
        if (voiceOffset == -1)
        {
            numLoops = x_voicesPerTrack;
        }

        PathDrawer responseDrawer(height, width, 0, 0);
        responseDrawer.m_logX = m_logX;
        PrepareResponse(responseDrawer, baseVoiceIx / x_voicesPerTrack);

        for (size_t i = 0; i < numLoops; ++i)
        {
            size_t voiceIx = baseVoiceIx + voiceOffset;
            if (voiceOffset == -1)
            {
                voiceIx = baseVoiceIx + i;
                if (m_uiState->m_nonagonUIState.m_muted[voiceIx].load())
                {
                    continue;
                }
            }

            SmartGrid::Color color = TheNonagonSmartGrid::VoiceColor(voiceIx);
            responseDrawer.DrawWindowedDFT(
                g,
                juce::Colour(color.m_red, color.m_green, color.m_blue),
                &m_windowedFFT, voiceIx % x_voicesPerTrack);

            DrawResponse(g, responseDrawer, color, voiceIx % x_voicesPerTrack);
        }
    }

    void OnClick(const juce::MouseEvent& event) override
    {
        ++(*m_voiceOffset);
        if (*m_voiceOffset == static_cast<int>(x_voicesPerTrack))
        {
            *m_voiceOffset = -1;
        }
    }
};

struct SRRResponsePlot
{
    using PlotPowers = std::array<float, PathDrawer::x_numPoints>;
    using ResponseColumn = std::array<SampledTransferFunction::OrderStatistics, 3>;

    struct StagePowers
    {
        TrioFloat m_preSrr;
        TrioFloat m_postSrr;
    };

    static constexpr float x_visiblePower = 1e-6f;
    SampledResponsePlot m_preSrr;
    std::array<ResponseColumn, PathDrawer::x_numPoints> m_postSrr;
    std::array<ResponseColumn, PathDrawer::x_numPoints> m_combined;
    std::vector<StagePowers> m_stagePowers;
    TrioFloat m_srrRate = TrioFloat::Splat(1);
#if TEMPORARY_REDUCE_GPU
    juce::Image m_imageLayer;
#endif

    template<typename Snapshot>
    void Prepare(const PathDrawer& drawer, TransferFunctionGeneric<Snapshot>& state)
    {
        static_assert(Snapshot::x_numLanes == ResponseColumn{}.size());
        auto samples = state.Sample();
        if (!samples.empty())
        {
            m_srrRate = state.m_readSnapshots[samples.front()].m_srrRate;
        }

        m_stagePowers.resize(samples.size());
        m_preSrr.Evaluate(PathDrawer::x_numPoints, drawer.m_logX,
            PathDrawer::x_minFrequency * SampleTimer::x_sampleRate, SampleTimer::x_sampleRate,
            state.NumLanes(), !samples.empty(), [&](size_t i, const auto& frequency, auto* output)
            {
                state.EvaluateAll(samples, frequency, output, [&](auto id, const auto& prepared)
                {
                    const auto& snapshot = state.m_readSnapshots[id];
                    auto& powers = m_stagePowers[id];
                    powers = {state.EvaluateSnapshotResponse(id, [&](const auto& sample, const auto&... response)
                    {
                        return sample.PreSrrPower(prepared, response...);
                    }), snapshot.PostSrrPower(prepared)};
                    return powers.m_preSrr;
                });
                state.EvaluateAll(samples, frequency, m_postSrr[i].data(), [&](auto id, const auto&)
                {
                    return m_stagePowers[id].m_postSrr;
                });
                state.EvaluateAll(samples, frequency, m_combined[i].data(), [&](auto id, const auto&)
                {
                    const auto& powers = m_stagePowers[id];
                    return powers.m_preSrr * powers.m_postSrr;
                });
            });
    }

    // Exact for a fixed integer hold length. For fractional rates, use the
    // captured rate as a continuous approximation to that envelope.
    //
    static float HoldPower(const ResponseFrequency& frequency, double rate)
    {
        if (rate >= 1 || frequency.m_cyclesPerSample[0] == 0)
        {
            return 1;
        }

        auto holdPhase = frequency.m_cyclesPerSample / (2 * rate);
        double gain = rate * Math4096::Sin2pi(holdPhase)[0] / frequency.m_sinHalf[0];
        return static_cast<float>(gain * gain);
    }

    void DrawImage(juce::Graphics& g, const PathDrawer& drawer, juce::Colour colour, size_t lane,
        double offset, const PlotPowers& postPower, float peakPreSrr) const
    {
        juce::Path path;
        bool previousVisible = false;
        float dx = drawer.m_width / (postPower.size() - 1);
        float bottom = drawer.m_yMin + drawer.m_height;
        for (size_t i = 0; i < postPower.size(); ++i)
        {
            float normalized = 0;
            if (postPower[i] * peakPreSrr > x_visiblePower)
            {
                double frequency = m_preSrr.m_frequencies[i].m_cyclesPerSample[0];
                double source = std::abs(std::remainder(frequency - offset, 1.0));
                float power = m_preSrr.InterpolateMedian(source, lane) * postPower[i];
                normalized = PathDrawer::NormalizeDb(SampledResponsePlot::PowerToDb(power));
            }
            bool visible = normalized > 0;
            float x = drawer.m_xMin + i * dx;
            float y = bottom - drawer.m_height * normalized / 2;
            if (visible && !previousVisible)
            {
                path.startNewSubPath(i == 0 ? x : x - dx, i == 0 ? y : bottom);
            }

            if (visible || previousVisible)
            {
                path.lineTo(x, y);
            }

            previousVisible = visible;
        }

        if (!path.isEmpty())
        {
            g.setColour(colour);
            g.strokePath(path, juce::PathStrokeType(1));
        }
    }

    void DrawImages(juce::Graphics& g, const PathDrawer& drawer, juce::Colour colour, size_t lane,
        double rate, double imageCount, const PlotPowers& holdPower) const
    {
        PlotPowers postPower;
        float peakPreSrr = 0;
        for (size_t i = 0; i < postPower.size(); ++i)
        {
            postPower[i] = holdPower[i] * m_postSrr[i][lane].m_median;
            peakPreSrr = std::max(peakPreSrr, m_preSrr.Get(i, lane).m_median);
        }

        // Signed image orders cover the periodic spectrum. At integer
        // even factors the two outer orders are the same Nyquist image.
        // Stop building paths once the colour's alpha rounds to zero.
        //
        float opacity = 0.52f;
        for (int order = 1; 2 * order <= imageCount; ++order, opacity *= 0.8f)
        {
            auto imageColour = colour.withMultipliedAlpha(opacity);
            if (imageColour.getAlpha() == 0)
            {
                break;
            }

            double offset = order * rate;
            DrawImage(g, drawer, imageColour, lane, offset, postPower, peakPreSrr);
            if (2 * order < imageCount)
            {
                DrawImage(g, drawer, imageColour, lane, -offset, postPower, peakPreSrr);
            }
        }
    }

#if TEMPORARY_REDUCE_GPU
    void DrawImageLayer(juce::Graphics& g, const PathDrawer& drawer, juce::Colour colour, size_t lane,
        double rate, double imageCount, const PlotPowers& holdPower)
    {
        int width = static_cast<int>(std::ceil(drawer.m_width));
        int height = static_cast<int>(std::ceil(drawer.m_height));
        if (width <= 0 || height <= 0)
        {
            return;
        }

        // Rasterize the translucent strokes into a bitmap at the plot's logical
        // size. The display context composites one image for this voice.
        //
        if (m_imageLayer.getWidth() != width || m_imageLayer.getHeight() != height)
        {
            m_imageLayer = juce::Image(juce::Image::ARGB, width, height, true, juce::NativeImageType{});
        }
        else
        {
            m_imageLayer.clear(m_imageLayer.getBounds());
        }

        {
            juce::Graphics imageGraphics(m_imageLayer);
            DrawImages(imageGraphics, PathDrawer(height, width, 0, 0), colour, lane, rate, imageCount, holdPower);
        }

        g.setOpacity(1.0f);
        g.drawImage(m_imageLayer, {drawer.m_xMin, drawer.m_yMin, drawer.m_width, drawer.m_height});
    }
#endif

    static void DrawReducedNyquist(juce::Graphics& g, const PathDrawer& drawer, juce::Colour colour, double rate)
    {
        float nyquist = static_cast<float>(rate * 0.5);
        if (nyquist >= PathDrawer::x_maxFrequency || (drawer.m_logX && nyquist < PathDrawer::x_minFrequency))
        {
            return;
        }

        float position = drawer.m_logX ? PathDrawer::LinearToLog(nyquist) : nyquist / PathDrawer::x_maxFrequency;
        constexpr float x_dotSize = 2.0f;
        constexpr float x_dotPeriod = 5.0f;
        float left = drawer.m_xMin + position * drawer.m_width - x_dotSize / 2;
        juce::RectangleList<float> dots;
        for (float y = 0; y < drawer.m_height; y += x_dotPeriod)
        {
            dots.addWithoutMerging({left, drawer.m_yMin + y, x_dotSize, std::min(x_dotSize, drawer.m_height - y)});
        }

        g.setColour(colour.withMultipliedAlpha(0.55f));
        g.fillRectList(dots);
    }

    void Draw(juce::Graphics& g, PathDrawer& drawer, juce::Colour colour, size_t lane)
    {
        double rate = m_srrRate[lane];
        if (m_preSrr.m_values.empty() || rate <= 0)
        {
            return;
        }

        PlotPowers holdPower;
        for (size_t i = 0; i < holdPower.size(); ++i)
        {
            holdPower[i] = HoldPower(m_preSrr.m_frequencies[i], rate);
        }

        double imageCount = rate < 1 ? std::round(1 / rate) : 1;
        if (imageCount >= 2)
        {
#if TEMPORARY_REDUCE_GPU
            DrawImageLayer(g, drawer, colour, lane, rate, imageCount, holdPower);
#else
            DrawImages(g, drawer, colour, lane, rate, imageCount, holdPower);
#endif
        }

        drawer.DrawResponseBand(g, colour, holdPower.size(), [&](size_t i)
        {
            const auto& response = m_combined[i][lane];
            float hold = holdPower[i];
            return SampledTransferFunction::OrderStatistics{
                hold * response.m_lower, hold * response.m_median, hold * response.m_upper};
        });
        DrawReducedNyquist(g, drawer, colour, rate);
    }
};

struct FilterSRRFilterComponent : AnalyserComponent
{
    SRRResponsePlot m_srrResponse;

    FilterSRRFilterComponent(const TrioWindowedFFT& windowedFFT, int* voiceOffset,
        TheNonagonSquiggleBoyInternal::UIState* uiState)
        : AnalyserComponent(windowedFFT, voiceOffset, uiState, FilterOverlay::None)
    {
    }

    void PrepareResponse(const PathDrawer& drawer, size_t track) override
    {
        m_srrResponse.Prepare(drawer, m_voiceFilterUIState[track]);
    }

    void DrawResponse(juce::Graphics& g, PathDrawer& drawer, SmartGrid::Color color, size_t lane) override
    {
        color = color.Interpolate(SmartGrid::Color::White, 0.5f);
        m_srrResponse.Draw(g, drawer, juce::Colour(color.m_red, color.m_green, color.m_blue), lane);
    }
};

struct QuadAnalyserComponent : public SmartGridOneMainVisualizerComponent
{
    enum class Type
    {
        Delay,
        Reverb,
        PartialMachine,
        Master,
        Mix,
    };

    QuadWindowedFFT m_quadWindowedFFT[5];
    TheNonagonSquiggleBoyInternal::UIState* m_uiState;
    bool m_drawAll;

    Type m_type;

    QuadAnalyserComponent(TheNonagonSquiggleBoyInternal::UIState* uiState, Type type)
        : SmartGridOneMainVisualizerComponent()
        , m_uiState(uiState)
        , m_drawAll(true)
        , m_type(type)
    {
        if (m_type == Type::Master)
        {
            m_quadWindowedFFT[0] = QuadWindowedFFT(&uiState->m_squiggleBoyUIState.m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::Master));
        }
        else
        {
            m_quadWindowedFFT[0] = QuadWindowedFFT(&uiState->m_squiggleBoyUIState.m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::Delay));
            m_quadWindowedFFT[1] = QuadWindowedFFT(&uiState->m_squiggleBoyUIState.m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::Reverb));
            m_quadWindowedFFT[2] = QuadWindowedFFT(&uiState->m_squiggleBoyUIState.m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::PartialMachine));
            m_quadWindowedFFT[3] = QuadWindowedFFT(&uiState->m_squiggleBoyUIState.m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::Dry));
            m_quadWindowedFFT[4] = QuadWindowedFFT(&uiState->m_squiggleBoyUIState.m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::Sub));
        }
    }

    struct QuadDFTFn
    {
        QuadWindowedFFT* m_quadWindowedFFT;
        size_t m_speakerIx;
        float m_halfBucketRatio;

        QuadDFTFn(QuadWindowedFFT* quadWindowedFFT, size_t speakerIx)
            : m_quadWindowedFFT(quadWindowedFFT)
            , m_speakerIx(speakerIx)
            , m_halfBucketRatio(PathDrawer::LogHalfBucketRatio())
        {
        }

        float operator()(float freq) const
        {
            return PathDrawer::NormalizeDb(m_quadWindowedFFT->GetPeakMagDb(m_speakerIx,
                freq / m_halfBucketRatio, freq * m_halfBucketRatio));
        }
    };

    // The axis and damping filters use engine-rate frequencies. The partial
    // machine's transfer function takes host-rate frequencies.
    //
    static float GetTransferFunctionFrequencyScale(Type type)
    {
        return type == Type::PartialMachine ? static_cast<float>(SampleTimer::x_oversample) : 1.0f;
    }

    const TransferFunction* GetTransferFunctionForSpeaker(Type type, size_t speakerIx) const
    {
        if (m_type == Type::Mix)
        {
            return nullptr;
        }

        switch (type)
        {
            case Type::Delay:
            case Type::Reverb:
                return nullptr;
            case Type::PartialMachine:
                return &m_uiState->m_squiggleBoyUIState.m_partialMachineUIState.m_quadComponentTransferFunction[speakerIx];
            case Type::Master:
            case Type::Mix:
                return nullptr;
        }

        return nullptr;
    }

    SampledTransferFunction* GetSampledTransferFunction(Type type) const
    {
        if (m_type == Type::Mix)
        {
            return nullptr;
        }

        if (type == Type::Delay)
        {
            return &m_uiState->m_squiggleBoyUIState.m_delayUIState.m_dampingFilter;
        }

        if (type == Type::Reverb)
        {
            return &m_uiState->m_squiggleBoyUIState.m_reverbUIState.m_dampingFilter;
        }

        return nullptr;
    }

    void Draw(juce::Graphics& g, juce::Rectangle<int> boundsRect) override
    {
        g.fillAll(juce::Colours::black);

        if (m_type == Type::Mix || (m_drawAll && m_type != Type::Master))
        {
            DrawOne(g, 4, Type::Master, SmartGrid::Color::White, boundsRect);
            DrawOne(g, 3, Type::Master, SmartGrid::Color::Yellow, boundsRect);

            if (m_type == Type::Delay)
            {
                DrawOne(g, 2, Type::PartialMachine, SmartGrid::Color::Cyan, boundsRect);
                DrawOne(g, 1, Type::Reverb, SmartGrid::Color::Purple, boundsRect);
                DrawOne(g, 0, Type::Delay, SmartGrid::Color::Pink, boundsRect);
            }
            else if (m_type == Type::Reverb)
            {
                DrawOne(g, 2, Type::PartialMachine, SmartGrid::Color::Cyan, boundsRect);
                DrawOne(g, 0, Type::Delay, SmartGrid::Color::Pink, boundsRect);
                DrawOne(g, 1, Type::Reverb, SmartGrid::Color::Purple, boundsRect);
            }
            else if (m_type == Type::PartialMachine || m_type == Type::Mix)
            {
                DrawOne(g, 0, Type::Delay, SmartGrid::Color::Pink, boundsRect);
                DrawOne(g, 1, Type::Reverb, SmartGrid::Color::Purple, boundsRect);
                DrawOne(g, 2, Type::PartialMachine, SmartGrid::Color::Cyan, boundsRect);
            }
        }
        else if (m_type == Type::Master)
        {
            DrawOne(g, 0, Type::Master, SmartGrid::Color::Yellow, boundsRect);
        }
        else if (m_type == Type::Delay)
        {
            DrawOne(g, 0, Type::Delay, SmartGrid::Color::Pink, boundsRect);
        }
        else if (m_type == Type::Reverb)
        {
            DrawOne(g, 1, Type::Reverb, SmartGrid::Color::Purple, boundsRect);
        }
        else if (m_type == Type::PartialMachine)
        {
            DrawOne(g, 2, Type::PartialMachine, SmartGrid::Color::Cyan, boundsRect);
        }
    }

    SampledResponsePlot m_dampingPlots[2];

    void DrawOne(juce::Graphics& g, size_t fftIx, Type type, SmartGrid::Color color, juce::Rectangle<int> boundsRect)
    {
        auto bounds = boundsRect.toFloat();
        auto width = bounds.getWidth();
        auto height = bounds.getHeight();

        m_quadWindowedFFT[fftIx].Compute();

        auto* response = GetSampledTransferFunction(type);
        auto& plot = m_dampingPlots[type == Type::Reverb ? 1 : 0];
        if (response)
        {
            PathDrawer(height / 2, width / 2, 0, 0).PrepareSampledResponse(plot, *response);
        }

        for (size_t x = 0; x < 2; ++x)
        {
            for (size_t y = 0; y < 2; ++y)
            {
                size_t speakerIx = y == 0 ? 3 - x : x;
                PathDrawer pathDrawer(height / 2, width / 2, width * x / 2, height * (1 - y) / 2);
                QuadDFTFn fn(&m_quadWindowedFFT[fftIx], speakerIx);
                juce::Colour juceColor(color.m_red, color.m_green, color.m_blue);
                pathDrawer.DrawPath(g, juceColor, fn);

                if (response)
                {
                    pathDrawer.DrawSampledFrequencyResponse(g, juceColor, plot, speakerIx);
                }

                if (type != Type::Master)
                {
                    const TransferFunction* transferFunction = GetTransferFunctionForSpeaker(type, speakerIx);
                    if (transferFunction)
                    {
                        pathDrawer.DrawFrequencyResponse(g, juceColor, *transferFunction, GetTransferFunctionFrequencyScale(type));
                    }
                }
            }
        }
    }

    void OnClick(const juce::MouseEvent& event) override
    {
        if (m_type != Type::Mix)
        {
            m_drawAll = !m_drawAll;
        }
    }
};

struct TheoryOfTimeScopeComponent : public SmartGridOneMainVisualizerComponent
{
    TheNonagonSquiggleBoyInternal::UIState* m_uiState;

    TheoryOfTimeScopeComponent(TheNonagonSquiggleBoyInternal::UIState* uiState)
        : SmartGridOneMainVisualizerComponent()
        , m_uiState(uiState)
    {
    }
    
    struct DrawFn
    {
        ScopeReader m_scopeReader;

        explicit DrawFn(ScopeReaderFactory* scopeReaderFactory)
            : m_scopeReader(scopeReaderFactory->Create())
        {
        }

        double PhaseAt(double x) const
        {
            double coordinate = m_scopeReader.Coordinate(x);
            return (coordinate - m_scopeReader.m_periodic.m_origin + m_scopeReader.ReadCoordinate(coordinate))
                / m_scopeReader.m_periodic.m_period;
        }
    };

    void Draw(juce::Graphics& g, juce::Rectangle<int> boundsRect) override
    {
        g.fillAll(juce::Colours::black);

        auto bounds = boundsRect.toFloat();
        auto width = bounds.getWidth();
        auto height = bounds.getHeight();

        ScopeReaderFactory scopeReaderFactory(
            &m_uiState->m_squiggleBoyUIState.m_monoScopeWriter, 
            0, 
            static_cast<size_t>(SmartGridOne::MonoScopes::TheoryOfTime), 
            PathDrawer::x_numPoints);
        DrawFn drawFn(&scopeReaderFactory);
        const auto& reader = drawFn.m_scopeReader;
        if (reader.m_empty || reader.m_periodic.m_period <= 0.0)
        {
            return;
        }

        size_t trioIx = m_uiState->m_squiggleBoyUIState.m_activeTrack.load();
        double period = reader.m_periodic.m_period;
        int loopMultiplier = m_uiState->m_nonagonUIState.GetLoopMultiplier(trioIx);
        double cursor = std::clamp(reader.m_transferXSample - 1.0, 0.0,
            static_cast<double>(reader.m_numXSamples - 1));
        double cursorPhase = drawFn.PhaseAt(cursor);
        double offset = std::isfinite(cursorPhase) ? std::floor(cursorPhase) : 0.0;

        for (int64_t i = static_cast<int64_t>(std::ceil(offset * period * loopMultiplier));
            i <= static_cast<int64_t>(std::floor((offset + 1.0) * period * loopMultiplier)); ++i)
        {
            float y = static_cast<float>(static_cast<double>(i) / loopMultiplier / period - offset);
            float yScreen = bounds.getY() + height * (1.0 - y);
            SmartGrid::Color color = TheNonagonSmartGrid::VoiceColor(trioIx);
            g.setColour(juce::Colour(color.m_red, color.m_green, color.m_blue));
            g.drawLine(bounds.getX(), yScreen, bounds.getX() + width, yScreen, 1.0f);
        }

        juce::Path path;
        double previousPhase = std::numeric_limits<double>::quiet_NaN();
        for (size_t point = 0; point < reader.m_numXSamples; ++point)
        {
            double phase = drawFn.PhaseAt(static_cast<double>(point));
            if (std::isfinite(phase))
            {
                float x = bounds.getX() + width * static_cast<float>(point) / reader.m_numXSamples;
                float y = bounds.getY() + height * static_cast<float>(1.0 - (phase - std::floor(phase)));
                bool transfer = point > 0 && point - 1.0 < reader.m_transferXSample
                    && reader.m_transferXSample <= point;
                if (!std::isfinite(previousPhase) || transfer || std::floor(phase) != std::floor(previousPhase))
                {
                    path.startNewSubPath(x, y);
                }
                else
                {
                    path.lineTo(x, y);
                }
            }

            previousPhase = phase;
        }

        g.setColour(juce::Colours::white);
        g.strokePath(path, juce::PathStrokeType(1.0f));

        if (!std::isfinite(cursorPhase)
            || !PathDrawer::ShouldDrawScopeMarker(period / m_uiState->m_tempoHz.load()))
        {
            return;
        }

        float markerX = bounds.getX() + cursor / reader.m_numXSamples * width;
        float y = static_cast<float>(cursorPhase - std::floor(cursorPhase));
        float markerY = bounds.getY() + height * (1.0 - y);
        g.setColour(juce::Colours::white);
        float markerRadius = 3.0f;
        g.fillEllipse(markerX - markerRadius, markerY - markerRadius, markerRadius * 2, markerRadius * 2);
    }
};

// The source response uses the morphing SVF before SRR and the damped comb after it.
//
struct PhysicalModelingFrequencyResponseComponent : public SmartGridOneMainVisualizerComponent
{
    static constexpr size_t x_voicesPerTrack = 3;

    TheNonagonSquiggleBoyInternal::UIState* m_uiState;
    std::atomic<size_t>* m_voiceIx;
    int* m_voiceOffset;
    bool m_logX;
    SRRResponsePlot m_srrResponse;

    PhysicalModelingFrequencyResponseComponent(
        TheNonagonSquiggleBoyInternal::UIState* uiState,
        int* voiceOffset)
        : SmartGridOneMainVisualizerComponent()
        , m_uiState(uiState)
        , m_voiceIx(&uiState->m_squiggleBoyUIState.m_activeTrack)
        , m_voiceOffset(voiceOffset)
        , m_logX(true)
    {
    }

    void Draw(juce::Graphics& g, juce::Rectangle<int> boundsRect) override
    {
        g.fillAll(juce::Colours::black);

        auto bounds = boundsRect.toFloat();
        auto width = bounds.getWidth();
        auto height = bounds.getHeight();

        int voiceOffset = *m_voiceOffset;
        size_t baseVoiceIx = m_voiceIx->load() * x_voicesPerTrack;
        size_t numLoops = voiceOffset == -1 ? x_voicesPerTrack : 1;

        PathDrawer responseDrawer(height, width, 0, 0);
        responseDrawer.m_logX = m_logX;
        m_srrResponse.Prepare(responseDrawer,
            m_uiState->m_squiggleBoyUIState.m_physicalModelingUIState[baseVoiceIx / x_voicesPerTrack]);

        for (size_t loopIx = 0; loopIx < numLoops; ++loopIx)
        {
            size_t voiceIx = baseVoiceIx + (voiceOffset == -1 ? loopIx : static_cast<size_t>(voiceOffset));
            if (voiceOffset == -1 && m_uiState->m_nonagonUIState.m_muted[voiceIx].load())
            {
                continue;
            }

            auto& sourceUIState = m_uiState->m_squiggleBoyUIState.m_voiceSourceUIState[voiceIx];
            if (sourceUIState.m_sourceMachine.load() != SquiggleBoyTrack::VoiceConfig::SourceMachine::PhysicalModeling)
            {
                continue;
            }

            SmartGrid::Color color = TheNonagonSmartGrid::VoiceColor(voiceIx);
            m_srrResponse.Draw(g, responseDrawer, juce::Colour(color.m_red, color.m_green, color.m_blue),
                voiceIx % x_voicesPerTrack);
        }
    }

    void OnClick(const juce::MouseEvent& event) override
    {
        (void)event;
        if (event.mods.isShiftDown())
        {
            m_logX = !m_logX;
        }
        else
        {
            ++(*m_voiceOffset);
            if (*m_voiceOffset == static_cast<int>(x_voicesPerTrack))
            {
                *m_voiceOffset = -1;
            }
        }
    }
};

struct SheafyModulatorComponent : public SmartGridOneMainVisualizerComponent
{
    static constexpr size_t x_rank = 3;
    static constexpr size_t x_channelsPerLane = 3;
    static constexpr size_t x_voicesPerTrack = 3;

    TheNonagonSquiggleBoyInternal::UIState* m_uiState;

    SheafyModulatorComponent(TheNonagonSquiggleBoyInternal::UIState* uiState)
        : SmartGridOneMainVisualizerComponent()
        , m_uiState(uiState)
    {
    }

    struct Projection
    {
        float m_x;
        float m_y;
    };

    struct ProjectionBounds
    {
        float m_minX;
        float m_maxX;
        float m_minY;
        float m_maxY;
    };

    size_t Index3D(size_t x, size_t y, size_t z, size_t sizeX, size_t sizeY, size_t sizeZ) const
    {
        (void)sizeZ;
        return x + sizeX * (y + sizeY * z);
    }

    Projection ProjectPoint(int x, int y, int z, float originX, float originY, float xScale, float yScale, float zScale) const
    {
        Projection projected;
        projected.m_x = originX + (static_cast<float>(x) - static_cast<float>(y)) * xScale;
        projected.m_y = originY + (static_cast<float>(x) + static_cast<float>(y)) * yScale - static_cast<float>(z) * zScale;
        return projected;
    }

    ProjectionBounds ComputeProjectedBounds(int maxX, int maxY, int maxZ, float xScale, float yScale, float zScale) const
    {
        ProjectionBounds bounds;
        bounds.m_minX = std::numeric_limits<float>::max();
        bounds.m_maxX = std::numeric_limits<float>::lowest();
        bounds.m_minY = std::numeric_limits<float>::max();
        bounds.m_maxY = std::numeric_limits<float>::lowest();

        for (int x = 0; x <= maxX; ++x)
        {
            for (int y = 0; y <= maxY; ++y)
            {
                for (int z = 0; z <= maxZ; ++z)
                {
                    Projection p = ProjectPoint(x, y, z, 0.0f, 0.0f, xScale, yScale, zScale);
                    bounds.m_minX = std::min(bounds.m_minX, p.m_x);
                    bounds.m_maxX = std::max(bounds.m_maxX, p.m_x);
                    bounds.m_minY = std::min(bounds.m_minY, p.m_y);
                    bounds.m_maxY = std::max(bounds.m_maxY, p.m_y);
                }
            }
        }

        if (bounds.m_minX > bounds.m_maxX || bounds.m_minY > bounds.m_maxY)
        {
            bounds.m_minX = 0.0f;
            bounds.m_maxX = 0.0f;
            bounds.m_minY = 0.0f;
            bounds.m_maxY = 0.0f;
        }

        return bounds;
    }

    bool IsInBounds(const HarmonicSheaf::Section& section, size_t sizeX, size_t sizeY, size_t sizeZ) const
    {
        return static_cast<size_t>(section.m_high[0]) < sizeX
            && static_cast<size_t>(section.m_high[1]) < sizeY
            && static_cast<size_t>(section.m_high[2]) < sizeZ;
    }

    void DrawLatticeGrid(
        juce::Graphics& g,
        int maxX,
        int maxY,
        int maxZ,
        float originX,
        float originY,
        float xScale,
        float yScale,
        float zScale) const
    {
        for (int x = 0; x <= maxX; ++x)
        {
            for (int y = 0; y <= maxY; ++y)
            {
                Projection start = ProjectPoint(x, y, 0, originX, originY, xScale, yScale, zScale);
                Projection end = ProjectPoint(x, y, maxZ, originX, originY, xScale, yScale, zScale);
                g.drawLine(start.m_x, start.m_y, end.m_x, end.m_y, 1.0f);
            }
        }

        for (int y = 0; y <= maxY; ++y)
        {
            for (int z = 0; z <= maxZ; ++z)
            {
                Projection start = ProjectPoint(0, y, z, originX, originY, xScale, yScale, zScale);
                Projection end = ProjectPoint(maxX, y, z, originX, originY, xScale, yScale, zScale);
                g.drawLine(start.m_x, start.m_y, end.m_x, end.m_y, 1.0f);
            }
        }

        for (int x = 0; x <= maxX; ++x)
        {
            for (int z = 0; z <= maxZ; ++z)
            {
                Projection start = ProjectPoint(x, 0, z, originX, originY, xScale, yScale, zScale);
                Projection end = ProjectPoint(x, maxY, z, originX, originY, xScale, yScale, zScale);
                g.drawLine(start.m_x, start.m_y, end.m_x, end.m_y, 1.0f);
            }
        }
    }

    void Draw(juce::Graphics& g, juce::Rectangle<int> boundsRect) override
    {
        g.fillAll(juce::Colours::black);

        auto bounds = boundsRect.toFloat();
        size_t trioIndex = m_uiState->m_squiggleBoyUIState.m_activeTrack.load();
        if (trioIndex >= LogicMatrixSettings::x_numLanes)
        {
            return;
        }

        auto& lameJuisUIState = m_uiState->m_nonagonUIState.m_lameJuisUIState;
        size_t latticeSize[x_rank];
        for (size_t i = 0; i < x_rank; ++i)
        {
            latticeSize[i] = static_cast<size_t>(lameJuisUIState.m_dimensions[i].load()) + 1;
        }

        size_t sizeX = latticeSize[0];
        size_t sizeY = latticeSize[1];
        size_t sizeZ = latticeSize[2];
        if (sizeX == 0 || sizeY == 0 || sizeZ == 0)
        {
            return;
        }

        int maxX = static_cast<int>(sizeX - 1);
        int maxY = static_cast<int>(sizeY - 1);
        int maxZ = static_cast<int>(sizeZ - 1);
        float xUnitScale = 1.0f;
        float yUnitScale = 0.5f;
        float zUnitScale = 1.0f;
        ProjectionBounds unitBounds = ComputeProjectedBounds(maxX, maxY, maxZ, xUnitScale, yUnitScale, zUnitScale);
        float pad = std::min(bounds.getWidth(), bounds.getHeight()) * 0.1f;
        float availableWidth = std::max(1.0f, bounds.getWidth() - pad * 2.0f);
        float availableHeight = std::max(1.0f, bounds.getHeight() - pad * 2.0f);
        float unitWidth = std::max(0.001f, unitBounds.m_maxX - unitBounds.m_minX);
        float unitHeight = std::max(0.001f, unitBounds.m_maxY - unitBounds.m_minY);
        float uniformScale = std::min(availableWidth / unitWidth, availableHeight / unitHeight);
        float xScale = xUnitScale * uniformScale;
        float yScale = yUnitScale * uniformScale;
        float zScale = zUnitScale * uniformScale;
        ProjectionBounds scaledBounds = ComputeProjectedBounds(maxX, maxY, maxZ, xScale, yScale, zScale);
        float originX = bounds.getCentreX() - (scaledBounds.m_minX + scaledBounds.m_maxX) * 0.5f;
        float originY = bounds.getCentreY() - (scaledBounds.m_minY + scaledBounds.m_maxY) * 0.5f;

        g.setColour(juce::Colours::dimgrey);
        DrawLatticeGrid(g, maxX, maxY, maxZ, originX, originY, xScale, yScale, zScale);

        std::vector<bool> seenSections(sizeX * sizeY * sizeZ, false);
        HarmonicSheaf::Lens lens(lameJuisUIState.GetLensForLane(trioIndex));
        HarmonicSheaf::BitVector currentTimeSlice(lameJuisUIState.m_currentTimeSlice.load());
        HarmonicSheaf::BitVector representative = lens.Canonicalize(currentTimeSlice);
        HarmonicSheaf::TimeSliceClassIterator iterator(lens, representative);
        while (!iterator.Done())
        {
            HarmonicSheaf::BitVector timeSlice = iterator.Get();
            HarmonicSheaf::Section section = lameJuisUIState.m_harmonicSheafState.GetSection(timeSlice);
            if (IsInBounds(section, sizeX, sizeY, sizeZ))
            {
                size_t sx = static_cast<size_t>(section.m_high[0]);
                size_t sy = static_cast<size_t>(section.m_high[1]);
                size_t sz = static_cast<size_t>(section.m_high[2]);
                seenSections[Index3D(sx, sy, sz, sizeX, sizeY, sizeZ)] = true;

                Projection p = ProjectPoint(
                    static_cast<int>(sx),
                    static_cast<int>(sy),
                    static_cast<int>(sz),
                    originX,
                    originY,
                    xScale,
                    yScale,
                    zScale);
                float radius = std::max(1.5f, std::min(bounds.getWidth(), bounds.getHeight()) * 0.03f);
                g.setColour(juce::Colours::grey);
                g.fillEllipse(p.m_x - radius, p.m_y - radius, radius * 2.0f, radius * 2.0f);
            }

            iterator.Next();
        }

        for (size_t channelIndex = 0; channelIndex < x_channelsPerLane; ++channelIndex)
        {
            size_t voiceIndex = trioIndex * x_voicesPerTrack + channelIndex;
            if (voiceIndex >= TheNonagonInternal::x_numVoices
                || m_uiState->m_nonagonUIState.m_muted[voiceIndex].load()
                || !m_uiState->m_nonagonUIState.m_gate[voiceIndex].load())
            {
                continue;
            }

            HarmonicSheaf::Section section =
                lameJuisUIState.m_currentPitchSection[trioIndex][channelIndex].load();
            if (!IsInBounds(section, sizeX, sizeY, sizeZ))
            {
                continue;
            }

            size_t sx = static_cast<size_t>(section.m_high[0]);
            size_t sy = static_cast<size_t>(section.m_high[1]);
            size_t sz = static_cast<size_t>(section.m_high[2]);
            if (!seenSections[Index3D(sx, sy, sz, sizeX, sizeY, sizeZ)])
            {
                continue;
            }

            SmartGrid::Color voiceColor = TheNonagonSmartGrid::VoiceColor(voiceIndex);
            g.setColour(juce::Colour(voiceColor.m_red, voiceColor.m_green, voiceColor.m_blue));
            Projection p = ProjectPoint(
                static_cast<int>(sx),
                static_cast<int>(sy),
                static_cast<int>(sz),
                originX,
                originY,
                xScale,
                yScale,
                zScale);
            float radius = std::max(2.5f, std::min(bounds.getWidth(), bounds.getHeight()) * 0.05f);
            g.fillEllipse(p.m_x - radius, p.m_y - radius, radius * 2.0f, radius * 2.0f);
        }
    }
};
