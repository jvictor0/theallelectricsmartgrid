#pragma once

#include "QuadUtils.hpp"
#include <cmath>

// Ring buffer of Size interleaved channels, each read at its own delay.
//
template <typename Number, size_t Size, size_t MaxDelaySamples>
struct DelayLineGeneric
{
    using Vector = MultiChannelNumber<Number, Size>;
    static constexpr size_t x_maxDelaySamples = MaxDelaySamples;

    Vector m_delayLine[x_maxDelaySamples];
    size_t m_index;

    DelayLineGeneric()
        : m_index(0)
    {
        for (size_t i = 0; i < x_maxDelaySamples; ++i)
        {
            m_delayLine[i] = Vector::Splat(0);
        }
    }

    void Write(const Vector& x)
    {
        m_delayLine[m_index] = x;
        m_index = (m_index + 1) % x_maxDelaySamples;
    }

    static Number MirrorDelayTime(Number delaySamples)
    {
        while (delaySamples < 0 || delaySamples > x_maxDelaySamples)
        {
            if (delaySamples < 0)
            {
                delaySamples = -delaySamples;
            }
            else
            {
                delaySamples = 2 * x_maxDelaySamples - delaySamples;
            }
        }

        return delaySamples;
    }

    Vector Read(const Vector& delaySamples)
    {
        return ReadCubic(delaySamples);
    }

    Vector ReadCubic(const Vector& delaySamples)
    {
        Vector ySub1, y0, y1, y2, alpha;
        for (size_t lane = 0; lane < Size; ++lane)
        {
            Number delay = MirrorDelayTime(delaySamples[lane]);
            Number roundedDelay = std::ceil(delay);
            size_t i0 = (m_index + x_maxDelaySamples - static_cast<size_t>(roundedDelay)) % x_maxDelaySamples;
            size_t iSub1 = (i0 + x_maxDelaySamples - 1) % x_maxDelaySamples;
            ySub1[lane] = m_delayLine[iSub1][lane];
            y0[lane] = m_delayLine[(iSub1 + 1) % x_maxDelaySamples][lane];
            y1[lane] = m_delayLine[(iSub1 + 2) % x_maxDelaySamples][lane];
            y2[lane] = m_delayLine[(iSub1 + 3) % x_maxDelaySamples][lane];
            alpha[lane] = roundedDelay - delay;
        }

        Vector c = y1 - ySub1;
        Vector d = Vector::FusedMultiplyAdd(ySub1, Vector::Splat(2),
            Vector::FusedMultiplyAdd(y0, Vector::Splat(-5), y1 * 4)) - y2;
        Vector e = Vector::FusedMultiplyAdd(y0 - y1, Vector::Splat(3), y2 - ySub1);
        return Vector::FusedMultiplyAdd(alpha * static_cast<Number>(0.5),
            Vector::FusedMultiplyAdd(alpha, Vector::FusedMultiplyAdd(alpha, e, d), c), y0);
    }

    Vector ReadLinear(const Vector& delaySamples)
    {
        Vector y0, y1, alpha;
        for (size_t lane = 0; lane < Size; ++lane)
        {
            Number delay = MirrorDelayTime(delaySamples[lane]);
            Number roundedDelay = std::ceil(delay);
            size_t i0 = (m_index + x_maxDelaySamples - static_cast<size_t>(roundedDelay)) % x_maxDelaySamples;
            y0[lane] = m_delayLine[i0][lane];
            y1[lane] = m_delayLine[(i0 + 1) % x_maxDelaySamples][lane];
            alpha[lane] = roundedDelay - delay;
        }

        return Vector::FusedMultiplyAdd(alpha, y1 - y0, y0);
    }

    Number ReadAtIndex(size_t channel, Number index)
    {
        size_t iSub1 = static_cast<size_t>(index - 1) % x_maxDelaySamples;
        size_t i0 = (iSub1 + 1) % x_maxDelaySamples;
        size_t i1 = (iSub1 + 2) % x_maxDelaySamples;
        size_t i2 = (iSub1 + 3) % x_maxDelaySamples;

        Number ySub1 = m_delayLine[iSub1][channel];
        Number y0 = m_delayLine[i0][channel];
        Number y1 = m_delayLine[i1][channel];
        Number y2 = m_delayLine[i2][channel];

        Number c = y1 - ySub1;
        Number d = 2 * ySub1 - 5 * y0 + 4 * y1 - y2;
        Number e = -ySub1 + 3 * (y0 - y1) + y2;
        Number alpha = index - std::floor(index);
        
        return y0 + alpha * (c + alpha * (d + alpha * e)) / 2;
    }
};

template <size_t MaxDelaySamples>
using DelayLine = DelayLineGeneric<float, 1, MaxDelaySamples>;

template <size_t MaxDelaySamples>
using QuadDelayLine = DelayLineGeneric<float, 4, MaxDelaySamples>;
