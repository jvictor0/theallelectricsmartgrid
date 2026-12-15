#pragma once

#include <cstddef>
#include <cstdint>
#include "SmartGridOneEncoders.hpp"

struct EffectEncoderFixture
{
    using Param = SmartGridOneEncoders::Param;
    SmartGridOneContext m_context;
    SmartGridOneEncoders m_encoders{&m_context};

    QuadFloat& Knob(Param param)
    {
        return m_encoders.m_encoderBankBank.m_valueCaches[0][m_encoders.EncoderIndex(param, 0)];
    }

    void SetSwitch(Param param, size_t lane, int position)
    {
        auto* cell = m_encoders.m_encoderBankBank.GetEncoder(m_encoders.EncoderIndex(param, 0));
        cell->m_output[lane] = static_cast<float>(position) / (m_encoders.GetParamSwitch(param).m_numValues - 1);
    }
};
