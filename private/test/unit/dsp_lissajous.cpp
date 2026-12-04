#include "doctest.h"

#include <cmath>

#include "Filter.hpp"
#include "Lissajous.hpp"
#include "Math.hpp"
#include "PartialMachine.hpp"
#include "PhaseUtils.hpp"
#include "Saturator.hpp"
#include "VoicePan.hpp"
#include "VoicePanSnapshot.hpp"

namespace
{

float SaturateAxis(float radius, float value)
{
    TanhSaturator<false> saturator(radius);
    return saturator.Process(value);
}

std::pair<float, float> Compute(const LissajousLFOInternal::Input& input, float t)
{
    LissajousLFOInternal::Vector x;
    LissajousLFOInternal::Vector y;
    input.Compute(t, x, y);
    return std::make_pair(x, y);
}

}

DOCTEST_TEST_CASE("Lissajous radius is zeroed exp from 0 to 5 with 1 at center")
{
    LissajousLFOInternal::Input input;
    DOCTEST_CHECK(input.m_radius.m_expParam == doctest::Approx(1.0f).epsilon(1e-5));

    input.m_radius.Update(0.0f);
    DOCTEST_CHECK(input.m_radius.m_expParam == doctest::Approx(0.0f).epsilon(1e-5));

    input.m_radius.Update(1.0f);
    DOCTEST_CHECK(input.m_radius.m_expParam == doctest::Approx(5.0f).epsilon(1e-5));
}

DOCTEST_TEST_CASE("Lissajous radius 1 traces an unnormalized tanh circle")
{
    LissajousLFOInternal::Input input;
    std::pair<float, float> xy = Compute(input, 0.0f);
    DOCTEST_CHECK(xy.first == doctest::Approx(SaturateAxis(1.0f, 1.0f)).epsilon(1e-5));
    DOCTEST_CHECK(xy.second == doctest::Approx(0.0f).epsilon(1e-5));
}

DOCTEST_TEST_CASE("Lissajous radius 0 collapses to the center")
{
    LissajousLFOInternal::Input input;
    input.m_radius.Update(0.0f);
    input.m_centerX = 0.5f;
    input.m_centerY = -0.5f;
    std::pair<float, float> xy = Compute(input, 0.3f);
    DOCTEST_CHECK(xy.first == doctest::Approx(SaturateAxis(1.0f, 0.5f)).epsilon(1e-5));
    DOCTEST_CHECK(xy.second == doctest::Approx(SaturateAxis(1.0f, -0.5f)).epsilon(1e-5));
}

DOCTEST_TEST_CASE("Lissajous high radius squishes the circle toward a square")
{
    LissajousLFOInternal::Input input;
    std::pair<float, float> circleXY = Compute(input, 0.125f);

    input.m_radius.Update(1.0f);
    std::pair<float, float> squareXY = Compute(input, 0.125f);

    DOCTEST_CHECK(circleXY.first == doctest::Approx(SaturateAxis(1.0f, Math4096::Sin2pi(0.375f))).epsilon(1e-5));
    DOCTEST_CHECK(circleXY.second == doctest::Approx(SaturateAxis(1.0f, Math4096::Sin2pi(0.125f))).epsilon(1e-5));
    DOCTEST_CHECK(squareXY.first == doctest::Approx(SaturateAxis(5.0f, Math4096::Sin2pi(0.375f))).epsilon(1e-5));
    DOCTEST_CHECK(squareXY.second == doctest::Approx(SaturateAxis(5.0f, Math4096::Sin2pi(0.125f))).epsilon(1e-5));
    DOCTEST_CHECK(std::fabs(squareXY.first) > std::fabs(circleXY.first));
    DOCTEST_CHECK(std::fabs(squareXY.second) > std::fabs(circleXY.second));
}

DOCTEST_TEST_CASE("Lissajous trio wraps full and partial cycles per lane")
{
    using Vector = TrioLissajousLFO::Vector;
    TrioLissajousLFO lfo;
    TrioLissajousLFO::Input input;
    input.m_multY = Vector(1.0f, 2.0f, 2.5f);
    input.m_phaseShift = Vector(0.0f, -0.125f, 0.0f);
    lfo.Process(Vector(0.101f, 0.75f, 0.875f), input);

    const auto radius = input.m_radius.m_expParam;
    const auto x = radius * Math4096::Sin2pi(Vector(0.101f + 0.25f, 0.875f, 0.125f));
    const auto y = radius * Vector(1.0f, 1.0f, 0.5f) * Math4096::Sin2pi(Vector(0.101f, 0.25f, 0.375f));
    const auto expectedX = TanhSaturatorGeneric<float, 3, false>::Tanh(x);
    const auto expectedY = TanhSaturatorGeneric<float, 3, false>::Tanh(y);
    for (size_t lane = 0; lane < 3; ++lane)
    {
        DOCTEST_CAPTURE(lane);
        DOCTEST_CHECK(lfo.m_outputX[lane] == expectedX[lane]);
        DOCTEST_CHECK(lfo.m_outputY[lane] == expectedY[lane]);
    }

    using Pan = VoicePan<float, 3>;
    using Capture = VoicePanSnapshot<float, 3>;
    const auto phase = Vector(0.101f, 0.75f, 0.875f);
    const auto controls = input.Controls();
    Pan::State state{};
    Pan::Process(state, Pan::Input{{controls.m_multX, controls.m_multY, controls.m_centerX,
        controls.m_centerY, controls.m_phaseShift, controls.m_radius, controls.m_maxRadius}, phase});
    const auto position = Capture::Process(state);
    DOCTEST_CHECK(position.m_x == expectedX * 0.5f + 0.5f);
    DOCTEST_CHECK(position.m_y == expectedY * 0.5f + 0.5f);
    DOCTEST_CHECK(position.m_x == state.m_position.m_x);
    DOCTEST_CHECK(position.m_y == state.m_position.m_y);
}

DOCTEST_TEST_CASE("Lissajous clock preserves small increments and wrap overshoot")
{
    PhaseUtils::SimpleOsc clock;
    const float increment = 0x1p-27f;
    clock.m_phaseDelta.m_expParam = increment;

    clock.m_phase = 0.75;
    clock.Process();
    DOCTEST_CHECK(clock.m_phase == 0.75 + increment);

    clock.m_phase = 1.0 - increment;
    clock.Process();
    DOCTEST_CHECK(clock.m_phase == 0.0);

    clock.m_phase = 1.0 - increment * 0.5;
    clock.Process();
    DOCTEST_CHECK(clock.m_phase == increment * 0.5);
}

DOCTEST_TEST_CASE("PartialMachine pan uses the same unnormalized tanh")
{
    std::pair<float, float> center = PartialMachine::SynthesisContext::GetPanCoordinates(0.0f, 0.0f);
    DOCTEST_CHECK(center.first == doctest::Approx(0.5f).epsilon(1e-5));
    DOCTEST_CHECK(center.second == doctest::Approx(0.5f).epsilon(1e-5));

    std::pair<float, float> circle = PartialMachine::SynthesisContext::GetPanCoordinates(0.0f, 1.0f);
    DOCTEST_CHECK(circle.first == doctest::Approx(0.5f + 0.5f * SaturateAxis(2.0f, 1.0f)).epsilon(1e-5));
    DOCTEST_CHECK(circle.second == doctest::Approx(0.5f).epsilon(1e-5));

    QuadFloat distribution = PartialMachine::SynthesisContext::Pan(0.0f, 1.0f);
    DOCTEST_CHECK(distribution[0] == doctest::Approx(QuadFloat::Pan(circle.first, circle.second, 1.0f)[0]).epsilon(1e-5));
    DOCTEST_CHECK(distribution[1] == doctest::Approx(QuadFloat::Pan(circle.first, circle.second, 1.0f)[1]).epsilon(1e-5));
}
