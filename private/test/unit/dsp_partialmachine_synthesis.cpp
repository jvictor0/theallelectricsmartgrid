#include "../support/SpectralModelFixture.hpp"
#include "doctest.h"

#include "../support/GlobalEnv.hpp"
#include "PartialMachine.hpp"

namespace
{

PartialMachine::SynthesisContext::Input SynthesisInput(float ratio)
{
    using Parameter = PartialMachine::Parameter;
    PartialMachine::SynthesisContext::Input input;
    input.m_bwBaseFrequency = Parameter(1.0f / 4096.0f);
    input.m_bwWidth = Parameter(4096.0f);
    input.m_volume = Parameter(1.0f);
    input.m_bassCutoff = Parameter(0.5f);
    input.m_pitchShiftDepth = Parameter(ratio);
    input.m_pitchShift = Parameter(1.0f);
    return input;
}

SpectralModelFixture::MonoDFT RenderAtom(int sourceBin, float ratio, float unison = 0.0f)
{
    SpectralModelFixture core;
    core.m_model.m_count = 1;
    std::get<5>(core.m_model.m_atoms.m_entries[0]) = static_cast<float>(sourceBin) / 4096.0f;
    std::get<6>(core.m_model.m_atoms.m_entries[0]) = 0.1f;
    SpectralModelFixture::Input input;
    input.m_synthesisContextInput = SynthesisInput(ratio);
    input.m_synthesisContextInput.m_unison = PartialMachine::Parameter(unison);
    OLAGeneric<float, 4, PartialMachine::x_synthesisBits> ola;
    OLAGeneric<float, 4, PartialMachine::x_synthesisBits>::Frame frame;
    SpectralModelFixture::Window buffer;

    // Synthesis runs at the engine rate; every x_oversample-th output sample is
    // the host-rate signal the analysis spectrum measures.
    //
    const size_t oversample = PartialMachine::x_oversample;
    const size_t hop = PartialMachine::x_H * oversample;
    const size_t start = 12288 * oversample;
    for (size_t sample = 0; sample < 16384 * oversample; ++sample)
    {
        if (sample % hop == 0)
        {
            core.Render(SpectralModelFixture::GetSynthesisInput(input));
            core.m_synthesis.InverseTransform(frame, SpectralModelFixture::QuadDFT::x_maxComponents);
            ola.Write(frame);
        }

        float output = ola.Process()[0];
        if (sample >= start && (sample - start) % oversample == 0)
        {
            buffer.m_table[(sample - start) / oversample] = output;
        }
    }

    SpectralModelFixture::MonoDFT spectrum;
    spectrum.Transform(buffer);
    return spectrum;
}

}

DOCTEST_TEST_CASE("PartialMachine shifted partials preserve pitch and magnitude across overlap-add frames")
{
    GlobalEnv::ResetPerTest();
    struct Case
    {
        int m_sourceBin;
        float m_ratio;
        int m_targetBin;
    };

    const Case cases[] = {{17, 2.0f, 34}, {18, 2.0f, 36}, {18, 0.5f, 9}, {18, 1.5f, 27}};
    for (const auto& example : cases)
    {
        DOCTEST_CAPTURE(example.m_sourceBin);
        DOCTEST_CAPTURE(example.m_ratio);
        auto spectrum = RenderAtom(example.m_sourceBin, example.m_ratio);
        float targetMagnitude = std::abs(spectrum.m_components[example.m_targetBin][0]);
        DOCTEST_CHECK(targetMagnitude > 0.07f);
        DOCTEST_CHECK(targetMagnitude < 0.08f);
        for (size_t bin = 1; bin < SpectralModelFixture::MonoDFT::x_maxComponents; ++bin)
        {
            if (bin != static_cast<size_t>(example.m_targetBin))
            {
                DOCTEST_REQUIRE(std::abs(spectrum.m_components[bin][0]) < 1e-4f);
            }
        }
    }
}

DOCTEST_TEST_CASE("PartialMachine shifted unison keeps its center and detuned upper voices audible")
{
    GlobalEnv::ResetPerTest();
    auto spectrum = RenderAtom(225, 2.0f, 1.0f);
    float centerMagnitude = std::abs(spectrum.m_components[450][0]);
    float upperMagnitude = std::abs(spectrum.m_components[477][0]);
    DOCTEST_CHECK(centerMagnitude > 0.032f);
    DOCTEST_CHECK(centerMagnitude < 0.035f);
    DOCTEST_CHECK(upperMagnitude > 0.065f);
    DOCTEST_CHECK(upperMagnitude < 0.069f);
}

DOCTEST_TEST_CASE("PartialMachine pitch ratio scales emitted phase while the accumulator stays unshifted")
{
    SpectralModelFixture core;
    core.m_model.m_count = 1;
    auto& atom = core.m_model.m_atoms.m_entries[0];
    std::get<5>(atom) = 18.0f / 4096.0f;
    std::get<6>(atom) = 0.1f;
    std::get<7>(atom) = 0.125;
    const float ratios[] = {1.0f, 2.0f, 0.5f, 1.0f};
    const int bins[] = {18, 36, 9, 18};
    const double phases[] = {0.125, 0.25, -0.4375, -0.375};
    const double accumulatedPhases[] = {4.625, 9.125, 13.625, 18.125};
    for (size_t frame = 0; frame < 4; ++frame)
    {
        SpectralModelFixture::Input input;
        input.m_synthesisContextInput = SynthesisInput(ratios[frame]);
        core.Render(SpectralModelFixture::GetSynthesisInput(input));
        DOCTEST_CHECK(std::get<7>(atom) == doctest::Approx(accumulatedPhases[frame]));
        auto component = core.m_synthesis.m_components[bins[frame]][0];
        DOCTEST_REQUIRE(std::abs(component) > 0.01f);
        auto unit = component / std::abs(component);
        DOCTEST_CHECK(unit.real() == doctest::Approx(std::cos(2.0 * M_PI * phases[frame])).epsilon(1e-4));
        DOCTEST_CHECK(unit.imag() == doctest::Approx(std::sin(2.0 * M_PI * phases[frame])).epsilon(1e-4));
    }
}
