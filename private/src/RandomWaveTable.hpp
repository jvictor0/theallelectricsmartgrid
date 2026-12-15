#pragma once

#include "AdaptiveWaveTableBank.hpp"
#include "MultiplicativeSpectra.hpp"
#include "FixedAllocator.hpp"
#include "VectorPhaseShaper.hpp"
#include <random>
#include <utility>

struct RandomWaveTable
{
    static std::random_device s_rd;
    static std::mt19937 s_gen;
    static std::uniform_real_distribution<float> s_uniform;

    float m_coefficients[DiscreteFourierTransform::x_maxComponents];

    bool m_coefficientsReady;

    struct Input
    {
        static constexpr size_t x_maxPrimes = 10;
        int m_primes[x_maxPrimes];
        size_t m_primeCount;

        void AddPrime(int prime)
        {
            m_primes[m_primeCount] = prime;
            ++m_primeCount;
        }

        void Clear()
        {
            m_primeCount = 3;
            m_primes[0] = 2;
            m_primes[1] = 3;
            m_primes[2] = 5;
        }

        Input()
            : m_primeCount(0)
        {
        }
    };

    RandomWaveTable()
    {
        Init();
    }

    void Init()
    {
        m_coefficientsReady = false;

        for (int i = 0; i < DiscreteFourierTransform::x_maxComponents; ++i)
        {
            m_coefficients[i] = 0;
        }
    }

    void SetCoefficientsFromMultiplicativeSpectra(MultiplicativeSpectra& ms)
    {
        for (int i = 1; i < DiscreteFourierTransform::x_maxComponents; ++i)
        {
            m_coefficients[i] = ms.GetCoefficient(i);
        }
    }

    void FuzzCoefficients()
    {
        float mu = 1.0f;
        float b = 0.1f;

        for (int i = 0; i < DiscreteFourierTransform::x_maxComponents; ++i)
        {
            float u = s_uniform(s_gen) - 0.5f;
            float fuzzFactor = mu - b * static_cast<float>((u < 0 ? 1 : -1)) * std::log1p(-2.0f * std::abs(u));
            m_coefficients[i] = m_coefficients[i] * fuzzFactor;
        }
    }

    void ThinSpectrum()
    {
        while (s_uniform(s_gen) < 0.25)
        {
            int mod = 2;
            while (s_uniform(s_gen) < 0.5)
            {
                ++mod;
            }

            bool used[mod];
            for (size_t i = 0; i < mod; ++i)
            {
                used[i] = false;
            }
     
            while (true)
            {
                int shard = s_uniform(s_gen) * mod;
                if (used[shard])
                {
                    break;
                }

                used[shard] = true;

                if (shard != 0)
                {
                    ++shard;
                }

                bool foundNonZero = false;
                for (size_t i = 2; i < DiscreteFourierTransform::x_maxComponents; ++i)
                {
                    if (i % mod != shard && m_coefficients[i] != 0)
                    {
                        foundNonZero = true;
                        break;
                    }
                }

                if (!foundNonZero)
                {
                    return;
                }

                for (size_t i = 2; i < DiscreteFourierTransform::x_maxComponents; ++i)
                {
                    if (i % mod == shard)
                    {
                        m_coefficients[i] = 0;
                    }
                }
            }
        }
    }

    int HighPass()
    {
        int highPass = 2;
        if (s_uniform(s_gen) < 0.33)
        {
            ++highPass;
            while (s_uniform(s_gen) < 0.825 && highPass < 32)
            {
                ++highPass;
            }

            float u = s_uniform(s_gen);
            float slope = (std::powf(9.0, u) - 1) / (9.0 - 1);
            for (int i = 2; i < highPass; ++i)
            {
                float factor = std::powf(slope, std::log2f(static_cast<float>(highPass) / static_cast<float>(i)));
                m_coefficients[i] *= factor;
            }
        }

        return highPass;
    }

    int Bump(int minHarmonic)
    {
        if (s_uniform(s_gen) < 0.33)
        {
            float polarity = s_uniform(s_gen) < 0.5 ? 1 : -1;
            float logPick = std::log2f(minHarmonic) + s_uniform(s_gen) * (std::log2f(64) - std::log2f(minHarmonic));
            int pick = static_cast<int>(std::round(std::powf(2.0, logPick)));
            float u = s_uniform(s_gen);
            float newVal = (std::powf(1.0 / static_cast<float>(pick), u) - 1) / (1.0 / static_cast<float>(pick) - 1);
            m_coefficients[pick] = polarity * newVal;
            int below = pick;
            while (s_uniform(s_gen) < 0.5 && minHarmonic < below)
            {
                --below;
            }

            for (int i = below; i < pick; ++i)
            {
                float blend = (i + 1 - static_cast<float>(below)) / (static_cast<float>(pick) - static_cast<float>(below) + 2);
                m_coefficients[i] = polarity * (m_coefficients[i] * blend + newVal * (1 - blend));
            }

            int above = pick;
            while (s_uniform(s_gen) < 0.5 && above < 64)
            {
                ++above;
            }

            for (int i = pick + 1; i <= above; ++i)
            {
                float blend = (static_cast<float>(above) + 1 - static_cast<float>(i)) / (static_cast<float>(above) - static_cast<float>(pick) + 2);
                m_coefficients[i] = polarity * (m_coefficients[i] * blend + newVal * (1 - blend));
            }

            return above;
        }

        return minHarmonic;
    }

    void LowPass(int minHarmonic)
    {
        float logPick = std::log2f(minHarmonic) + s_uniform(s_gen) * (std::log2f(DiscreteFourierTransform::x_maxComponents) - std::log2f(minHarmonic));
        int pick = static_cast<int>(std::round(std::powf(2.0, logPick)));
        float u = s_uniform(s_gen);
        float slope = (std::powf(9.0, u) - 1) / (9.0 - 1);
        for (int i = pick + 1; i < DiscreteFourierTransform::x_maxComponents; ++i)
        {
            float factor = std::powf(slope, std::log2f(static_cast<float>(i) / static_cast<float>(pick)));
            m_coefficients[i] *= factor;
        }
    }

    void EQ()
    {
        int highPass = HighPass();
        int bump = Bump(highPass);
        LowPass(bump);
    }

    static void GenerateMSPrime(int prime, MultiplicativeSpectra& ms)
    {
        if (prime == 2)
        {
            ms.m_coefficients[prime] = s_uniform(s_gen);
        }
        else
        {
            // If you're reading this fuck you.  There's very good reasons for these numbers.  
            //
            float a = static_cast<float>((prime - 1) * (prime - 1));
            float u = s_uniform(s_gen);
            ms.m_coefficients[prime] = (std::powf(a, u) - 1) / (a - 1);
        }
    }

    static void WriteDistortedHarmonic(int harmonic, float value, DiscreteFourierTransform& dft)
    {
        float factors[] = {-0.347, -0.166, 0.041, 0.044, 0.02, 0.008, 0.004, 0.003};
        for (int i = 0; i < 8; ++i)
        {
            if (harmonic * (i + 1) < DiscreteFourierTransform::x_maxComponents)
            {
                dft.m_components[harmonic * (i + 1)] += std::complex<float>(0, value * factors[i]);
            }
            else
            {
                break;
            }
        }
    }

    void GenerateCoefficients(Input& input)
    {
        MultiplicativeSpectra ms;
        for (size_t i = 0; i < input.m_primeCount; ++i)
        {            
            GenerateMSPrime(input.m_primes[i], ms);
        }

        SetCoefficientsFromMultiplicativeSpectra(ms);
        
        EQ();

        ThinSpectrum();
        
        m_coefficientsReady = true;
    }
};

inline std::random_device RandomWaveTable::s_rd;
inline std::mt19937 RandomWaveTable::s_gen(s_rd());
inline std::uniform_real_distribution<float> RandomWaveTable::s_uniform(0.0f, 1.0f);

struct SquiggleBoyWaveTableGenerator
{
    static constexpr size_t x_gangSize = 3;
    static constexpr size_t x_numGangs = 3;
    using Bank = AdaptiveWaveTableBank<float, x_gangSize>;

    RandomWaveTable m_randomWaveTable;
    FixedAllocator<Bank, 2 * x_numGangs + 1> m_waveTableAllocator;
    AdaptiveWaveTableBuilder<float, x_gangSize> m_builder;
    Bank* m_pending = nullptr;
    size_t m_preparedLanes = 0;
    RandomWaveTable::Input m_state;

    bool m_leftVisible[x_numGangs];
    bool m_rightVisible[x_numGangs];

    SquiggleBoyWaveTableGenerator()
    {
        for (size_t i = 0; i < x_numGangs; ++i)
        {
            m_leftVisible[i] = true;
            m_rightVisible[i] = true;
        }
    }

    void ProcessFrame()
    {
        if (IsReady())
        {
            return;
        }

        if (!m_randomWaveTable.m_coefficientsReady)
        {
            m_randomWaveTable.GenerateCoefficients(m_state);
            return;
        }

        if (!m_pending)
        {
            m_pending = m_waveTableAllocator.Allocate();
            if (!m_pending)
            {
                return;
            }

            m_builder.Reset();
            m_preparedLanes = 0;
        }

        if (m_preparedLanes < x_gangSize)
        {
            m_randomWaveTable.FuzzCoefficients();
            const size_t lane = x_gangSize - 1 - m_preparedLanes;
            for (size_t bin = 0; bin < m_builder.m_harmonics.size(); ++bin)
            {
                m_builder.m_harmonics[bin][lane] = m_randomWaveTable.m_coefficients[bin];
            }

            ++m_preparedLanes;
            return;
        }

        m_builder.BuildNext(*m_pending);
    }

    void GenerateCompletely()
    {
        assert(m_pending || m_waveTableAllocator.Available() > 0);
        while (!IsReady())
        {
            ProcessFrame();
        }
    }

    Bank* TakeBank()
    {
        assert(IsReady());
        return std::exchange(m_pending, nullptr);
    }

    template<class VCO>
    void SetLeft(VCO& vco, size_t oscillator)
    {
        if (auto* old = vco.SetLeftBank(oscillator, TakeBank()))
        {
            m_waveTableAllocator.Free(old);
        }
    }

    template<class VCO>
    void SetRight(VCO& vco, size_t oscillator)
    {
        if (auto* old = vco.SetRightBank(oscillator, TakeBank()))
        {
            m_waveTableAllocator.Free(old);
        }
    }

    bool IsReady() const
    {
        return m_pending && m_builder.IsReady();
    }

    void Clear()
    {
        if (auto* pending = std::exchange(m_pending, nullptr))
        {
            m_waveTableAllocator.Free(pending);
        }

        m_randomWaveTable.Init();
        m_state.Clear();
    }

    void AddPrime(int prime)
    {
        m_state.AddPrime(prime);
    }
};
