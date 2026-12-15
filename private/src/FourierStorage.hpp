#pragma once

#include "DiscreteFourierTransform.hpp"
#include <array>
#include <cassert>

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

    // A dedicated inverse workspace keeps its packed loads lane-aligned.
    //
    using InverseWorkspace [[gnu::aligned(alignof(typename Vector::Vector))]] = Workspace;
    static_assert(alignof(InverseWorkspace) >= alignof(typename Vector::Vector));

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

    // A fixed-width logical row may include lanes the caller does not own.
    // A whole-row assignment stores the caller's packed prefix.
    //
    struct PackedRow
    {
        Vector& m_values;

        Number& operator[](size_t lane) const
        {
            return m_values[lane];
        }

        template<size_t Width>
        void operator=(const std::array<Number, Width>& values) const
        {
            static_assert(Width >= Size);
            m_values = Vector(values.data());
        }
    };

    template<Vector Complex::* Part>
    struct PackedComponents
    {
        Spectrum& m_spectrum;

        PackedRow operator[](size_t index) const
        {
            return {m_spectrum.m_components[index].*Part};
        }
    };

    struct PackedSpectrumView
    {
        Spectrum& m_spectrum;
        PackedComponents<&Complex::m_real> m_real{m_spectrum};
        PackedComponents<&Complex::m_imag> m_imag{m_spectrum};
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

    // Only pass ports used by the selected operation. The caller owns the
    // buffers and keeps them live through the generated action.
    //
    struct BorrowedView
    {
        struct InputView
        {
            const Input* m_buffer;
            const Vector* m_table;
        };

        struct OutputView
        {
            Output* m_buffer;
            Vector* m_table;
        };

        InputView m_input;
        SpectrumView m_analysis;
        PackedSpectrumView m_synthesis;
        OutputView m_output;
        Workspace& m_workspace;

        BorrowedView(const Input* input, Spectrum& analysis, Spectrum& synthesis, Output* output,
            Workspace& workspace)
            : m_input{input, input ? input->m_table : nullptr}
            , m_analysis{analysis}
            , m_synthesis{synthesis}
            , m_output{output, output ? output->m_table : nullptr}
            , m_workspace(workspace)
        {
        }

        void FFT()
        {
            assert(m_input.m_buffer);
            m_analysis.m_spectrum.Transform(*m_input.m_buffer, m_workspace);
        }

        void IFFT()
        {
            assert(m_output.m_buffer);
            InverseView{{m_synthesis.m_spectrum}, *m_output.m_buffer, m_workspace}.IFFT();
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

template<typename Number, size_t Width, size_t Samples>
using FourierOwnedSamples = typename FourierStorage<Number, Width, Samples, Samples>::Input;

template<typename Number, size_t Width, size_t Samples>
using FourierOwnedSpectrum = typename FourierStorage<Number, Width, Samples, Samples>::Spectrum;

template<typename Number, size_t Width, size_t Samples>
using FourierOwnedWorkspace = typename FourierStorage<Number, Width, Samples, Samples>::Workspace;

template<typename Number, size_t Width, size_t Samples>
using FourierInverseWorkspace = typename FourierStorage<Number, Width, Samples, Samples>::InverseWorkspace;
