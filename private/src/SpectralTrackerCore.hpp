#pragma once

#include "DiscreteFourierTransform.hpp"
#include "SpectralMatcher32.hpp"

#include <array>
#include <tuple>

template<typename GeneratedModel>
struct SpectralTrackerCore
{
    using MonoDFT = DiscreteFourierTransformGeneric<float, 1, 12>;
    using Window = MonoDFT::Table;
    using GeneratedExtraction = decltype(GeneratedModel::m_extraction);
    using Atom = typename decltype(GeneratedModel::m_atoms.m_entries)::value_type;
    static constexpr size_t x_tableSize = MonoDFT::x_tableSize;
    static constexpr size_t x_maxComponents = MonoDFT::x_maxComponents;
    static constexpr size_t x_H = x_tableSize / 4;
    static constexpr size_t x_maxAtoms = std::tuple_size_v<decltype(SpectralMatcher32::State::m_atoms)>;

    template<bool Imaginary>
    struct HannComponent
    {
        float operator[](size_t index) const
        {
            const auto& value = Math4096::s_instance.m_hannKernel[index];
            return Imaginary ? value.imag() : value.real();
        }
    };

    struct HannView
    {
        HannComponent<false> m_real;
        HannComponent<true> m_imag;
    };

    template<MonoDFT::Vector MonoDFT::ComplexVector::* Part>
    struct MonoSpectrumComponent
    {
        MonoDFT& m_dft;

        float& operator[](size_t bin) const
        {
            return (m_dft.m_components[bin].*Part)[0];
        }
    };

    struct MonoSpectrumView
    {
        MonoSpectrumComponent<&MonoDFT::ComplexVector::m_real> m_real;
        MonoSpectrumComponent<&MonoDFT::ComplexVector::m_imag> m_imag;

        explicit MonoSpectrumView(MonoDFT& dft)
            : m_real{dft}
            , m_imag{dft}
        {
        }
    };

    struct AnalysisTransform
    {
        Window& m_input;
        MonoSpectrumView m_analysis;
        MonoDFT& m_dft;
        MonoDFT::ComplexVector (&m_workspace)[MonoDFT::x_tableSize];

        void FFT()
        {
            m_dft.Transform(m_input, m_workspace);
        }
    };

    struct ExtractionView
    {
        AnalysisTransform m_transform;
        HannView m_hann;
        decltype(GeneratedExtraction::m_peaks)& m_peaks;
        size_t& m_count;
    };

    struct TrackerView
    {
        ExtractionView m_extraction;
        SpectralMatcher32::State& m_matcher;
        decltype(GeneratedModel::m_atoms)& m_atoms;
        size_t& m_count;
        decltype(GeneratedModel::m_claimed)& m_claimed;
    };

    TrackerView BorrowTracker()
    {
        return {{{m_window, MonoSpectrumView(m_analysis), m_analysis, m_workspace}, {}, m_peaks, m_peakCount},
            m_matcher,
            m_atoms, m_count, m_claimed};
    }

    Window m_window;
    MonoDFT m_analysis;
    MonoDFT::ComplexVector m_workspace[MonoDFT::x_tableSize];
    decltype(GeneratedExtraction::m_peaks) m_peaks;
    size_t m_peakCount = 0;
    SpectralMatcher32::State m_matcher;
    decltype(GeneratedModel::m_atoms) m_atoms;
    size_t m_count = 0;
    decltype(GeneratedModel::m_claimed) m_claimed;
};

struct SpectralCaptureStorage
{
    struct Clock
    {
        size_t m_hostIndex = 0;
        size_t m_subSample = 0;
    };

    struct Capture
    {
        Clock m_clock;
        std::array<float, 4096> m_history{};
    };

    struct HannWindow
    {
        float operator[](size_t index) const
        {
            return Math4096::Hann(index);
        }
    };
};
