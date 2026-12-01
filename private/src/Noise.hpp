#pragma once

#include "MultiChannelNumber.hpp"
#include "WhiteNoiseGenerate.hpp"
#include "WhiteNoiseInitialize.hpp"
#include "WhiteNoiseNext.hpp"
#include "WhiteNoiseUniform.hpp"
#include <cstdint>

// Approximately Gaussian white noise per channel, with standard deviation 1/3.
// Each channel runs its own xorshift32 generator; two draws split into four
// 16-bit uniforms whose Irwin-Hall sum is rescaled to the target deviation.
// Output is bounded to +-2 / sqrt(3).
//
template <size_t Size>
struct WhiteNoiseGeneric
{
    using Core = WhiteNoiseGenerate<float, Size>;
    using Vector = typename Core::Vector;
    using StateVector = typename MultiChannelNumber<uint32_t, Size>::Vector;

    typename Core::State m_state;

    explicit WhiteNoiseGeneric(uint32_t seed)
    {
        SetSeed(seed);
    }

    void SetSeed(uint32_t seed)
    {
        WhiteNoiseInitialize<float, Size>::Process(m_state, static_cast<size_t>(seed));
    }

    StateVector Next()
    {
        return WhiteNoiseNext<float, Size>::Process(m_state).Load();
    }

    // Uniform on [0, 1) from the top 24 bits of one draw.
    //
    Vector Uniform()
    {
        return WhiteNoiseUniform<float, Size>::Process(m_state);
    }

    Vector Generate()
    {
        return Core::Process(m_state);
    }
};

using TrioWhiteNoise = WhiteNoiseGeneric<3>;

// Voss-McCartney pink noise in [-1, 1] per channel. Seven rows of uniform
// values each redraw at half the rate of the previous one; all channels redraw
// the same rows on the same sample, drawing from WhiteNoiseGeneric.
//
template <size_t Size>
struct PinkNoiseGeneric
{
    using Vector = MultiChannelNumber<float, Size>;
    static constexpr int x_numRows = 7;
    static constexpr int x_maxKey = (1 << x_numRows) - 1;

    WhiteNoiseGeneric<Size> m_white;
    Vector m_rows[x_numRows];
    int m_key;

    explicit PinkNoiseGeneric(uint32_t seed)
        : m_white(seed)
        , m_key(0)
    {
        SetSeed(seed);
    }

    void SetSeed(uint32_t seed)
    {
        m_white.SetSeed(seed);
        m_key = 0;
        for (int i = 0; i < x_numRows; ++i)
        {
            m_rows[i] = m_white.Uniform();
        }
    }

    // The sum of seven uniforms has mean 3.5 and range [0, 7].
    //
    Vector Generate()
    {
        int lastKey = m_key;
        m_key++;
        if (m_key > x_maxKey)
        {
            m_key = 1;
        }

        int diff = lastKey ^ m_key;
        Vector sum = Vector::Splat(0);
        for (int i = 0; i < x_numRows; ++i)
        {
            if (diff & (1 << i))
            {
                m_rows[i] = m_white.Uniform();
            }

            sum += m_rows[i];
        }

        return (sum - 3.5f) / 3.5f;
    }
};

using TrioPinkNoise = PinkNoiseGeneric<3>;
