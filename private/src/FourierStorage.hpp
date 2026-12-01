#pragma once

#include "DiscreteFourierTransform.hpp"

// The caller owns all buffers and the shared transform workspace.
//
template<typename Number, size_t Size, size_t InputSamples, size_t OutputSamples>
struct FourierStorage
{
    static_assert(InputSamples >= 2 && (InputSamples & (InputSamples - 1)) == 0);
    static_assert(OutputSamples >= InputSamples && (OutputSamples & (OutputSamples - 1)) == 0);

    static constexpr size_t x_inputBits = __builtin_ctzll(InputSamples);
    static constexpr size_t x_outputBits = __builtin_ctzll(OutputSamples);
    using Input = BasicWaveTableGeneric<Number, Size, x_inputBits>;
    using Spectrum = DiscreteFourierTransformGeneric<Number, Size, x_inputBits>;
    using Output = BasicWaveTableGeneric<Number, Size, x_outputBits>;
    using Workspace = typename Spectrum::ComplexVector[Output::x_tableSize];
    using Vector = typename Spectrum::Vector;
    using Complex = typename Spectrum::ComplexVector;

    template<Vector Complex::* Part>
    struct ComponentView
    {
        Spectrum& m_spectrum;

        Vector& operator[](size_t index) const
        {
            return m_spectrum.m_components[index].*Part;
        }
    };

    struct SpectrumView
    {
        Spectrum& m_spectrum;
        ComponentView<&Complex::m_real> m_real{m_spectrum};
        ComponentView<&Complex::m_imag> m_imag{m_spectrum};
    };

    struct InverseView
    {
        SpectrumView m_synthesis;
        Output& m_output;
        Workspace& m_workspace;

        void IFFT()
        {
            m_synthesis.m_spectrum.InverseTransform(m_output, Spectrum::x_maxComponents - 1, m_workspace);
        }
    };

    const Input& m_input;
    SpectrumView m_analysis;
    SpectrumView m_synthesis;
    Output& m_output;
    Workspace& m_workspace;

    void FFT()
    {
        m_analysis.m_spectrum.Transform(m_input, m_workspace);
    }

    void IFFT()
    {
        InverseView{m_synthesis, m_output, m_workspace}.IFFT();
    }
};
