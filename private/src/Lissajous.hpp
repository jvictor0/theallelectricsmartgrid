#pragma once
#include "LissajousFigureGeneric.hpp"
#include "MultiChannelNumber.hpp"
#include "PhaseUtils.hpp"

template <size_t Size>
struct LissajousLFOGeneric
{
    using Vector = MultiChannelNumber<float, Size>;
    using Figure = LissajousFigureGeneric<float, Size>;

    struct Input
    {
        static constexpr float x_maxRadius = 5.0f;
        static constexpr float x_centerRadius = 1.0f;

        Vector m_multX;
        Vector m_multY;

        Vector m_centerX;
        Vector m_centerY;

        Vector m_phaseShift;

        PhaseUtils::ZeroedExpParamGeneric<float, Size> m_radius;

        Input()
            : m_multX(Vector::Splat(1))
            , m_multY(Vector::Splat(1))
            , m_centerX(Vector::Splat(0))
            , m_centerY(Vector::Splat(0))
            , m_phaseShift(Vector::Splat(0))
        {
            m_radius.SetMax(x_maxRadius);
            m_radius.SetBaseByCenter(x_centerRadius / x_maxRadius);
            m_radius.Update(Vector::Splat(0.5f));
        }

        typename Figure::Snapshot Controls() const
        {
            return {m_multX, m_multY, m_centerX, m_centerY,
                m_phaseShift, m_radius.m_expParam, Vector::Splat(x_maxRadius)};
        }

        void Compute(const Vector& phase, Vector& outX, Vector& outY) const
        {
            const auto result = Figure::Evaluate(Controls(), phase);
            outX = result.m_x;
            outY = result.m_y;
        }
    };

    LissajousLFOGeneric()
        : m_outputX(Vector::Splat(0))
        , m_outputY(Vector::Splat(0))
    {
    }

    Vector m_outputX;
    Vector m_outputY;

    void Process(const Vector& in, const Input& input)
    {
        input.Compute(in, m_outputX, m_outputY);
    }
};

using LissajousLFOInternal = LissajousLFOGeneric<1>;
using TrioLissajousLFO = LissajousLFOGeneric<3>;
