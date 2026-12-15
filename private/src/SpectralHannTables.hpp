#pragma once

#include "Math.hpp"

struct SpectralHannTables
{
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

    struct HannWindow
    {
        float operator[](size_t index) const
        {
            return Math4096::Hann(index);
        }
    };
};
