#pragma once

#include <cmath>
#include <complex>

// Independent digital transfer oracle for the SVF's natural-frequency tuning.
// Uses the bilinear polynomial in z^-1, not the generated power expression.
//
namespace TestSVF
{
struct Response
{
    std::complex<double> m_low;
    std::complex<double> m_band;
    std::complex<double> m_high;
};

inline Response Transfer(double g, double k, double frequency)
{
    const auto z = std::polar(1.0, -2 * std::acos(-1.0) * frequency);
    const auto a = 1.0 - z;
    const auto b = g * (1.0 + z);
    const auto denominator = a * a + k * a * b + b * b;
    return {b * b / denominator, a * b / denominator, a * a / denominator};
}

// Solve (I - z^-1 A) s = z^-1 B directly for the two integrator memories.
//
inline Response InstalledTransfer(double k, double a1, double a2, double a3, double frequency)
{
    const auto z = std::polar(1.0, -2 * std::acos(-1.0) * frequency);
    const auto m00 = 1.0 - z * (2 * a1 - 1);
    const auto m01 = z * (2 * a2);
    const auto m10 = -m01;
    const auto m11 = 1.0 - z * (1 - 2 * a3);
    const auto determinant = m00 * m11 - m01 * m10;
    const auto ic1 = z * (m11 * (2 * a2) - m01 * (2 * a3)) / determinant;
    const auto ic2 = z * (m00 * (2 * a3) - m10 * (2 * a2)) / determinant;
    const auto band = a1 * ic1 + a2 * (1.0 - ic2);
    const auto low = a2 * ic1 + (1 - a3) * ic2 + a3;
    return {low, band, 1.0 - k * band - low};
}

inline double LowPassFrequencyResponse(double g, double k, double frequency)
{
    return std::abs(Transfer(g, k, frequency).m_low);
}

inline double HighPassFrequencyResponse(double g, double k, double frequency)
{
    return std::abs(Transfer(g, k, frequency).m_high);
}

inline double BandPassFrequencyResponse(double g, double k, double frequency)
{
    return std::abs(Transfer(g, k, frequency).m_band);
}
}
