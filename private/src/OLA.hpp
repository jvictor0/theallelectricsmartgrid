#pragma once

#include "BasicWaveTable.hpp"
#include "OverlapAddClear.hpp"
#include "OverlapAddClearDelayed.hpp"
#include "OverlapAddClearDelayedSmall.hpp"
#include "OverlapAddClearSmall.hpp"
#include "OverlapAddRead.hpp"
#include "OverlapAddReadPhase.hpp"
#include "OverlapAddReadPhaseSmall.hpp"
#include "OverlapAddReadSmall.hpp"
#include "OverlapAddWrite.hpp"
#include "OverlapAddWriteDelayed.hpp"
#include "OverlapAddWriteDelayedSmall.hpp"
#include "OverlapAddWriteSmall.hpp"

#include "OverlapAddClearHost.hpp"
#include "OverlapAddClearDelayedHost.hpp"
#include "OverlapAddReadHost.hpp"
#include "OverlapAddReadPhaseHost.hpp"
#include "OverlapAddWriteHost.hpp"
#include "OverlapAddWriteDelayedHost.hpp"

#include <cassert>
#include <cmath>

template<template<typename, size_t> typename Reader, template<typename, size_t> typename Writer,
    template<typename, size_t> typename Clearer>
struct OLAKernels
{
    template<typename Number, size_t Size>
    using Read = Reader<Number, Size>;

    template<typename Number, size_t Size>
    using Write = Writer<Number, Size>;

    template<typename Number, size_t Size>
    using Clear = Clearer<Number, Size>;
};

template<size_t FrameSize, size_t Latency>
struct OLALayout;

template<>
struct OLALayout<16384, 0> : OLAKernels<OverlapAddRead, OverlapAddWrite, OverlapAddClear>
{
};

template<>
struct OLALayout<16384, 4096> : OLAKernels<OverlapAddReadPhase, OverlapAddWriteDelayed, OverlapAddClearDelayed>
{
};

template<>
struct OLALayout<4096, 0> : OLAKernels<OverlapAddReadHost, OverlapAddWriteHost, OverlapAddClearHost>
{
};

template<>
struct OLALayout<4096, 1024> : OLAKernels<OverlapAddReadPhaseHost, OverlapAddWriteDelayedHost, OverlapAddClearDelayedHost>
{
};

template<>
struct OLALayout<16, 0> : OLAKernels<OverlapAddReadSmall, OverlapAddWriteSmall, OverlapAddClearSmall>
{
};

template<>
struct OLALayout<32, 8> : OLAKernels<OverlapAddReadPhaseSmall, OverlapAddWriteDelayedSmall, OverlapAddClearDelayedSmall>
{
};

// Native storage for generated overlap-add. Windowing and normalization belong
// to the caller. The small layouts exercise the same Lean code in unit tests.
//
template<typename Number, size_t Size, size_t Bits, size_t Latency = 0>
struct OLAGeneric
{
    using Frame = BasicWaveTableGeneric<Number, Size, Bits>;
    using Vector = MultiChannelNumber<Number, Size>;
    static constexpr size_t x_frameSize = Frame::x_tableSize;
    static constexpr size_t x_latency = Latency;
    static constexpr size_t x_bufferSize = x_frameSize + 2 * x_latency;
    static constexpr size_t x_interpolationMargin = 2;
    static constexpr Number x_maxPhaseModulation = x_latency > x_interpolationMargin
        ? static_cast<Number>(x_latency - x_interpolationMargin) : Number(0);

    using Layout = OLALayout<x_frameSize, x_latency>;
    using Reader = typename Layout::template Read<Number, Size>;
    using Writer = typename Layout::template Write<Number, Size>;
    using Clear = typename Layout::template Clear<Number, Size>;

    size_t m_index = 0;
    Vector m_buffer[x_bufferSize]{};

    void ClearChannel(size_t channel)
    {
        assert(channel < Size);
        Clear::Process(*this, typename Clear::Input{channel});
    }

    Vector Process()
    {
        if constexpr (x_latency > 0)
        {
            return Process(Vector::Splat(0));
        }
        else
        {
            return Reader::Process(*this);
        }
    }

    static void ValidatePhaseModulation(const Vector& phaseModulation)
    {
        static_assert(x_latency >= x_interpolationMargin);
        for (size_t channel = 0; channel < Size; ++channel)
        {
            assert(std::isfinite(phaseModulation[channel]));
            assert(std::abs(phaseModulation[channel]) <= x_maxPhaseModulation);
        }

    }

    Vector Process(const Vector& phaseModulation)
    {
        ValidatePhaseModulation(phaseModulation);
        return Reader::Process(*this, typename Reader::Input{phaseModulation});
    }

    void Write(const Frame& frame)
    {
        Writer::Process(*this, frame);
    }
};
