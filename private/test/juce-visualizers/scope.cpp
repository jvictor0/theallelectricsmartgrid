#include "doctest.h"
#include <JuceHeader.h>
#include "ScopeComponent.hpp"
#include "QuadDelayEnvelopeVisualizerComponent.hpp"
#include "PartialMachineComponents.hpp"
#include "TPTSVFFilter.hpp"
#include "VoiceShapeSVFTuning.hpp"
#include <memory>

namespace
{
struct PeakedResponse : TransferFunction
{
    float m_frequency;

    explicit PeakedResponse(float frequency)
        : m_frequency(frequency)
    {
    }

    float FrequencyResponse(float frequency) const override
    {
        float distance = std::log(frequency / m_frequency) / 0.03f;
        return std::exp(-distance * distance);
    }

    std::complex<float> TransferFunctionValue(float frequency) const override
    {
        return {FrequencyResponse(frequency), 0.0f};
    }
};

struct FlatSampledResponse : FilterResponseSnapshot
{
    float m_gain = 1;

    std::complex<float> ComplexResponse(const ResponseFrequency&, size_t) const override
    {
        return {m_gain, 0};
    }
};

// Advances the writer to its next stored sample, so each write is stored.
//
void AdvanceStoredSample(ScopeWriter& writer)
{
    for (size_t i = 0; i < writer.m_decimation; ++i)
    {
        writer.AdvanceIndex();
    }
}

template<typename Matches>
float FindPeakX(const juce::Image& image, Matches matches)
{
    for (int y = 0; y < image.getHeight(); ++y)
    {
        int sumX = 0;
        int count = 0;
        for (int x = 0; x < image.getWidth(); ++x)
        {
            if (matches(image.getPixelAt(x, y)))
            {
                sumX += x;
                ++count;
            }
        }

        if (count > 0)
        {
            return static_cast<float>(sumX) / count;
        }
    }

    DOCTEST_FAIL("No curve pixels found");
    return -1.0f;
}
}

DOCTEST_TEST_CASE("Spectrum axis: fixed low frequency through engine Nyquist with host-rate atom alignment")
{
    PathDrawer drawer;
    DOCTEST_CHECK(drawer.m_bucketExpX[0] * SampleTimer::x_sampleRate == doctest::Approx(23.4375));
    DOCTEST_CHECK(drawer.m_bucketExpX[PathDrawer::x_numPoints - 1] == doctest::Approx(0.5f));
    for (size_t point : {0, 256, 512, 1023})
    {
        DOCTEST_CHECK(PathDrawer::LinearToLog(drawer.m_bucketExpX[point])
            == doctest::Approx(static_cast<float>(point) / (PathDrawer::x_numPoints - 1)));
    }

    float engineFrequency = 3000.0f / SampleTimer::x_sampleRate;
    float hostFrequency = 3000.0f / SampleTimer::x_hostSampleRate;
    DOCTEST_CHECK(PartialMachineComponentUtils::ScreenXForOmega(hostFrequency, 1000.0f)
        == doctest::Approx(1000.0f * PathDrawer::LinearToLog(engineFrequency)));
    DOCTEST_CHECK(engineFrequency * QuadAnalyserComponent::GetTransferFunctionFrequencyScale(
        QuadAnalyserComponent::Type::PartialMachine) == doctest::Approx(hostFrequency));
    DOCTEST_CHECK(engineFrequency * QuadAnalyserComponent::GetTransferFunctionFrequencyScale(
        QuadAnalyserComponent::Type::Delay) == doctest::Approx(engineFrequency));
}

DOCTEST_TEST_CASE("Analyser: spectrum traces break at the display floor")
{
    constexpr int x_width = PathDrawer::x_numPoints - 1;
    constexpr int x_height = 60;
    constexpr int x_left = 10;
    constexpr int x_top = 10;
    constexpr int x_traceY = x_top + x_height / 2;
    constexpr int x_floorY = x_top + x_height;
    constexpr size_t x_fftBins = WindowedFFT::Transform::x_maxComponents;
    const auto peak = WindowedFFT::Vector::Splat(0.03162278f);
    WindowedFFT fft;
    PathDrawer drawer(x_height, x_width, x_left, x_top);
    drawer.m_logX = false;
    for (int point : {100, 101, 102, 500, 501, 502, 700})
    {
        auto bin = std::lround(static_cast<float>(point) * x_fftBins / x_width);
        fft.m_filters[bin].m_output = peak;
    }

    fft.m_filters[x_fftBins - 1].m_output = peak;

    juce::Image image(juce::Image::ARGB, x_left + x_width + 10, x_floorY + 10, true);
    juce::Graphics graphics(image);
    drawer.DrawWindowedDFT(graphics, juce::Colours::white, &fft);

    DOCTEST_CHECK(image.getPixelAt(x_left + 101, x_traceY).getAlpha() > 32);
    DOCTEST_CHECK(image.getPixelAt(x_left + 501, x_traceY).getAlpha() > 32);
    DOCTEST_CHECK(image.getPixelAt(x_left + 700, x_traceY).getAlpha() > 32);
    DOCTEST_CHECK(image.getPixelAt(x_left + x_width - 1, x_traceY).getAlpha() > 32);

    DOCTEST_CHECK(image.getPixelAt(x_left + 300, x_traceY).getAlpha() == 0);
    DOCTEST_CHECK(image.getPixelAt(x_left + 300, x_floorY).getAlpha() == 0);
    DOCTEST_CHECK(image.getPixelAt(x_left + x_width, x_floorY - 5).getAlpha() == 0);
}

DOCTEST_TEST_CASE("Analyser: spectrum and oversampled response share the frequency axis")
{
    bool logX = true;
    DOCTEST_SUBCASE("logarithmic")
    {
        logX = true;
    }

    DOCTEST_SUBCASE("linear")
    {
        logX = false;
    }

    auto ui = std::make_unique<TheNonagonSquiggleBoyInternal::UIState>();
    ui->m_squiggleBoyUIState.m_activeTrack.store(1);
    auto& filter = ui->m_squiggleBoyUIState.m_voiceFilterUIState[1];
    TrioSquiggleBoyShape::Snapshot filterSnapshot;
    filterSnapshot.m_filterMachine = VoiceMachine::FilterMachine::SVF2Pole;
    TPTSVFLowPassFilterGeneric<float, 3> low;
    TPTSVFHighPassFilterGeneric<float, 3> high;
    low.ComputeCoefficientsFromPrepared({TrioFloat::Splat(1000.0f), TrioFloat::Splat(1.0f)});
    high.ComputeCoefficientsFromPrepared({TrioFloat(), TrioFloat::Splat(1.0f)});
    filterSnapshot.m_svf.m_lp = low.MakeSnapshot();
    filterSnapshot.m_svf.m_hp = high.MakeSnapshot();
    filter.m_history.Push(filterSnapshot);
    auto writer = std::make_unique<ScopeWriterGeneric<3, 3>>(1, 4096);
    int voiceOffset = 0;

    for (int bin : {4, 64, 768, 1800})
    {
        DOCTEST_CAPTURE(bin);
        float frequency = static_cast<float>(bin) / WindowedFFT::Transform::x_tableSize;
        for (size_t sample = 0; sample < WindowedFFT::Transform::x_tableSize; ++sample)
        {
            float value = 0.05f * std::sin(2.0f * static_cast<float>(M_PI) * frequency * sample);
            writer->Write(1, TrioFloat(value, 0.0f, 0.0f));
            writer->AdvanceIndex();
        }

        writer->Publish();
        writer->AcceptSamples();
        AnalyserComponent analyser(TrioWindowedFFT(writer.get(), 0), &voiceOffset, ui.get());
        analyser.m_logX = logX;
        juce::Image spectrum(juce::Image::ARGB, 1024, 400, true);
        juce::Graphics spectrumGraphics(spectrum);
        analyser.Draw(spectrumGraphics, spectrum.getBounds());

        PeakedResponse response(frequency);
        PathDrawer drawer(400, 1024, 0, 0);
        drawer.m_logX = logX;
        juce::Image transfer(juce::Image::ARGB, 1024, 400, true);
        juce::Graphics transferGraphics(transfer);
        drawer.DrawFrequencyResponse(transferGraphics, juce::Colours::white, response,
            1.0f);

        float spectrumX = FindPeakX(spectrum, [](juce::Colour pixel)
        {
            return pixel.getGreen() > 24 && pixel.getGreen() > 2 * pixel.getRed()
                && pixel.getGreen() > 2 * pixel.getBlue();
        });
        float transferX = FindPeakX(transfer, [](juce::Colour pixel)
        {
            return pixel.getAlpha() > 24;
        });
        DOCTEST_CAPTURE(spectrumX);
        DOCTEST_CAPTURE(transferX);
        DOCTEST_CHECK(std::abs(spectrumX - transferX) <= 3.0f);
    }
}

DOCTEST_TEST_CASE("Filter SRR analyser: both sides of an image use the output-frequency high-pass")
{
    auto ui = std::make_unique<TheNonagonSquiggleBoyInternal::UIState>();
    auto& filter = ui->m_squiggleBoyUIState.m_voiceFilterUIState[0];
    TrioSquiggleBoyShape shape;
    auto& svf = shape.m_state.m_svf.m_processor.m_core;
    auto q = TrioFloat::Splat(0.70710678f);
    using Tuning = VoiceShapeSVFTuning<float, 3>;
    Tuning::Process(svf, Tuning::Input{{TrioFloat::Splat(0.02f), q},
        {TrioFloat(0.12f, 0.499f, 0.12f), q}, TrioFloat(0.25f, 0.25f, 1.0f), TrioFloat::Splat(0.25f)});
    auto snapshot = shape.MakeSnapshot(VoiceMachine::FilterMachine::SVF2Pole);
    filter.m_history.Push(snapshot);

    int voiceOffset = -1;
    auto& writer = ui->m_squiggleBoyUIState.m_voiceScopeWriter;
    FilterSRRFilterComponent analyser(TrioWindowedFFT(&writer, 0), &voiceOffset, ui.get());
    constexpr int x_width = PathDrawer::x_numPoints - 1;
    constexpr int x_height = 400;
    const auto nyquistImage = ResponseFrequency::CyclesPerSample(0.25);
    DOCTEST_CHECK(SRRResponsePlot::HoldPower(nyquistImage, 0.25) < 1e-12f);

    for (bool logX : {false, true})
    {
        DOCTEST_CAPTURE(logX);
        PathDrawer drawer(x_height, x_width, 0, 0);
        drawer.m_logX = logX;
        analyser.PrepareResponse(drawer, 0);
        DOCTEST_REQUIRE(analyser.m_srrResponse.m_preSrr.m_frequencies.size() == PathDrawer::x_numPoints);
        DOCTEST_CHECK(analyser.m_srrResponse.m_srrRate == TrioFloat(0.25f, 0.25f, 1.0f));

        juce::Image images[] = {
            {juce::Image::ARGB, x_width, x_height, true},
            {juce::Image::ARGB, x_width, x_height, true},
            {juce::Image::ARGB, x_width, x_height, true}};
        for (size_t lane = 0; lane < 3; ++lane)
        {
            juce::Graphics graphics(images[lane]);
            analyser.DrawResponse(graphics, drawer, SmartGrid::Color::White, lane);
        }

        float nyquistPosition = logX ? PathDrawer::LinearToLog(0.125f) : 0.25f;
        int nyquistX = static_cast<int>(std::round(nyquistPosition * x_width));
        DOCTEST_CHECK(images[0].getPixelAt(nyquistX, 0).getAlpha() > 64);
        DOCTEST_CHECK(images[0].getPixelAt(nyquistX, 3).getAlpha() == 0);
        DOCTEST_CHECK(images[0].getPixelAt(nyquistX, 5).getAlpha() > 64);
        DOCTEST_CHECK(images[0].getPixelAt(nyquistX + 3, 0).getAlpha() == 0);
        DOCTEST_CHECK(images[2].getPixelAt(x_width - 1, 0).getAlpha() == 0);

        for (double target : {0.23, 0.27})
        {
            float position = logX ? PathDrawer::LinearToLog(target) : 2 * target;
            int x = static_cast<int>(std::round(position * x_width));
            const auto& frequency = analyser.m_srrResponse.m_preSrr.m_frequencies[x];
            double f = frequency.m_cyclesPerSample[0];
            DOCTEST_CAPTURE(f);
            auto source = ResponseFrequency::CyclesPerSample(std::abs(f - 0.25));
            float lp = snapshot.m_svf.m_lp.MagnitudeSquaredResponse(source, 0);
            float hp = snapshot.m_svf.m_hp.MagnitudeSquaredResponse(frequency, 0);
            double hold = std::sin(4 * M_PI * f) / (4 * std::sin(M_PI * f));
            float normalized = PathDrawer::NormalizeDb(10 * std::log10(lp * hp * hold * hold));
            DOCTEST_REQUIRE(normalized > 0);
            int y = static_cast<int>(std::round(x_height * (1 - normalized / 2)));

            auto peakAlpha = [&](size_t lane)
            {
                int alpha = 0;
                for (int dy = -3; dy <= 3; ++dy)
                {
                    alpha = std::max(alpha, static_cast<int>(images[lane].getPixelAt(x, y + dy).getAlpha()));
                }

                return alpha;
            };
            DOCTEST_CHECK(peakAlpha(0) > 25);
            DOCTEST_CHECK(peakAlpha(0) < 150);
            DOCTEST_CHECK(peakAlpha(1) == 0);
            DOCTEST_CHECK(peakAlpha(2) == 0);
        }
    }
}

DOCTEST_TEST_CASE("Analyser: sub spectrum follows the trio and ignores the main signal and filter")
{
    auto ui = std::make_unique<TheNonagonSquiggleBoyInternal::UIState>();
    auto& writer = ui->m_squiggleBoyUIState.m_voiceScopeWriter;
    const size_t subScope = static_cast<size_t>(SmartGridOne::VoiceScopes::Sub);
    const size_t mainScope = static_cast<size_t>(SmartGridOne::VoiceScopes::PostAmp);
    for (size_t sample = 0; sample < WindowedFFT::Transform::x_tableSize; ++sample)
    {
        for (size_t trio = 0; trio < SquiggleBoy::x_numTracks; ++trio)
        {
            const float phase = 2.0f * static_cast<float>(M_PI) * sample / WindowedFFT::Transform::x_tableSize;
            writer.Write(SmartGridOne::VoiceScopeIndex(subScope, trio), TrioFloat(0.5f * std::sin((8 + 8 * trio) * phase), 0.0f, 0.0f));
            writer.Write(SmartGridOne::VoiceScopeIndex(mainScope, trio), TrioFloat(0.9f * std::sin(64 * phase), 0.0f, 0.0f));
        }

        AdvanceStoredSample(writer);
    }

    writer.Publish();
    writer.AcceptSamples();
    int voiceOffset = 0;
    for (size_t trio = 0; trio < SquiggleBoy::x_numTracks; ++trio)
    {
        ui->m_squiggleBoyUIState.m_activeTrack.store(trio);
        AnalyserComponent analyser(TrioWindowedFFT(&writer, subScope), &voiceOffset, ui.get(),
            AnalyserComponent::FilterOverlay::None);
        juce::Image spectrum(juce::Image::ARGB, 512, 200, true);
        juce::Graphics graphics(spectrum);
        analyser.Draw(graphics, spectrum.getBounds());
        const auto& components = analyser.m_windowedFFT.m_dft.m_components;
        size_t peak = 0;
        for (size_t bin = 1; bin < WindowedFFT::Transform::x_maxComponents; ++bin)
        {
            if (std::abs(components[bin][0]) > std::abs(components[peak][0]))
            {
                peak = bin;
            }
        }

        DOCTEST_CHECK(peak == 8 + 8 * trio);
        auto& filter = ui->m_squiggleBoyUIState.m_voiceFilterUIState[trio];
        TrioSquiggleBoyShape::Snapshot filterSnapshot;
        filterSnapshot.m_naiveReuppingLadder.m_lp.m_controls =
            {TrioFloat::Splat(0.01f), TrioFloat::Splat(0.8f), TrioFloat::Splat(2.0f)};
        filter.m_history.Push(filterSnapshot);
        AnalyserComponent changedFilter(TrioWindowedFFT(&writer, subScope), &voiceOffset, ui.get(),
            AnalyserComponent::FilterOverlay::None);
        juce::Image unchangedSpectrum(juce::Image::ARGB, 512, 200, true);
        juce::Graphics changedGraphics(unchangedSpectrum);
        changedFilter.Draw(changedGraphics, unchangedSpectrum.getBounds());
        bool equal = true;
        for (int y = 0; y < spectrum.getHeight(); ++y)
        {
            for (int x = 0; x < spectrum.getWidth(); ++x)
            {
                equal = equal && spectrum.getPixelAt(x, y) == unchangedSpectrum.getPixelAt(x, y);
            }
        }

        DOCTEST_CHECK(equal);
    }
}

DOCTEST_TEST_CASE("Quad analyser: mix draws five separate colored spectra without transfer functions")
{
    using Scope = SmartGridOne::QuadScopes;
    using Type = QuadAnalyserComponent::Type;
    auto ui = std::make_unique<TheNonagonSquiggleBoyInternal::UIState>();
    auto& writer = ui->m_squiggleBoyUIState.m_quadScopeWriter;
    for (size_t sample = 0; sample < WindowedFFT::Transform::x_tableSize; ++sample)
    {
        const float phase = 2.0f * static_cast<float>(M_PI) * sample / WindowedFFT::Transform::x_tableSize;
        for (size_t scope = 0; scope < static_cast<size_t>(Scope::NumScopes); ++scope)
        {
            QuadFloat values;
            for (size_t speaker = 0; speaker < 4; ++speaker)
            {
                values[speaker] = 0.5f * std::sin((8 + 16 * scope + 2 * speaker) * phase);
            }

            writer.Write(scope, values);
        }

        AdvanceStoredSample(writer);
    }

    writer.Publish();
    writer.AcceptSamples();
    auto analyser = std::make_unique<QuadAnalyserComponent>(ui.get(), Type::Mix);
    analyser->m_drawAll = false;
    juce::Image spectrum(juce::Image::ARGB, 1024, 512, true);
    juce::Graphics graphics(spectrum);
    analyser->Draw(graphics, spectrum.getBounds());
    const Scope x_scopes[] = {Scope::Delay, Scope::Reverb, Scope::PartialMachine, Scope::Dry, Scope::Sub};
    const SmartGrid::Color x_colors[] =
    {
        SmartGrid::Color::Pink, SmartGrid::Color::Purple, SmartGrid::Color::Cyan,
        SmartGrid::Color::Yellow, SmartGrid::Color::White
    };
    for (size_t source = 0; source < 5; ++source)
    {
        DOCTEST_CAPTURE(source);
        for (size_t speaker = 0; speaker < 4; ++speaker)
        {
            const auto& components = analyser->m_quadWindowedFFT[source].m_dft.m_components;
            size_t peak = 0;
            for (size_t bin = 1; bin < WindowedFFT::Transform::x_maxComponents; ++bin)
            {
                if (std::abs(components[bin][speaker]) > std::abs(components[peak][speaker]))
                {
                    peak = bin;
                }
            }

            DOCTEST_CHECK(peak == 8 + 16 * static_cast<size_t>(x_scopes[source]) + 2 * speaker);
            for (Type type : {Type::Delay, Type::Reverb, Type::PartialMachine})
            {
                DOCTEST_CHECK(analyser->GetTransferFunctionForSpeaker(type, speaker) == nullptr);
            }
        }

        const auto color = x_colors[source];
        const int maxColor = std::max({color.m_red, color.m_green, color.m_blue});
        size_t pixels[4] = {};
        for (int y = 0; y < spectrum.getHeight(); ++y)
        {
            for (int x = 0; x < spectrum.getWidth(); ++x)
            {
                const auto pixel = spectrum.getPixelAt(x, y);
                const int maxPixel = std::max({pixel.getRed(), pixel.getGreen(), pixel.getBlue()});
                if (maxPixel > 32
                    && std::abs(pixel.getRed() * maxColor - color.m_red * maxPixel) <= 3 * maxColor
                    && std::abs(pixel.getGreen() * maxColor - color.m_green * maxPixel) <= 3 * maxColor
                    && std::abs(pixel.getBlue() * maxColor - color.m_blue * maxPixel) <= 3 * maxColor)
                {
                    ++pixels[(y >= spectrum.getHeight() / 2 ? 2 : 0) + (x >= spectrum.getWidth() / 2 ? 1 : 0)];
                }
            }
        }

        for (size_t count : pixels)
        {
            DOCTEST_CHECK(count > 5);
        }
    }
}

DOCTEST_TEST_CASE("Scope: reduced point counts preserve the time axis and end marker")
{
    auto writer = std::make_unique<ScopeWriterGeneric<1, 1>>(256, 4096);
    writer->RecordStart(0, 0);
    for (size_t sample = 0; sample < 128; ++sample)
    {
        writer->Write(0, static_cast<float>(sample) / 127.0f);
        AdvanceStoredSample(*writer);
    }

    writer->Publish();
    writer->AcceptSamples();
    for (size_t points : {128, 256, 1024})
    {
        DOCTEST_CAPTURE(points);
        ScopeReader reader(writer.get(), 0, 0, points);
        PathDrawer drawer(100, 200, 0, 0);
        juce::Image image(juce::Image::ARGB, 204, 104, true);
        juce::Graphics g(image);
        drawer.DrawScopePath(g, juce::Colours::white, reader, 1, 0);
        for (int x : {25, 100, 175})
        {
            int y = 100 - x / 2;
            bool painted = false;
            for (int dy = -2; dy <= 2; ++dy)
            {
                painted |= image.getPixelAt(x, y + dy).getAlpha() > 0;
            }

            DOCTEST_CHECK(painted);
        }

        drawer.DrawScopeMarker(g, juce::Colours::cyan, reader, 1, 0);
        DOCTEST_CHECK(image.getPixelAt(200, 1) == juce::Colours::cyan);
    }
}

DOCTEST_TEST_CASE("Delay waveform: the shared magnitude scope draws a symmetric decibel envelope")
{
    auto ui = std::make_unique<TheNonagonSquiggleBoyInternal::UIState>();
    auto& state = ui->m_squiggleBoyUIState.m_delayUIState;
    TimeWarpInverter<8192> inverse(1024.0);
    state.m_scopeWriter.SetTimeWarp(0, &inverse);
    for (size_t sample = 0; sample <= 2304; ++sample)
    {
        inverse.Write(static_cast<double>(sample) / 1024.0, static_cast<double>(sample));
        if (sample % 1024 == 0)
        {
            for (size_t channel = 0; channel < 4; ++channel)
            {
                state.m_scopeWriter.SetPeriodic(0, channel, {0.0, 1.0});
            }
        }

        const float levels[] = {1.0f, 0.1f, 0.01f, 0.0f};
        state.m_scopeWriter.Write(0, QuadFloat::Splat(levels[(sample % 1024) / 256]));
        state.m_scopeWriter.AdvanceIndex();
    }

    state.m_scopeWriter.Publish();
    state.m_scopeWriter.AcceptSamples();
    QuadDelayEnvelopeVisualizerComponent visualizer(ui.get());
    juce::Image image(juce::Image::ARGB, 1024, 400, true);
    juce::Graphics graphics(image);
    visualizer.Draw(graphics, image.getBounds());
    for (int channel = 0; channel < 4; ++channel)
    {
        int top = channel * 100;
        DOCTEST_CHECK(image.getPixelAt(128, top + 5).getRed() > 100);
        DOCTEST_CHECK(image.getPixelAt(384, top + 5) == juce::Colours::black);
        DOCTEST_CHECK(image.getPixelAt(384, top + 20).getRed() > 100);
        DOCTEST_CHECK(image.getPixelAt(384, top + 50).getRed() > 100);
        DOCTEST_CHECK(image.getPixelAt(640, top + 20) == juce::Colours::black);
        DOCTEST_CHECK(image.getPixelAt(640, top + 50).getRed() > 100);
        DOCTEST_CHECK(image.getPixelAt(640, top + 85) == juce::Colours::black);
        DOCTEST_CHECK(image.getPixelAt(896, top + 95) == juce::Colours::black);
        for (int x : {128, 384, 640, 896})
        {
            for (int y = 0; y < 50; ++y)
            {
                DOCTEST_CHECK(image.getPixelAt(x, top + y) == image.getPixelAt(x, top + 99 - y));
            }
        }
    }
}

DOCTEST_TEST_CASE("Delay waveform: each lane draws its magnitude and heads on its own loop axis")
{
    auto ui = std::make_unique<TheNonagonSquiggleBoyInternal::UIState>();
    auto& state = ui->m_squiggleBoyUIState.m_delayUIState;
    constexpr size_t x_samplesPerMasterCycle = 3072;
    TimeWarpInverter<8192> inverse(x_samplesPerMasterCycle);
    auto& writer = state.m_scopeWriter;
    writer.SetTimeWarp(0, &inverse);
    for (size_t lane = 0; lane < 4; ++lane)
    {
        writer.SetPeriodic(0, lane, {0.0, 1.0 / (lane + 1)});
        state.m_readHeadPhase[lane].store(2.0 - 1.0 / 32.0);
    }

    for (size_t sample = 0; sample <= 69 * x_samplesPerMasterCycle / 32; ++sample)
    {
        double phase = static_cast<double>(sample) / x_samplesPerMasterCycle;
        inverse.Write(phase, static_cast<double>(sample));
        writer.Write(0, QuadFloat::Splat(phase >= 2.0 ? 1.0f : 0.0f));
        writer.AdvanceIndex();
    }

    writer.Publish();
    writer.AcceptSamples();
    QuadDelayEnvelopeVisualizerComponent visualizer(ui.get());
    juce::Image image(juce::Image::ARGB, 1024, 160, true);
    juce::Graphics graphics(image);
    visualizer.Draw(graphics, image.getBounds());
    for (int lane = 0; lane < 4; ++lane)
    {
        DOCTEST_CAPTURE(lane);
        auto strip = image.getClippedImage({0, lane * 40, 1024, 40});
        int writeX = 160 * (lane + 1);
        int readX = 1024 - 32 * (lane + 1);
        DOCTEST_CHECK(std::abs(FindPeakX(strip, [](juce::Colour colour)
        {
            return colour.getRed() > colour.getGreen() && colour.getGreen() > colour.getBlue();
        }) - writeX) <= 1.0f);
        DOCTEST_CHECK(std::abs(FindPeakX(strip, [](juce::Colour colour)
        {
            return colour.getBlue() == colour.getGreen() && colour.getGreen() > colour.getRed();
        }) - readX) <= 1.0f);
        DOCTEST_CHECK(strip.getPixelAt(writeX - 16, 20).getRed() > 100);
        DOCTEST_CHECK(strip.getPixelAt(writeX + 16, 20) == juce::Colours::black);
    }
}

DOCTEST_TEST_CASE("Time warp scope: unwarped periodic axis, cursor, and disconnected vertical wraps")
{
    for (bool reverse : {false, true})
    {
        DOCTEST_CAPTURE(reverse);
        auto ui = std::make_unique<TheNonagonSquiggleBoyInternal::UIState>();
        ui->m_squiggleBoyUIState.m_activeTrack.store(0);
        ui->m_nonagonUIState.m_loopMultiplier[0].store(1);
        ui->m_tempoHz.store(static_cast<double>(SampleTimer::x_sampleRate) / 32768.0);
        auto& writer = ui->m_squiggleBoyUIState.m_monoScopeWriter;
        size_t scope = static_cast<size_t>(SmartGridOne::MonoScopes::TheoryOfTime);
        TimeWarpInverter<8192> inverse(4096.0);
        writer.SetTimeWarp(scope, &inverse);
        writer.SetPeriodic(scope, 0, {0.0, 1.0});
        for (size_t sample = 0; sample <= 40960; ++sample)
        {
            double phase = static_cast<double>(sample) / 32768.0;
            inverse.Write(phase, static_cast<double>(sample));
            float displacement = reverse ? -0.25 - 2.0 * (phase - std::floor(phase)) : -0.5;
            writer.Write(scope, displacement);
            writer.AdvanceIndex();
        }

        writer.Publish();
        writer.AcceptSamples();
        TheoryOfTimeScopeComponent component(ui.get());
        juce::Image image(juce::Image::ARGB, 1024, 200, true);
        juce::Graphics graphics(image);
        component.Draw(graphics, image.getBounds());
        int wrapX = reverse ? 768 : 512;
        for (int y = 10; y < 190; ++y)
        {
            DOCTEST_CHECK(image.getPixelAt(wrapX, y) == juce::Colours::black);
        }

        int markerY = reverse ? 100 : 50;
        DOCTEST_CHECK(image.getPixelAt(255, markerY - 2).getRed() > 200);
        DOCTEST_CHECK(image.getPixelAt(640, 175).getRed() > 50);
        ui->m_tempoHz.store(20.0);
        component.Draw(graphics, image.getBounds());
        DOCTEST_CHECK(image.getPixelAt(255, markerY - 2) == juce::Colours::black);
    }
}

DOCTEST_TEST_CASE("Scope gaps: missing history draws neither zero nor the time-warp diagonal")
{
    struct CountingInverse : TimeWarpInverter<8192>
    {
        mutable size_t m_reads = 0;

        CountingInverse() : TimeWarpInverter(1024.0)
        {
        }

        double ReadInverse(double phase, double cutoff) const override
        {
            ++m_reads;
            return TimeWarpInverter::ReadInverse(phase, cutoff);
        }
    } inverse;
    auto ui = std::make_unique<TheNonagonSquiggleBoyInternal::UIState>();
    auto& mono = ui->m_squiggleBoyUIState.m_monoScopeWriter;
    auto& delay = ui->m_squiggleBoyUIState.m_delayUIState.m_scopeWriter;
    size_t scope = static_cast<size_t>(SmartGridOne::MonoScopes::TheoryOfTime);
    ui->m_nonagonUIState.m_loopMultiplier[0].store(1);
    mono.SetTimeWarp(scope, &inverse);
    mono.SetPeriodic(scope, 0, {0.0, 1.0});
    delay.SetTimeWarp(0, &inverse);
    for (size_t lane = 0; lane < 4; ++lane)
    {
        delay.SetPeriodic(0, lane, {0.0, 1.0});
    }

    for (size_t sample = 0; sample <= 1280; ++sample)
    {
        inverse.Write(static_cast<double>(sample) / 1024.0, static_cast<double>(sample));
        mono.Write(scope, -0.25f);
        delay.Write(0, QuadFloat::Splat(0.1f));
        mono.AdvanceIndex();
        delay.AdvanceIndex();
    }

    mono.Publish();
    mono.AcceptSamples();
    delay.Publish();
    delay.AcceptSamples();
    ScopeReaderFactory factory(&mono, 0, scope, 256);
    TheoryOfTimeScopeComponent::DrawFn fn(&factory);
    inverse.m_reads = 0;
    DOCTEST_CHECK(fn.PhaseAt(192.0) == 0.5);
    DOCTEST_CHECK(inverse.m_reads == 1);
    for (size_t cell = 450; cell <= 575; ++cell)
    {
        inverse.ClearCell(cell);
    }

    DOCTEST_CHECK_FALSE(std::isfinite(fn.PhaseAt(128.0)));
    juce::Image warpImage(juce::Image::ARGB, 512, 200, true);
    juce::Graphics warpGraphics(warpImage);
    TheoryOfTimeScopeComponent warp(ui.get());
    warp.Draw(warpGraphics, warpImage.getBounds());
    for (int y = 5; y < 195; ++y)
    {
        DOCTEST_CHECK(warpImage.getPixelAt(256, y) == juce::Colours::black);
    }

    juce::Image delayImage(juce::Image::ARGB, 512, 200, true);
    juce::Graphics delayGraphics(delayImage);
    QuadDelayEnvelopeVisualizerComponent waveform(ui.get());
    waveform.Draw(delayGraphics, delayImage.getBounds());
    for (int y = 0; y < 200; ++y)
    {
        DOCTEST_CHECK(delayImage.getPixelAt(256, y) == juce::Colours::black);
    }

    ScopeReader reader(&mono, 0, scope, 256);
    juce::Image scopeImage(juce::Image::ARGB, 512, 200, true);
    juce::Graphics scopeGraphics(scopeImage);
    PathDrawer drawer(200, 512, 0, 0);
    drawer.DrawScopePath(scopeGraphics, juce::Colours::white, reader, 1.0f, 1.0f);
    DOCTEST_CHECK(scopeImage.getPixelAt(200, 50).getAlpha() > 0);
    for (int y = 0; y < 200; ++y)
    {
        DOCTEST_CHECK(scopeImage.getPixelAt(256, y).getAlpha() == 0);
    }
}

DOCTEST_TEST_CASE("Sampled response rendering: percentile motion respects the GPU mitigation")
{
    SampledTransferFunction::Config config;
    config.m_capacity = 64;
    config.m_numSamples = 32;
    TransferFunctionGeneric<FlatSampledResponse> stationary(config);
    TransferFunctionGeneric<FlatSampledResponse> moving(config);
    for (size_t i = 0; i < 32; ++i)
    {
        FlatSampledResponse snapshot;
        snapshot.m_gain = 0.4f;
        stationary.m_history.Push(snapshot);
        snapshot.m_gain = i < 8 ? 0.1f : i < 24 ? 0.4f : 1.0f;
        moving.m_history.Push(snapshot);
    }

    juce::Image still(juce::Image::ARGB, 320, 200, true);
    juce::Image blur(juce::Image::ARGB, 320, 200, true);
    juce::Graphics stillGraphics(still);
    juce::Graphics blurGraphics(blur);
    PathDrawer drawer(200, 320, 0, 0);
    drawer.DrawSampledFrequencyResponse(stillGraphics, juce::Colours::cyan, stationary);
    drawer.DrawSampledFrequencyResponse(blurGraphics, juce::Colours::cyan, moving);
    int stillRows = 0;
    int blurRows = 0;
    for (int y = 0; y < 200; ++y)
    {
        stillRows += still.getPixelAt(160, y).getAlpha() > 0 ? 1 : 0;
        blurRows += blur.getPixelAt(160, y).getAlpha() > 0 ? 1 : 0;
#if TEMPORARY_REDUCE_GPU
        DOCTEST_CHECK(blur.getPixelAt(160, y) == still.getPixelAt(160, y));
#endif
    }

    DOCTEST_CHECK(stillRows > 0);
    DOCTEST_CHECK(stillRows <= 3);
#if TEMPORARY_REDUCE_GPU
    DOCTEST_CHECK(blurRows == stillRows);
#else
    DOCTEST_CHECK(blurRows >= 30);
#endif
    DOCTEST_CHECK(FindPeakX(still, [](juce::Colour colour) { return colour.getAlpha() > 128; })
        == doctest::Approx(FindPeakX(blur, [](juce::Colour colour) { return colour.getAlpha() > 128; })).epsilon(0.01));

    if (const char* outputPath = std::getenv("SMARTGRID_RESPONSE_PREVIEW"))
    {
        juce::Image preview(juce::Image::ARGB, 640, 400, true);
        juce::Graphics graphics(preview);
        graphics.fillAll(juce::Colours::black);
        graphics.drawImageAt(still, 0, 0);
        graphics.drawImageAt(blur, 320, 0);
        OPLowPassFilter::UIState cutoff(config);
        OPLowPassFilter lowPass;
        for (size_t i = 0; i < 32; ++i)
        {
            float hz = 2000.0f * std::exp2(2 * std::sin(2 * juce::MathConstants<float>::pi * i / 32));
            lowPass.SetAlphaFromNatFreq(hz / SampleTimer::x_sampleRate);
            cutoff.m_history.Push(lowPass.MakeSnapshot());
        }

        PathDrawer responseDrawer(200, 640, 0, 200);
        responseDrawer.DrawSampledFrequencyResponse(graphics, juce::Colours::orange, cutoff);
        juce::File file(outputPath);
        auto stream = file.createOutputStream();
        DOCTEST_REQUIRE(stream != nullptr);
        juce::PNGImageFormat png;
        DOCTEST_CHECK(png.writeImageToStream(preview, *stream));
    }
}

DOCTEST_TEST_CASE("Physical Modeling response: SRR images pass through the excitation filter and comb")
{
    auto ui = std::make_unique<TheNonagonSquiggleBoyInternal::UIState>();
    auto& squiggle = ui->m_squiggleBoyUIState;
    squiggle.m_voiceSourceUIState[0].m_sourceMachine.store(
        SquiggleBoyTrack::VoiceConfig::SourceMachine::PhysicalModeling);
    TrioPhysicalModelingSource source(17);
    TrioPhysicalModelingSource::Input input;
    input.m_mainSVFCutoff = TrioFloat::Splat(0.02f);
    input.m_mainSVFMorph = TrioFloat::Splat(0);
    input.m_sampleRateReducerFreq = TrioFloat::Splat(0.25f);
    source.Process(input);
    auto snapshot = source.MakeSnapshot();
    snapshot.m_combFilter.m_branch[0].Set(0, TunedDecayComb::ComputeCoefficients(
        0.05, 1, std::log2(5.0), 7, SampleTimer::x_sampleRate));
    squiggle.m_physicalModelingUIState[0].m_history.Push(snapshot);

    int voiceOffset = 0;
    PhysicalModelingFrequencyResponseComponent analyser(ui.get(), &voiceOffset);
    analyser.m_logX = false;
    constexpr int x_width = PathDrawer::x_numPoints - 1;
    constexpr int x_height = 400;
    juce::Image image(juce::Image::ARGB, x_width, x_height, true);
    juce::Graphics graphics(image);
    analyser.Draw(graphics, {0, 0, x_width, x_height});
    const auto& plot = analyser.m_srrResponse;
    DOCTEST_REQUIRE(plot.m_preSrr.m_frequencies.size() == PathDrawer::x_numPoints);
    DOCTEST_CHECK(plot.m_srrRate[0] == 0.25f);
    const int nyquistX = static_cast<int>(std::round(x_width * 0.25));
    DOCTEST_CHECK(image.getPixelAt(nyquistX, 0).getBrightness() > 0.1f);
    DOCTEST_CHECK(image.getPixelAt(nyquistX, 3).getBrightness() == 0);
    DOCTEST_CHECK(image.getPixelAt(nyquistX, 5).getBrightness() > 0.1f);

    const int x = static_cast<int>(std::round(x_width * 0.46));
    const auto& frequency = plot.m_preSrr.m_frequencies[x];
    double f = frequency.m_cyclesPerSample[0];
    auto reflected = ResponseFrequency::CyclesPerSample(std::abs(f - 0.25));
    float svf = snapshot.m_mainSVF.MagnitudeSquaredResponse(reflected, 0);
    float comb = snapshot.m_combFilter.MagnitudeSquaredResponse(frequency, 0);
    float lowPass = snapshot.m_excitationLowPass.MagnitudeSquaredResponse(frequency, 0);
    constexpr float x_gain = TrioPhysicalModelingSource::x_excitationGain;
    float postSrr = lowPass * comb * (x_gain * x_gain);
    DOCTEST_CHECK(plot.m_postSrr[x][0].m_median == doctest::Approx(postSrr));
    DOCTEST_CHECK(comb != doctest::Approx(snapshot.m_combFilter.MagnitudeSquaredResponse(reflected, 0)));
    float power = svf * postSrr * SRRResponsePlot::HoldPower(frequency, 0.25);
    float normalized = PathDrawer::NormalizeDb(10 * std::log10(power));
    DOCTEST_REQUIRE(normalized > 0);
    int y = static_cast<int>(std::round(x_height * (1 - normalized / 2)));
    float brightness = 0;
    for (int dy = -3; dy <= 3; ++dy)
    {
        brightness = std::max(brightness, image.getPixelAt(x, y + dy).getBrightness());
    }

    DOCTEST_CHECK(brightness > 0.06f);
}

DOCTEST_TEST_CASE("Sampled response rendering: resizing retains the same narrow-resonance frequency grid")
{
    PhysicalModelingSource::UIState response;
    PhysicalModelingSource source(42);
    auto snapshot = source.MakeSnapshot();
    MorphingTPTSVFFilterGeneric<float, 1> svf;
    svf.SetCutoffResonanceAndMorph(SampleTimer::HzToCycPerSamp(10000), 0.0f, 0.0f);
    snapshot.m_mainSVF = svf.MakeSnapshot();
    snapshot.m_combFilter.m_branch[0].Set(0, TunedDecayComb::ComputeCoefficients(
        1000.0 / SampleTimer::x_sampleRate, 1, std::log2(5.0), 7, SampleTimer::x_sampleRate));
    response.m_history.Push(snapshot);
    SampledResponsePlot first;
    SampledResponsePlot second;
    PathDrawer(200, 317, 0, 0).PrepareSampledResponse(first, response);
    PathDrawer(200, 318, 0, 0).PrepareSampledResponse(second, response);
    DOCTEST_REQUIRE(first.m_values.size() == 1024);
    DOCTEST_REQUIRE(first.m_values.size() == second.m_values.size());
    for (size_t i = 0; i < first.m_values.size(); ++i)
    {
        DOCTEST_CHECK(first.m_frequencies[i].m_cyclesPerSample == second.m_frequencies[i].m_cyclesPerSample);
        DOCTEST_CHECK(first.m_values[i].m_median == second.m_values[i].m_median);
    }
}
