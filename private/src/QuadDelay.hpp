#pragma once

#include "ScopeWriter.hpp"
#include "TPTBaseWidthFilter.hpp"
#include <atomic>

struct QuadDelayUIState
{
    QuadTPTBaseWidthFilter::UIState m_dampingFilter;
    ScopeWriterGeneric<4, 1> m_scopeWriter;
    std::atomic<double> m_readHeadPhase[4]{};
    std::atomic<double> m_writeHeadPhase{0.0};
};
