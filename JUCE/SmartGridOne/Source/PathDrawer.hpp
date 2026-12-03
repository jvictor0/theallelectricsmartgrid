#pragma once

#include <JuceHeader.h>
#include "ScopeWriter.hpp"
#include "TransferFunction.hpp"
#include "SampledTransferFunction.hpp"

// Temporarily skip the percentile ribbons on iOS to reduce the drawing load
// implicated in audio dropouts (Apple feedback FB25575610).
//
#ifndef TEMPORARY_REDUCE_GPU
#define TEMPORARY_REDUCE_GPU JUCE_IOS
#endif

struct PathDrawer
{
    enum class Floor
    {
        Draw,
        Skip,
    };

    static constexpr size_t x_numPoints = 1024;
    static constexpr float x_minFrequency = 1.0f / (2.0f * WindowedFFT::Transform::x_tableSize);
    static constexpr float x_maxFrequency = 0.5f;
    static constexpr double x_maxScopeMarkerFrequency = 10.0;

    float m_height;
    float m_width;
    float m_xMin;
    float m_yMin;

    bool m_logX;
    bool m_scaleY;

    const std::array<float, x_numPoints>& m_bucketExpX = LogFrequencyBuckets();

    PathDrawer()
        : m_height(0)
        , m_width(0)
        , m_xMin(0)
        , m_yMin(0)
        , m_logX(true)
        , m_scaleY(false)
    {
    }

    PathDrawer(float height, float width, float xMin, float yMin)
        : m_height(height)
        , m_width(width)
        , m_xMin(xMin)
        , m_yMin(yMin)
        , m_logX(true)
        , m_scaleY(false)
    {
    }

    static const std::array<float, x_numPoints>& LogFrequencyBuckets()
    {
        static const auto x_buckets = []
        {
            std::array<float, x_numPoints> buckets;
            for (size_t i = 0; i < x_numPoints; ++i)
            {
                buckets[i] = x_minFrequency * std::pow(x_maxFrequency / x_minFrequency,
                    static_cast<float>(i) / (x_numPoints - 1));
            }

            return buckets;
        }();
        return x_buckets;
    }

    static float NormalizeDb(float x)
    {
        return std::max(0.0f, (x + 60) / 60);
    }

    static float AmpToDb(float x)
    {
        return 20 * std::log10(std::max(0.00001f, x));
    }

    static float AmpToDbNormalized(float x)
    {
        return NormalizeDb(AmpToDb(x));
    }

    static float LinearToLog(float x)
    {
        return std::log(x / x_minFrequency) / std::log(x_maxFrequency / x_minFrequency);
    }

    static bool IsValidFrequency(float frequency)
    {
        return std::isfinite(frequency) && frequency > 0.0f;
    }

    template<typename Fn>
    void DrawPath(juce::Graphics& g, juce::Colour colour, Floor floor, Fn fn)
    {
        juce::Path path;

        float yScale = 1;
        float yOffset = 0;
        if (m_scaleY)
        {
            float minY = std::numeric_limits<float>::max();
            float maxY = std::numeric_limits<float>::min();
            for (size_t j = 0; j < x_numPoints; ++j)
            {
                float xIn = m_logX ? m_bucketExpX[j] : static_cast<float>(j) / x_numPoints;
                float y = fn(xIn);
                minY = std::min(minY, y);
                maxY = std::max(maxY, y);
            }

            yScale = 1 / (maxY - minY);
            yOffset = -minY;
        }

        size_t runLength = 0;
        auto finishSpectrumRun = [&]
        {
            if (runLength == 1)
            {
                // A lone visible bin needs a short stroke of its own.
                //
                auto point = path.getCurrentPosition();
                float halfBinWidth = m_width / (2 * (x_numPoints - 1));
                path.startNewSubPath(std::max(m_xMin, point.x - halfBinWidth), point.y);
                path.lineTo(std::min(m_xMin + m_width, point.x + halfBinWidth), point.y);
            }

            runLength = 0;
        };

        for (size_t j = 0; j < x_numPoints; ++j)
        {
            float xIn = m_logX ? m_bucketExpX[j] : static_cast<float>(j);
            float y = fn(xIn);
            if (floor == Floor::Skip && y <= 0.0f)
            {
                finishSpectrumRun();
                continue;
            }

            float screenY = m_height * (1 - (yScale * y + yOffset));
            float x = static_cast<float>(j) / static_cast<float>(x_numPoints - 1);
            float screenX = m_width * x;
            if (runLength == 0)
            {
                path.startNewSubPath(m_xMin + screenX, m_yMin + screenY);
            }
            else
            {
                path.lineTo(m_xMin + screenX, m_yMin + screenY);
            }

            ++runLength;
        }

        if (floor == Floor::Skip)
        {
            finishSpectrumRun();
        }
        else
        {
            path.lineTo(m_xMin + m_width, m_yMin + m_height);
        }

        if (path.isEmpty())
        {
            return;
        }

        g.setColour(colour);
        g.strokePath(path, juce::PathStrokeType(1.0f));
    }

    template<size_t Size>
    struct WindowedDFTFn
    {
        WindowedFFTGeneric<Size>* m_windowedFFT;
        size_t m_lane;
        float m_freqScale;
        float m_halfBucketRatio;
        float m_halfBucketWidth;

        WindowedDFTFn(WindowedFFTGeneric<Size>* windowedFFT, size_t lane, const PathDrawer& drawer)
            : m_windowedFFT(windowedFFT)
            , m_lane(lane)
            , m_freqScale(drawer.FrequencyAxisScale())
            , m_halfBucketRatio(drawer.m_logX ? LogHalfBucketRatio() : 1.0f)
            , m_halfBucketWidth(drawer.m_logX ? 0.0f : m_freqScale / 2.0f)
        {
        }

        float operator()(float x) const
        {
            float frequency = x * m_freqScale;
            return PathDrawer::NormalizeDb(m_windowedFFT->GetPeakMagDb(
                m_lane,
                frequency / m_halfBucketRatio - m_halfBucketWidth,
                frequency * m_halfBucketRatio + m_halfBucketWidth));
        }
    };

    void DrawWindowedDFT(juce::Graphics& g, juce::Colour colour, WindowedFFT* windowedFFT)
    {
        DrawWindowedDFT(g, colour, windowedFFT, 0);
    }

    template<size_t Size>
    void DrawWindowedDFT(juce::Graphics& g, juce::Colour colour, WindowedFFTGeneric<Size>* windowedFFT, size_t lane)
    {
        WindowedDFTFn<Size> fn(windowedFFT, lane, *this);
        DrawPath(g, colour, Floor::Skip, fn);
    }

    static float LogHalfBucketRatio()
    {
        return std::pow(x_maxFrequency / x_minFrequency, 0.5f / (x_numPoints - 1));
    }

    float FrequencyAxisScale() const
    {
        // DrawPath supplies frequencies on the log axis and point indices on the linear axis.
        // Convert linear indices to cycles per engine sample, ending at Nyquist.
        //
        return m_logX ? 1.0f : x_maxFrequency / (x_numPoints - 1);
    }

    struct FrequencyResponseFn
    {
        const TransferFunction* m_transferFunction;
        float m_freqScale;

        FrequencyResponseFn(const TransferFunction* transferFunction, float freqScale)
            : m_transferFunction(transferFunction)
            , m_freqScale(freqScale)
        {
        }

        float operator()(float freq) const
        {
            float response = m_transferFunction->FrequencyResponse(freq * m_freqScale);
            return PathDrawer::AmpToDbNormalized(response) / 2.0f;
        }
    };

    void DrawFrequencyResponse(
        juce::Graphics& g,
        juce::Colour colour,
        const TransferFunction& transferFunction,
        float freqScale)
    {
        FrequencyResponseFn fn(&transferFunction, freqScale * FrequencyAxisScale());
        DrawPath(g, colour, Floor::Draw, fn);
    }

    void PrepareSampledResponse(SampledResponsePlot& plot, SampledTransferFunction& response) const
    {
        plot.Evaluate(response, x_numPoints, m_logX, x_minFrequency * SampleTimer::x_sampleRate,
            SampleTimer::x_sampleRate);
    }

    void DrawSampledFrequencyResponse(
        juce::Graphics& g,
        juce::Colour colour,
        const SampledResponsePlot& plot,
        size_t lane)
    {
        if (plot.m_values.empty())
        {
            return;
        }

        DrawResponseBand(g, colour, plot.m_frequencies.size(), [&](size_t i)
        {
            return plot.Get(i, lane);
        });
    }

    template<typename ReadValues>
    void DrawResponseBand(juce::Graphics& g, juce::Colour colour, size_t count, ReadValues readValues)
    {
        struct Point
        {
            float m_x;
            float m_lower;
            float m_median;
            float m_upper;
        };

        std::vector<Point> points;
        points.reserve(count);
        for (size_t i = 0; i < count; ++i)
        {
            float position = static_cast<float>(i) / (count - 1);
            const auto values = readValues(i);
            auto screenY = [&](float power)
            {
                return m_yMin + m_height * (1 - NormalizeDb(SampledResponsePlot::PowerToDb(power)) / 2);
            };
            points.push_back({m_xMin + m_width * position,
                screenY(values.m_lower), screenY(values.m_median), screenY(values.m_upper)});
        }

#if !TEMPORARY_REDUCE_GPU
        // Nested ribbons feather the percentile interval towards the median.
        // A stationary response has no ribbon area and retains its sharp line.
        //
        for (size_t layer = 0; layer < 4; ++layer)
        {
            float extent = 1 - static_cast<float>(layer) / 4;
            juce::Path ribbon;
            for (size_t i = 0; i < count; ++i)
            {
                const auto& point = points[i];
                float y = point.m_median + extent * (point.m_upper - point.m_median);
                if (i == 0)
                {
                    ribbon.startNewSubPath(point.m_x, y);
                }
                else
                {
                    ribbon.lineTo(point.m_x, y);
                }
            }

            for (size_t i = count; i > 0; --i)
            {
                const auto& point = points[i - 1];
                ribbon.lineTo(point.m_x, point.m_median + extent * (point.m_lower - point.m_median));
            }

            ribbon.closeSubPath();
            g.setColour(colour.withMultipliedAlpha(0.09f));
            g.fillPath(ribbon);
        }
#endif

        juce::Path median;
        median.startNewSubPath(points.front().m_x, points.front().m_median);
        for (size_t i = 1; i < count; ++i)
        {
            median.lineTo(points[i].m_x, points[i].m_median);
        }

        g.setColour(colour.withMultipliedAlpha(0.8f));
        g.strokePath(median, juce::PathStrokeType(1));
    }

    void DrawSampledFrequencyResponse(juce::Graphics& g, juce::Colour colour,
        SampledTransferFunction& response)
    {
        SampledResponsePlot plot;
        PrepareSampledResponse(plot, response);
        DrawSampledFrequencyResponse(g, colour, plot, 0);
    }

    struct ScopeReaderFn
    {
        ScopeReader* m_scopeReader;
        float m_yScale;
        float m_yOffset;

        ScopeReaderFn(ScopeReader* scopeReader, float yScale, float yOffset)
            : m_scopeReader(scopeReader)
            , m_yScale(yScale)
            , m_yOffset(yOffset)
        {
        }

        float operator()(double x) const
        {
            float y = m_scopeReader->Get(x);
            return y * m_yScale + m_yOffset;
        }
    };

    void DrawScopePath(juce::Graphics& g, juce::Colour colour, ScopeReader& scopeReader, float yScale, float yOffset)
    {
        juce::Path path;
        ScopeReaderFn fn(&scopeReader, yScale, yOffset);
        double transferSample = scopeReader.m_transferXSample;
        size_t numPoints = scopeReader.m_numXSamples;
        bool connected = false;

        for (size_t j = 0; j < numPoints; ++j)
        {
            double sample = static_cast<double>(j);
            float y = fn(sample);
            if (!std::isfinite(y))
            {
                connected = false;
                continue;
            }

            float screenY = m_height * (1.0f - y);
            float screenX = m_width * static_cast<float>(j) / static_cast<float>(numPoints);
            if (!connected || (sample - 1.0 < transferSample && transferSample <= sample))
            {
                path.startNewSubPath(m_xMin + screenX, m_yMin + screenY);
            }
            else
            {
                path.lineTo(m_xMin + screenX, m_yMin + screenY);
            }

            connected = true;
        }

        g.setColour(colour);
        g.strokePath(path, juce::PathStrokeType(1.0f));
    }

    static bool ShouldDrawScopeMarker(double durationSeconds)
    {
        return durationSeconds > 1.0 / x_maxScopeMarkerFrequency;
    }

    static bool ShouldDrawScopeMarker(const ScopeReader& scopeReader)
    {
        if (scopeReader.m_empty)
        {
            return false;
        }

        return ShouldDrawScopeMarker(scopeReader.m_sampleExtent / SampleTimer::x_sampleRate);
    }

    void DrawScopeMarker(
        juce::Graphics& g,
        juce::Colour colour,
        ScopeReader& scopeReader,
        float yScale,
        float yOffset)
    {
        if (!ShouldDrawScopeMarker(scopeReader))
        {
            return;
        }

        double transferSample = std::max(0.0, scopeReader.m_transferXSample - 1.0);
        double lastSample = static_cast<double>(scopeReader.m_numXSamples - 1);
        double clampedSample = std::min(transferSample, lastSample);
        double xFrac = clampedSample / lastSample;
        float screenX = m_xMin + m_width * xFrac;
        float y = ScopeReaderFn(&scopeReader, yScale, yOffset)(clampedSample);
        if (!std::isfinite(y))
        {
            return;
        }

        float screenY = m_yMin + m_height * (1.0f - y);
        float markerRadius = 3.0f;
        g.setColour(colour);
        g.fillEllipse(screenX - markerRadius, screenY - markerRadius, markerRadius * 2.0f, markerRadius * 2.0f);
    }
};
