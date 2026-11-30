#pragma once

#include <cstddef>

#include "Color.hpp"

template<size_t NumScenes>
struct StateSaverTemp;

struct MachinePadConfig
{
    void RegisterConfig(StateSaverTemp<1>&, size_t)
    {
    }

    void HandlePress(int, int)
    {
    }

    SmartGrid::Color GetColor(int, int) const
    {
        return SmartGrid::Color::Off;
    }
};
