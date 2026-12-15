#include "QuadDelayFrameFixture.hpp"

#include <array>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <memory>

template<typename Bits, typename Number>
Bits AsBits(Number value)
{
    static_assert(sizeof(Bits) == sizeof(Number));
    Bits bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

template<typename DFT, size_t Size>
void FillSpectrum(DFT& dft, size_t frame)
{
    dft.Init();
    for (size_t lane = 0; lane < Size; ++lane)
    {
        const size_t center = 32 + 8 * lane;
        for (size_t bin = center - 1; bin <= center + 9; ++bin)
        {
            float amplitude = 0.0f;
            if (frame != 3)
            {
                if (bin == center)
                {
                    amplitude = 0.5f;
                }
                else if (bin + 1 == center)
                {
                    amplitude = 0.25f;
                }
                else if (bin == center + 1)
                {
                    amplitude = 0.125f;
                }
                else if (bin == center + 8)
                {
                    amplitude = 0.0625f;
                }
                else if (bin == center + 9)
                {
                    amplitude = 0.03125f;
                }
            }

            amplitude *= frame % 2 == 0 ? 1.0f : 0.75f;
            auto& value = dft.m_components[bin];
            if ((frame + bin) % 2 == 0)
            {
                value.m_real[lane] = amplitude;
            }
            else
            {
                value.m_imag[lane] = amplitude;
            }
        }
    }
}

template<typename DFT>
void PrintSpectrum(const DFT& dft, size_t lane, size_t count)
{
    for (size_t bin = 0; bin < count; ++bin)
    {
        std::cout << ' ' << AsBits<uint32_t>(dft.m_components[bin].m_real[lane])
                  << ' ' << AsBits<uint32_t>(dft.m_components[bin].m_imag[lane]);
    }
}

template<size_t Rate>
void Run()
{
    constexpr size_t Size = 4;
    using Fixture = QuadDelayFrameFixture<Rate>;
    using DFT = typename Fixture::Spectrum;
    auto fixture = std::make_unique<Fixture>(0);
    auto& state = fixture->m_state;
    auto& transform = state.m_transform;
    auto previousDft = std::make_unique<DFT>();
    auto currentDft = std::make_unique<DFT>();
    for (size_t grain = 1; grain <= 8; ++grain)
    {
        for (size_t lane = 0; lane < Size; ++lane)
        {
            fixture->m_input.m_present[lane] = grain != 7 && (grain != 6 || lane % 2 == 0);
            const auto ratio = lane % 3 == 0 ? std::tuple{1, 1} : lane % 3 == 1 ? std::tuple{3, 2} : std::tuple{1, 2};
            fixture->m_input.m_controls[lane] = {ratio, grain == 2 ? 0.0f : grain == 3 ? 1.0f : 0.75f,
                grain == 2 ? 0.0f : 0.5f, 1.0625f, lane % 2 == 0 ? 0.5f : 0.0625f};
        }

        FillSpectrum<DFT, Size>(*previousDft, grain == 4 ? 1 : grain - 1);
        FillSpectrum<DFT, Size>(*currentDft, grain);
        for (size_t lane = 0; lane < Size; ++lane)
        {
            if (!fixture->m_input.m_present[lane])
            {
                for (size_t bin = 0; bin < DFT::x_maxComponents; ++bin)
                {
                    previousDft->m_components[bin].m_real[lane] = 0;
                    previousDft->m_components[bin].m_imag[lane] = 0;
                    currentDft->m_components[bin].m_real[lane] = 0;
                    currentDft->m_components[bin].m_imag[lane] = 0;
                }
            }
        }

        previousDft->InverseTransform(transform.m_previous, DFT::x_maxComponents, transform.m_workspace);
        currentDft->InverseTransform(transform.m_current, DFT::x_maxComponents, transform.m_workspace);

        // Record the forward FFT inputs to the independent Lean spectral model.
        //
        previousDft->Transform(transform.m_previous, transform.m_workspace);
        currentDft->Transform(transform.m_current, transform.m_workspace);
        for (size_t lane = 0; lane < Size; ++lane)
        {
            std::cout << "input " << Rate << ' ' << grain << ' ' << lane;
            PrintSpectrum(*previousDft, lane, DFT::x_maxComponents);
            PrintSpectrum(*currentDft, lane, DFT::x_maxComponents);
            std::cout << '\n';
        }

        const bool rendered = fixture->Process();
        assert(rendered == (grain != 7));
        for (size_t lane = 0; lane < Size; ++lane)
        {
            const size_t center = 32 + 8 * lane;
            const auto& [gates, visits, indices, count] = state.m_graph[lane];
            if (!rendered)
            {
                assert(count == 0 && gates[center] == 0 && state.m_synthesisMagnitude[center][lane] == 0);
                continue;
            }

            assert(count == DFT::x_maxComponents - 1);
            for (size_t slot = 0; slot < count; ++slot)
            {
                const auto& [bin, parent, phase, changed] = visits[slot];
                assert(indices[bin] == slot && indices[parent] <= slot);
            }

            std::cout << "result " << Rate << ' ' << grain << ' ' << lane << ' ' << state.m_rng[lane] << ' '
                      << static_cast<unsigned>(gates[center]) << ' '
                      << AsBits<uint32_t>(state.m_synthesisMagnitude[center][lane]);
            for (const auto& phases : state.m_oscillatorPhase)
            {
                std::cout << ' ' << AsBits<uint64_t>(phases[center][lane]);
            }

            PrintSpectrum(transform.m_synthesis, lane, 128);
            for (size_t sample = 0; sample < 4096 * Rate; sample += 256 * Rate)
            {
                std::cout << ' ' << AsBits<uint32_t>(transform.m_output.m_table[sample][lane]);
            }

            std::cout << '\n';
        }
    }
}

int main()
{
    Run<1>();
    Run<4>();
}
