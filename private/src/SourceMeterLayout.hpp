#pragma once

struct SourceMeterLayout
{
    static float Divider(float groupStart, float groupEnd)
    {
        return (groupStart + groupEnd) * 0.5f;
    }
};
