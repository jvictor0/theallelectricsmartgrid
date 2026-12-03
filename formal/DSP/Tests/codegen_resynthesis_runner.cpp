#include "Resynthesis.hpp"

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

template<size_t Size>
void Run()
{
    using Synth = ResynthesizerGeneric<float, Size>;
    using DFT = typename Synth::DFT;
    auto synth = std::make_unique<Synth>(0);
    auto previous = std::make_unique<typename Synth::Buffer>();
    auto current = std::make_unique<typename Synth::Buffer>();
    auto output = std::make_unique<typename Synth::SynthesisFrame>();
    auto previousDft = std::make_unique<DFT>();
    auto currentDft = std::make_unique<DFT>();
    std::array<ResynthesizerInput, Size> input;
    for (size_t lane = 0; lane < Size; ++lane)
    {
        input[lane].m_shift[0] = lane % 3 == 0 ? Q(1, 1) : lane % 3 == 1 ? Q(3, 2) : Q(1, 2);
        input[lane].m_unisonDetune = 1.0625f;
        input[lane].m_slewUp = lane % 2 == 0 ? 0.5f : 0.0625f;
    }

    for (size_t grain = 1; grain < 6; ++grain)
    {
        // Exercise both fade endpoints and resume unison after a silent grain.
        //
        for (auto& controls : input)
        {
            controls.m_fade[0] = grain == 2 ? 0.0f : grain == 3 ? 1.0f : 0.75f;
            controls.m_unisonGain = grain == 2 ? 0.0f : 0.5f;
        }

        FillSpectrum<DFT, Size>(*previousDft, grain == 4 ? 1 : grain - 1);
        FillSpectrum<DFT, Size>(*currentDft, grain);
        previousDft->InverseTransform(*previous, Synth::x_maxComponents, synth->m_workspace);
        currentDft->InverseTransform(*current, Synth::x_maxComponents, synth->m_workspace);

        // Record the forward FFT inputs to the independent Lean spectral model.
        //
        previousDft->Transform(*previous, synth->m_workspace);
        currentDft->Transform(*current, synth->m_workspace);
        for (size_t lane = 0; lane < Size; ++lane)
        {
            std::cout << "input " << Size << ' ' << grain << ' ' << lane;
            PrintSpectrum(*previousDft, lane, Synth::x_maxComponents);
            PrintSpectrum(*currentDft, lane, Synth::x_maxComponents);
            std::cout << '\n';
        }

        synth->Process(*previous, *current, *output, input.data());
        for (size_t lane = 0; lane < Size; ++lane)
        {
            const size_t center = 32 + 8 * lane;
            const auto& tracker = synth->m_pvdr[lane];
            assert(tracker.m_size == Synth::x_maxComponents - 1);
            for (size_t slot = 0; slot < tracker.m_size; ++slot)
            {
                const auto& link = tracker.m_results[slot];
                assert(tracker.m_resultIndices[link.m_bin] == slot);
                assert(tracker.m_resultIndices[link.m_parent] <= slot);
            }

            std::cout << "result " << Size << ' ' << grain << ' ' << lane << ' ' << synth->m_phaseRandom[lane].m_seed << ' '
                      << static_cast<unsigned>(tracker.m_gate[center]) << ' '
                      << AsBits<uint32_t>(synth->SynthesisMagnitudes()[center][lane]);
            for (const auto& oscillator : synth->m_oscillators)
            {
                std::cout << ' ' << AsBits<uint64_t>(oscillator.m_synthesisPhase[center][lane]);
            }

            PrintSpectrum(synth->m_synthDft, lane, 128);
            for (size_t sample = 0; sample < Synth::x_synthesisFrameSize; sample += 1024)
            {
                std::cout << ' ' << AsBits<uint32_t>(output->m_table[sample][lane]);
            }

            std::cout << '\n';
        }
    }
}

int main()
{
    Run<1>();
    Run<3>();
    Run<4>();
}
