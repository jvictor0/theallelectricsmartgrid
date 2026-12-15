#pragma once

// Generated from SmartGridOne.Reverb.process. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "Math.hpp"

#include "CircularBuffer.hpp"
#include "WanderingRandomLFOFramed32.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct ReverbModuleControls
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            struct
            {
                struct
                {
                    struct
                    {
                        CircularBufferGeneric<Number, Size, 2048> m_history;
                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    struct
                                    {
                                        double m_p0;
                                        double m_p1;
                                        double m_p2;
                                        double m_p3;
                                        double m_beforePrevious;
                                        double m_previous;
                                        double m_width;
                                        double m_next;
                                        double m_afterNext;
                                    } m_segment;

                                    struct
                                    {
                                        float m_a;
                                        float m_b;
                                        float m_c;
                                        float m_d;
                                    } m_cubic;

                                    double m_phase;
                                    double m_phaseIncrement;
                                    double m_lambdaSamples;
                                    size_t m_frameRemaining;
                                    std::uint64_t m_seed;
                                    std::uint64_t m_speedSeed;
                                } m_endpoint;

                                float m_left;
                                float m_right;
                                float m_slope;
                                size_t m_position;
                            } m_lane0;

                            struct
                            {
                                struct
                                {
                                    struct
                                    {
                                        double m_p0;
                                        double m_p1;
                                        double m_p2;
                                        double m_p3;
                                        double m_beforePrevious;
                                        double m_previous;
                                        double m_width;
                                        double m_next;
                                        double m_afterNext;
                                    } m_segment;

                                    struct
                                    {
                                        float m_a;
                                        float m_b;
                                        float m_c;
                                        float m_d;
                                    } m_cubic;

                                    double m_phase;
                                    double m_phaseIncrement;
                                    double m_lambdaSamples;
                                    size_t m_frameRemaining;
                                    std::uint64_t m_seed;
                                    std::uint64_t m_speedSeed;
                                } m_endpoint;

                                float m_left;
                                float m_right;
                                float m_slope;
                                size_t m_position;
                            } m_lane1;

                            struct
                            {
                                struct
                                {
                                    struct
                                    {
                                        double m_p0;
                                        double m_p1;
                                        double m_p2;
                                        double m_p3;
                                        double m_beforePrevious;
                                        double m_previous;
                                        double m_width;
                                        double m_next;
                                        double m_afterNext;
                                    } m_segment;

                                    struct
                                    {
                                        float m_a;
                                        float m_b;
                                        float m_c;
                                        float m_d;
                                    } m_cubic;

                                    double m_phase;
                                    double m_phaseIncrement;
                                    double m_lambdaSamples;
                                    size_t m_frameRemaining;
                                    std::uint64_t m_seed;
                                    std::uint64_t m_speedSeed;
                                } m_endpoint;

                                float m_left;
                                float m_right;
                                float m_slope;
                                size_t m_position;
                            } m_lane2;

                            struct
                            {
                                struct
                                {
                                    struct
                                    {
                                        double m_p0;
                                        double m_p1;
                                        double m_p2;
                                        double m_p3;
                                        double m_beforePrevious;
                                        double m_previous;
                                        double m_width;
                                        double m_next;
                                        double m_afterNext;
                                    } m_segment;

                                    struct
                                    {
                                        float m_a;
                                        float m_b;
                                        float m_c;
                                        float m_d;
                                    } m_cubic;

                                    double m_phase;
                                    double m_phaseIncrement;
                                    double m_lambdaSamples;
                                    size_t m_frameRemaining;
                                    std::uint64_t m_seed;
                                    std::uint64_t m_speedSeed;
                                } m_endpoint;

                                float m_left;
                                float m_right;
                                float m_slope;
                                size_t m_position;
                            } m_lane3;

                        } m_clock;

                    } m_fst;

                    struct
                    {
                        struct
                        {
                            CircularBufferGeneric<Number, Size, 2048> m_history;
                            struct
                            {
                                struct
                                {
                                    struct
                                    {
                                        struct
                                        {
                                            double m_p0;
                                            double m_p1;
                                            double m_p2;
                                            double m_p3;
                                            double m_beforePrevious;
                                            double m_previous;
                                            double m_width;
                                            double m_next;
                                            double m_afterNext;
                                        } m_segment;

                                        struct
                                        {
                                            float m_a;
                                            float m_b;
                                            float m_c;
                                            float m_d;
                                        } m_cubic;

                                        double m_phase;
                                        double m_phaseIncrement;
                                        double m_lambdaSamples;
                                        size_t m_frameRemaining;
                                        std::uint64_t m_seed;
                                        std::uint64_t m_speedSeed;
                                    } m_endpoint;

                                    float m_left;
                                    float m_right;
                                    float m_slope;
                                    size_t m_position;
                                } m_lane0;

                                struct
                                {
                                    struct
                                    {
                                        struct
                                        {
                                            double m_p0;
                                            double m_p1;
                                            double m_p2;
                                            double m_p3;
                                            double m_beforePrevious;
                                            double m_previous;
                                            double m_width;
                                            double m_next;
                                            double m_afterNext;
                                        } m_segment;

                                        struct
                                        {
                                            float m_a;
                                            float m_b;
                                            float m_c;
                                            float m_d;
                                        } m_cubic;

                                        double m_phase;
                                        double m_phaseIncrement;
                                        double m_lambdaSamples;
                                        size_t m_frameRemaining;
                                        std::uint64_t m_seed;
                                        std::uint64_t m_speedSeed;
                                    } m_endpoint;

                                    float m_left;
                                    float m_right;
                                    float m_slope;
                                    size_t m_position;
                                } m_lane1;

                                struct
                                {
                                    struct
                                    {
                                        struct
                                        {
                                            double m_p0;
                                            double m_p1;
                                            double m_p2;
                                            double m_p3;
                                            double m_beforePrevious;
                                            double m_previous;
                                            double m_width;
                                            double m_next;
                                            double m_afterNext;
                                        } m_segment;

                                        struct
                                        {
                                            float m_a;
                                            float m_b;
                                            float m_c;
                                            float m_d;
                                        } m_cubic;

                                        double m_phase;
                                        double m_phaseIncrement;
                                        double m_lambdaSamples;
                                        size_t m_frameRemaining;
                                        std::uint64_t m_seed;
                                        std::uint64_t m_speedSeed;
                                    } m_endpoint;

                                    float m_left;
                                    float m_right;
                                    float m_slope;
                                    size_t m_position;
                                } m_lane2;

                                struct
                                {
                                    struct
                                    {
                                        struct
                                        {
                                            double m_p0;
                                            double m_p1;
                                            double m_p2;
                                            double m_p3;
                                            double m_beforePrevious;
                                            double m_previous;
                                            double m_width;
                                            double m_next;
                                            double m_afterNext;
                                        } m_segment;

                                        struct
                                        {
                                            float m_a;
                                            float m_b;
                                            float m_c;
                                            float m_d;
                                        } m_cubic;

                                        double m_phase;
                                        double m_phaseIncrement;
                                        double m_lambdaSamples;
                                        size_t m_frameRemaining;
                                        std::uint64_t m_seed;
                                        std::uint64_t m_speedSeed;
                                    } m_endpoint;

                                    float m_left;
                                    float m_right;
                                    float m_slope;
                                    size_t m_position;
                                } m_lane3;

                            } m_clock;

                        } m_fst;

                        struct
                        {
                            struct
                            {
                                CircularBufferGeneric<Number, Size, 2048> m_history;
                                struct
                                {
                                    struct
                                    {
                                        struct
                                        {
                                            struct
                                            {
                                                double m_p0;
                                                double m_p1;
                                                double m_p2;
                                                double m_p3;
                                                double m_beforePrevious;
                                                double m_previous;
                                                double m_width;
                                                double m_next;
                                                double m_afterNext;
                                            } m_segment;

                                            struct
                                            {
                                                float m_a;
                                                float m_b;
                                                float m_c;
                                                float m_d;
                                            } m_cubic;

                                            double m_phase;
                                            double m_phaseIncrement;
                                            double m_lambdaSamples;
                                            size_t m_frameRemaining;
                                            std::uint64_t m_seed;
                                            std::uint64_t m_speedSeed;
                                        } m_endpoint;

                                        float m_left;
                                        float m_right;
                                        float m_slope;
                                        size_t m_position;
                                    } m_lane0;

                                    struct
                                    {
                                        struct
                                        {
                                            struct
                                            {
                                                double m_p0;
                                                double m_p1;
                                                double m_p2;
                                                double m_p3;
                                                double m_beforePrevious;
                                                double m_previous;
                                                double m_width;
                                                double m_next;
                                                double m_afterNext;
                                            } m_segment;

                                            struct
                                            {
                                                float m_a;
                                                float m_b;
                                                float m_c;
                                                float m_d;
                                            } m_cubic;

                                            double m_phase;
                                            double m_phaseIncrement;
                                            double m_lambdaSamples;
                                            size_t m_frameRemaining;
                                            std::uint64_t m_seed;
                                            std::uint64_t m_speedSeed;
                                        } m_endpoint;

                                        float m_left;
                                        float m_right;
                                        float m_slope;
                                        size_t m_position;
                                    } m_lane1;

                                    struct
                                    {
                                        struct
                                        {
                                            struct
                                            {
                                                double m_p0;
                                                double m_p1;
                                                double m_p2;
                                                double m_p3;
                                                double m_beforePrevious;
                                                double m_previous;
                                                double m_width;
                                                double m_next;
                                                double m_afterNext;
                                            } m_segment;

                                            struct
                                            {
                                                float m_a;
                                                float m_b;
                                                float m_c;
                                                float m_d;
                                            } m_cubic;

                                            double m_phase;
                                            double m_phaseIncrement;
                                            double m_lambdaSamples;
                                            size_t m_frameRemaining;
                                            std::uint64_t m_seed;
                                            std::uint64_t m_speedSeed;
                                        } m_endpoint;

                                        float m_left;
                                        float m_right;
                                        float m_slope;
                                        size_t m_position;
                                    } m_lane2;

                                    struct
                                    {
                                        struct
                                        {
                                            struct
                                            {
                                                double m_p0;
                                                double m_p1;
                                                double m_p2;
                                                double m_p3;
                                                double m_beforePrevious;
                                                double m_previous;
                                                double m_width;
                                                double m_next;
                                                double m_afterNext;
                                            } m_segment;

                                            struct
                                            {
                                                float m_a;
                                                float m_b;
                                                float m_c;
                                                float m_d;
                                            } m_cubic;

                                            double m_phase;
                                            double m_phaseIncrement;
                                            double m_lambdaSamples;
                                            size_t m_frameRemaining;
                                            std::uint64_t m_seed;
                                            std::uint64_t m_speedSeed;
                                        } m_endpoint;

                                        float m_left;
                                        float m_right;
                                        float m_slope;
                                        size_t m_position;
                                    } m_lane3;

                                } m_clock;

                            } m_fst;

                            struct
                            {
                                struct
                                {
                                    CircularBufferGeneric<Number, Size, 2048> m_history;
                                    struct
                                    {
                                        struct
                                        {
                                            struct
                                            {
                                                struct
                                                {
                                                    double m_p0;
                                                    double m_p1;
                                                    double m_p2;
                                                    double m_p3;
                                                    double m_beforePrevious;
                                                    double m_previous;
                                                    double m_width;
                                                    double m_next;
                                                    double m_afterNext;
                                                } m_segment;

                                                struct
                                                {
                                                    float m_a;
                                                    float m_b;
                                                    float m_c;
                                                    float m_d;
                                                } m_cubic;

                                                double m_phase;
                                                double m_phaseIncrement;
                                                double m_lambdaSamples;
                                                size_t m_frameRemaining;
                                                std::uint64_t m_seed;
                                                std::uint64_t m_speedSeed;
                                            } m_endpoint;

                                            float m_left;
                                            float m_right;
                                            float m_slope;
                                            size_t m_position;
                                        } m_lane0;

                                        struct
                                        {
                                            struct
                                            {
                                                struct
                                                {
                                                    double m_p0;
                                                    double m_p1;
                                                    double m_p2;
                                                    double m_p3;
                                                    double m_beforePrevious;
                                                    double m_previous;
                                                    double m_width;
                                                    double m_next;
                                                    double m_afterNext;
                                                } m_segment;

                                                struct
                                                {
                                                    float m_a;
                                                    float m_b;
                                                    float m_c;
                                                    float m_d;
                                                } m_cubic;

                                                double m_phase;
                                                double m_phaseIncrement;
                                                double m_lambdaSamples;
                                                size_t m_frameRemaining;
                                                std::uint64_t m_seed;
                                                std::uint64_t m_speedSeed;
                                            } m_endpoint;

                                            float m_left;
                                            float m_right;
                                            float m_slope;
                                            size_t m_position;
                                        } m_lane1;

                                        struct
                                        {
                                            struct
                                            {
                                                struct
                                                {
                                                    double m_p0;
                                                    double m_p1;
                                                    double m_p2;
                                                    double m_p3;
                                                    double m_beforePrevious;
                                                    double m_previous;
                                                    double m_width;
                                                    double m_next;
                                                    double m_afterNext;
                                                } m_segment;

                                                struct
                                                {
                                                    float m_a;
                                                    float m_b;
                                                    float m_c;
                                                    float m_d;
                                                } m_cubic;

                                                double m_phase;
                                                double m_phaseIncrement;
                                                double m_lambdaSamples;
                                                size_t m_frameRemaining;
                                                std::uint64_t m_seed;
                                                std::uint64_t m_speedSeed;
                                            } m_endpoint;

                                            float m_left;
                                            float m_right;
                                            float m_slope;
                                            size_t m_position;
                                        } m_lane2;

                                        struct
                                        {
                                            struct
                                            {
                                                struct
                                                {
                                                    double m_p0;
                                                    double m_p1;
                                                    double m_p2;
                                                    double m_p3;
                                                    double m_beforePrevious;
                                                    double m_previous;
                                                    double m_width;
                                                    double m_next;
                                                    double m_afterNext;
                                                } m_segment;

                                                struct
                                                {
                                                    float m_a;
                                                    float m_b;
                                                    float m_c;
                                                    float m_d;
                                                } m_cubic;

                                                double m_phase;
                                                double m_phaseIncrement;
                                                double m_lambdaSamples;
                                                size_t m_frameRemaining;
                                                std::uint64_t m_seed;
                                                std::uint64_t m_speedSeed;
                                            } m_endpoint;

                                            float m_left;
                                            float m_right;
                                            float m_slope;
                                            size_t m_position;
                                        } m_lane3;

                                    } m_clock;

                                } m_fst;

                                struct
                                {
                                    struct
                                    {
                                        CircularBufferGeneric<Number, Size, 8192> m_history;
                                        struct
                                        {
                                            struct
                                            {
                                                struct
                                                {
                                                    struct
                                                    {
                                                        double m_p0;
                                                        double m_p1;
                                                        double m_p2;
                                                        double m_p3;
                                                        double m_beforePrevious;
                                                        double m_previous;
                                                        double m_width;
                                                        double m_next;
                                                        double m_afterNext;
                                                    } m_segment;

                                                    struct
                                                    {
                                                        float m_a;
                                                        float m_b;
                                                        float m_c;
                                                        float m_d;
                                                    } m_cubic;

                                                    double m_phase;
                                                    double m_phaseIncrement;
                                                    double m_lambdaSamples;
                                                    size_t m_frameRemaining;
                                                    std::uint64_t m_seed;
                                                    std::uint64_t m_speedSeed;
                                                } m_endpoint;

                                                float m_left;
                                                float m_right;
                                                float m_slope;
                                                size_t m_position;
                                            } m_lane0;

                                            struct
                                            {
                                                struct
                                                {
                                                    struct
                                                    {
                                                        double m_p0;
                                                        double m_p1;
                                                        double m_p2;
                                                        double m_p3;
                                                        double m_beforePrevious;
                                                        double m_previous;
                                                        double m_width;
                                                        double m_next;
                                                        double m_afterNext;
                                                    } m_segment;

                                                    struct
                                                    {
                                                        float m_a;
                                                        float m_b;
                                                        float m_c;
                                                        float m_d;
                                                    } m_cubic;

                                                    double m_phase;
                                                    double m_phaseIncrement;
                                                    double m_lambdaSamples;
                                                    size_t m_frameRemaining;
                                                    std::uint64_t m_seed;
                                                    std::uint64_t m_speedSeed;
                                                } m_endpoint;

                                                float m_left;
                                                float m_right;
                                                float m_slope;
                                                size_t m_position;
                                            } m_lane1;

                                            struct
                                            {
                                                struct
                                                {
                                                    struct
                                                    {
                                                        double m_p0;
                                                        double m_p1;
                                                        double m_p2;
                                                        double m_p3;
                                                        double m_beforePrevious;
                                                        double m_previous;
                                                        double m_width;
                                                        double m_next;
                                                        double m_afterNext;
                                                    } m_segment;

                                                    struct
                                                    {
                                                        float m_a;
                                                        float m_b;
                                                        float m_c;
                                                        float m_d;
                                                    } m_cubic;

                                                    double m_phase;
                                                    double m_phaseIncrement;
                                                    double m_lambdaSamples;
                                                    size_t m_frameRemaining;
                                                    std::uint64_t m_seed;
                                                    std::uint64_t m_speedSeed;
                                                } m_endpoint;

                                                float m_left;
                                                float m_right;
                                                float m_slope;
                                                size_t m_position;
                                            } m_lane2;

                                            struct
                                            {
                                                struct
                                                {
                                                    struct
                                                    {
                                                        double m_p0;
                                                        double m_p1;
                                                        double m_p2;
                                                        double m_p3;
                                                        double m_beforePrevious;
                                                        double m_previous;
                                                        double m_width;
                                                        double m_next;
                                                        double m_afterNext;
                                                    } m_segment;

                                                    struct
                                                    {
                                                        float m_a;
                                                        float m_b;
                                                        float m_c;
                                                        float m_d;
                                                    } m_cubic;

                                                    double m_phase;
                                                    double m_phaseIncrement;
                                                    double m_lambdaSamples;
                                                    size_t m_frameRemaining;
                                                    std::uint64_t m_seed;
                                                    std::uint64_t m_speedSeed;
                                                } m_endpoint;

                                                float m_left;
                                                float m_right;
                                                float m_slope;
                                                size_t m_position;
                                            } m_lane3;

                                        } m_clock;

                                    } m_fst;

                                    struct
                                    {
                                        struct
                                        {
                                            CircularBufferGeneric<Number, Size, 8192> m_history;
                                            struct
                                            {
                                                struct
                                                {
                                                    struct
                                                    {
                                                        struct
                                                        {
                                                            double m_p0;
                                                            double m_p1;
                                                            double m_p2;
                                                            double m_p3;
                                                            double m_beforePrevious;
                                                            double m_previous;
                                                            double m_width;
                                                            double m_next;
                                                            double m_afterNext;
                                                        } m_segment;

                                                        struct
                                                        {
                                                            float m_a;
                                                            float m_b;
                                                            float m_c;
                                                            float m_d;
                                                        } m_cubic;

                                                        double m_phase;
                                                        double m_phaseIncrement;
                                                        double m_lambdaSamples;
                                                        size_t m_frameRemaining;
                                                        std::uint64_t m_seed;
                                                        std::uint64_t m_speedSeed;
                                                    } m_endpoint;

                                                    float m_left;
                                                    float m_right;
                                                    float m_slope;
                                                    size_t m_position;
                                                } m_lane0;

                                                struct
                                                {
                                                    struct
                                                    {
                                                        struct
                                                        {
                                                            double m_p0;
                                                            double m_p1;
                                                            double m_p2;
                                                            double m_p3;
                                                            double m_beforePrevious;
                                                            double m_previous;
                                                            double m_width;
                                                            double m_next;
                                                            double m_afterNext;
                                                        } m_segment;

                                                        struct
                                                        {
                                                            float m_a;
                                                            float m_b;
                                                            float m_c;
                                                            float m_d;
                                                        } m_cubic;

                                                        double m_phase;
                                                        double m_phaseIncrement;
                                                        double m_lambdaSamples;
                                                        size_t m_frameRemaining;
                                                        std::uint64_t m_seed;
                                                        std::uint64_t m_speedSeed;
                                                    } m_endpoint;

                                                    float m_left;
                                                    float m_right;
                                                    float m_slope;
                                                    size_t m_position;
                                                } m_lane1;

                                                struct
                                                {
                                                    struct
                                                    {
                                                        struct
                                                        {
                                                            double m_p0;
                                                            double m_p1;
                                                            double m_p2;
                                                            double m_p3;
                                                            double m_beforePrevious;
                                                            double m_previous;
                                                            double m_width;
                                                            double m_next;
                                                            double m_afterNext;
                                                        } m_segment;

                                                        struct
                                                        {
                                                            float m_a;
                                                            float m_b;
                                                            float m_c;
                                                            float m_d;
                                                        } m_cubic;

                                                        double m_phase;
                                                        double m_phaseIncrement;
                                                        double m_lambdaSamples;
                                                        size_t m_frameRemaining;
                                                        std::uint64_t m_seed;
                                                        std::uint64_t m_speedSeed;
                                                    } m_endpoint;

                                                    float m_left;
                                                    float m_right;
                                                    float m_slope;
                                                    size_t m_position;
                                                } m_lane2;

                                                struct
                                                {
                                                    struct
                                                    {
                                                        struct
                                                        {
                                                            double m_p0;
                                                            double m_p1;
                                                            double m_p2;
                                                            double m_p3;
                                                            double m_beforePrevious;
                                                            double m_previous;
                                                            double m_width;
                                                            double m_next;
                                                            double m_afterNext;
                                                        } m_segment;

                                                        struct
                                                        {
                                                            float m_a;
                                                            float m_b;
                                                            float m_c;
                                                            float m_d;
                                                        } m_cubic;

                                                        double m_phase;
                                                        double m_phaseIncrement;
                                                        double m_lambdaSamples;
                                                        size_t m_frameRemaining;
                                                        std::uint64_t m_seed;
                                                        std::uint64_t m_speedSeed;
                                                    } m_endpoint;

                                                    float m_left;
                                                    float m_right;
                                                    float m_slope;
                                                    size_t m_position;
                                                } m_lane3;

                                            } m_clock;

                                        } m_fst;

                                        struct
                                        {
                                            struct
                                            {
                                                CircularBufferGeneric<Number, Size, 16384> m_history;
                                                struct
                                                {
                                                    struct
                                                    {
                                                        struct
                                                        {
                                                            struct
                                                            {
                                                                double m_p0;
                                                                double m_p1;
                                                                double m_p2;
                                                                double m_p3;
                                                                double m_beforePrevious;
                                                                double m_previous;
                                                                double m_width;
                                                                double m_next;
                                                                double m_afterNext;
                                                            } m_segment;

                                                            struct
                                                            {
                                                                float m_a;
                                                                float m_b;
                                                                float m_c;
                                                                float m_d;
                                                            } m_cubic;

                                                            double m_phase;
                                                            double m_phaseIncrement;
                                                            double m_lambdaSamples;
                                                            size_t m_frameRemaining;
                                                            std::uint64_t m_seed;
                                                            std::uint64_t m_speedSeed;
                                                        } m_endpoint;

                                                        float m_left;
                                                        float m_right;
                                                        float m_slope;
                                                        size_t m_position;
                                                    } m_lane0;

                                                    struct
                                                    {
                                                        struct
                                                        {
                                                            struct
                                                            {
                                                                double m_p0;
                                                                double m_p1;
                                                                double m_p2;
                                                                double m_p3;
                                                                double m_beforePrevious;
                                                                double m_previous;
                                                                double m_width;
                                                                double m_next;
                                                                double m_afterNext;
                                                            } m_segment;

                                                            struct
                                                            {
                                                                float m_a;
                                                                float m_b;
                                                                float m_c;
                                                                float m_d;
                                                            } m_cubic;

                                                            double m_phase;
                                                            double m_phaseIncrement;
                                                            double m_lambdaSamples;
                                                            size_t m_frameRemaining;
                                                            std::uint64_t m_seed;
                                                            std::uint64_t m_speedSeed;
                                                        } m_endpoint;

                                                        float m_left;
                                                        float m_right;
                                                        float m_slope;
                                                        size_t m_position;
                                                    } m_lane1;

                                                    struct
                                                    {
                                                        struct
                                                        {
                                                            struct
                                                            {
                                                                double m_p0;
                                                                double m_p1;
                                                                double m_p2;
                                                                double m_p3;
                                                                double m_beforePrevious;
                                                                double m_previous;
                                                                double m_width;
                                                                double m_next;
                                                                double m_afterNext;
                                                            } m_segment;

                                                            struct
                                                            {
                                                                float m_a;
                                                                float m_b;
                                                                float m_c;
                                                                float m_d;
                                                            } m_cubic;

                                                            double m_phase;
                                                            double m_phaseIncrement;
                                                            double m_lambdaSamples;
                                                            size_t m_frameRemaining;
                                                            std::uint64_t m_seed;
                                                            std::uint64_t m_speedSeed;
                                                        } m_endpoint;

                                                        float m_left;
                                                        float m_right;
                                                        float m_slope;
                                                        size_t m_position;
                                                    } m_lane2;

                                                    struct
                                                    {
                                                        struct
                                                        {
                                                            struct
                                                            {
                                                                double m_p0;
                                                                double m_p1;
                                                                double m_p2;
                                                                double m_p3;
                                                                double m_beforePrevious;
                                                                double m_previous;
                                                                double m_width;
                                                                double m_next;
                                                                double m_afterNext;
                                                            } m_segment;

                                                            struct
                                                            {
                                                                float m_a;
                                                                float m_b;
                                                                float m_c;
                                                                float m_d;
                                                            } m_cubic;

                                                            double m_phase;
                                                            double m_phaseIncrement;
                                                            double m_lambdaSamples;
                                                            size_t m_frameRemaining;
                                                            std::uint64_t m_seed;
                                                            std::uint64_t m_speedSeed;
                                                        } m_endpoint;

                                                        float m_left;
                                                        float m_right;
                                                        float m_slope;
                                                        size_t m_position;
                                                    } m_lane3;

                                                } m_clock;

                                            } m_fst;

                                            struct
                                            {
                                                struct
                                                {
                                                    CircularBufferGeneric<Number, Size, 16384> m_history;
                                                    struct
                                                    {
                                                        struct
                                                        {
                                                            struct
                                                            {
                                                                struct
                                                                {
                                                                    double m_p0;
                                                                    double m_p1;
                                                                    double m_p2;
                                                                    double m_p3;
                                                                    double m_beforePrevious;
                                                                    double m_previous;
                                                                    double m_width;
                                                                    double m_next;
                                                                    double m_afterNext;
                                                                } m_segment;

                                                                struct
                                                                {
                                                                    float m_a;
                                                                    float m_b;
                                                                    float m_c;
                                                                    float m_d;
                                                                } m_cubic;

                                                                double m_phase;
                                                                double m_phaseIncrement;
                                                                double m_lambdaSamples;
                                                                size_t m_frameRemaining;
                                                                std::uint64_t m_seed;
                                                                std::uint64_t m_speedSeed;
                                                            } m_endpoint;

                                                            float m_left;
                                                            float m_right;
                                                            float m_slope;
                                                            size_t m_position;
                                                        } m_lane0;

                                                        struct
                                                        {
                                                            struct
                                                            {
                                                                struct
                                                                {
                                                                    double m_p0;
                                                                    double m_p1;
                                                                    double m_p2;
                                                                    double m_p3;
                                                                    double m_beforePrevious;
                                                                    double m_previous;
                                                                    double m_width;
                                                                    double m_next;
                                                                    double m_afterNext;
                                                                } m_segment;

                                                                struct
                                                                {
                                                                    float m_a;
                                                                    float m_b;
                                                                    float m_c;
                                                                    float m_d;
                                                                } m_cubic;

                                                                double m_phase;
                                                                double m_phaseIncrement;
                                                                double m_lambdaSamples;
                                                                size_t m_frameRemaining;
                                                                std::uint64_t m_seed;
                                                                std::uint64_t m_speedSeed;
                                                            } m_endpoint;

                                                            float m_left;
                                                            float m_right;
                                                            float m_slope;
                                                            size_t m_position;
                                                        } m_lane1;

                                                        struct
                                                        {
                                                            struct
                                                            {
                                                                struct
                                                                {
                                                                    double m_p0;
                                                                    double m_p1;
                                                                    double m_p2;
                                                                    double m_p3;
                                                                    double m_beforePrevious;
                                                                    double m_previous;
                                                                    double m_width;
                                                                    double m_next;
                                                                    double m_afterNext;
                                                                } m_segment;

                                                                struct
                                                                {
                                                                    float m_a;
                                                                    float m_b;
                                                                    float m_c;
                                                                    float m_d;
                                                                } m_cubic;

                                                                double m_phase;
                                                                double m_phaseIncrement;
                                                                double m_lambdaSamples;
                                                                size_t m_frameRemaining;
                                                                std::uint64_t m_seed;
                                                                std::uint64_t m_speedSeed;
                                                            } m_endpoint;

                                                            float m_left;
                                                            float m_right;
                                                            float m_slope;
                                                            size_t m_position;
                                                        } m_lane2;

                                                        struct
                                                        {
                                                            struct
                                                            {
                                                                struct
                                                                {
                                                                    double m_p0;
                                                                    double m_p1;
                                                                    double m_p2;
                                                                    double m_p3;
                                                                    double m_beforePrevious;
                                                                    double m_previous;
                                                                    double m_width;
                                                                    double m_next;
                                                                    double m_afterNext;
                                                                } m_segment;

                                                                struct
                                                                {
                                                                    float m_a;
                                                                    float m_b;
                                                                    float m_c;
                                                                    float m_d;
                                                                } m_cubic;

                                                                double m_phase;
                                                                double m_phaseIncrement;
                                                                double m_lambdaSamples;
                                                                size_t m_frameRemaining;
                                                                std::uint64_t m_seed;
                                                                std::uint64_t m_speedSeed;
                                                            } m_endpoint;

                                                            float m_left;
                                                            float m_right;
                                                            float m_slope;
                                                            size_t m_position;
                                                        } m_lane3;

                                                    } m_clock;

                                                } m_fst;

                                            } m_snd;

                                        } m_snd;

                                    } m_snd;

                                } m_snd;

                            } m_snd;

                        } m_snd;

                    } m_snd;

                } m_diffusion;

                CircularBufferGeneric<Number, Size, 262144> m_delay;
                struct
                {
                    Vector m_delaySamples;
                    Vector m_feedback;
                    Vector m_saturatorGain;
                } m_settings;

                struct
                {
                    CircularBufferGeneric<Number, Size, 8192> m_history;
                    struct
                    {
                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    double m_p0;
                                    double m_p1;
                                    double m_p2;
                                    double m_p3;
                                    double m_beforePrevious;
                                    double m_previous;
                                    double m_width;
                                    double m_next;
                                    double m_afterNext;
                                } m_segment;

                                struct
                                {
                                    float m_a;
                                    float m_b;
                                    float m_c;
                                    float m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            float m_left;
                            float m_right;
                            float m_slope;
                            size_t m_position;
                        } m_lane0;

                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    double m_p0;
                                    double m_p1;
                                    double m_p2;
                                    double m_p3;
                                    double m_beforePrevious;
                                    double m_previous;
                                    double m_width;
                                    double m_next;
                                    double m_afterNext;
                                } m_segment;

                                struct
                                {
                                    float m_a;
                                    float m_b;
                                    float m_c;
                                    float m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            float m_left;
                            float m_right;
                            float m_slope;
                            size_t m_position;
                        } m_lane1;

                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    double m_p0;
                                    double m_p1;
                                    double m_p2;
                                    double m_p3;
                                    double m_beforePrevious;
                                    double m_previous;
                                    double m_width;
                                    double m_next;
                                    double m_afterNext;
                                } m_segment;

                                struct
                                {
                                    float m_a;
                                    float m_b;
                                    float m_c;
                                    float m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            float m_left;
                            float m_right;
                            float m_slope;
                            size_t m_position;
                        } m_lane2;

                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    double m_p0;
                                    double m_p1;
                                    double m_p2;
                                    double m_p3;
                                    double m_beforePrevious;
                                    double m_previous;
                                    double m_width;
                                    double m_next;
                                    double m_afterNext;
                                } m_segment;

                                struct
                                {
                                    float m_a;
                                    float m_b;
                                    float m_c;
                                    float m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            float m_left;
                            float m_right;
                            float m_slope;
                            size_t m_position;
                        } m_lane3;

                    } m_clock;

                } m_first;

                struct
                {
                    struct
                    {
                        struct
                        {
                            Vector m_G;
                            Vector m_s;
                        } m_lowPass;

                    } m_highPass;

                    struct
                    {
                        Vector m_G;
                        Vector m_s;
                    } m_lowPass;

                } m_damping;

                struct
                {
                    CircularBufferGeneric<Number, Size, 32768> m_history;
                    struct
                    {
                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    double m_p0;
                                    double m_p1;
                                    double m_p2;
                                    double m_p3;
                                    double m_beforePrevious;
                                    double m_previous;
                                    double m_width;
                                    double m_next;
                                    double m_afterNext;
                                } m_segment;

                                struct
                                {
                                    float m_a;
                                    float m_b;
                                    float m_c;
                                    float m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            float m_left;
                            float m_right;
                            float m_slope;
                            size_t m_position;
                        } m_lane0;

                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    double m_p0;
                                    double m_p1;
                                    double m_p2;
                                    double m_p3;
                                    double m_beforePrevious;
                                    double m_previous;
                                    double m_width;
                                    double m_next;
                                    double m_afterNext;
                                } m_segment;

                                struct
                                {
                                    float m_a;
                                    float m_b;
                                    float m_c;
                                    float m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            float m_left;
                            float m_right;
                            float m_slope;
                            size_t m_position;
                        } m_lane1;

                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    double m_p0;
                                    double m_p1;
                                    double m_p2;
                                    double m_p3;
                                    double m_beforePrevious;
                                    double m_previous;
                                    double m_width;
                                    double m_next;
                                    double m_afterNext;
                                } m_segment;

                                struct
                                {
                                    float m_a;
                                    float m_b;
                                    float m_c;
                                    float m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            float m_left;
                            float m_right;
                            float m_slope;
                            size_t m_position;
                        } m_lane2;

                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    double m_p0;
                                    double m_p1;
                                    double m_p2;
                                    double m_p3;
                                    double m_beforePrevious;
                                    double m_previous;
                                    double m_width;
                                    double m_next;
                                    double m_afterNext;
                                } m_segment;

                                struct
                                {
                                    float m_a;
                                    float m_b;
                                    float m_c;
                                    float m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            float m_left;
                            float m_right;
                            float m_slope;
                            size_t m_position;
                        } m_lane3;

                    } m_clock;

                } m_second;

                Vector m_wet;
            } m_core;

        } m_processor;

        struct
        {
            struct
            {
                Vector m_minimumDelay;
                Vector m_minimumDamping;
                Vector m_modulationSamples;
                struct
                {
                    Number m_first;
                    Number m_second;
                    Number m_third;
                    Number m_fourth;
                } m_widenerLogRatios;

                WideVector m_timeAlpha;
            } m_config;

            struct
            {
                WideVector m_smoothTime;
                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_delay;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_dampingBase;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_dampingWidth;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_saturation;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_feedback;

                struct
                {
                    struct
                    {
                        Number m_previous;
                        Number m_mapped;
                    } m_first;

                    struct
                    {
                        Number m_previous;
                        Number m_mapped;
                    } m_second;

                    struct
                    {
                        Number m_previous;
                        Number m_mapped;
                    } m_third;

                    struct
                    {
                        Number m_previous;
                        Number m_mapped;
                    } m_fourth;

                } m_wideners;

            } m_curves;

        } m_mapping;

    };

    template<typename EncoderReader>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            Vector m_x;
        } m_live;

    };

    template<typename EncoderReader>
    static Vector Process(State& state, [[maybe_unused]] const Input<EncoderReader>& input)
    {
        const WideVector v0 = state.m_mapping.m_curves.m_smoothTime;
        const WideVector v1 = input.m_encoders.m_getValue[252].template Convert<double>();
        const WideVector v2 = (WideVector::Splat(1.0) - state.m_mapping.m_config.m_timeAlpha);
        const WideVector v3 = (v2 * v0);
        const WideVector v4 = WideVector::FusedMultiplyAdd(state.m_mapping.m_config.m_timeAlpha, v1, v3);
        state.m_mapping.m_curves.m_smoothTime = v4;
        const Vector v5 = v4.template Convert<Number>();
        const bool v6 = (state.m_mapping.m_curves.m_delay.m_previous != v5);
        const bool v7 = (v6 == true);
        Vector v14;
        if (v7)
        {
            const Vector v8 = v4.template Convert<Number>();
            const Vector v9 = (v8 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-20f : 0x14000000000000p-49)));
            const Vector v10 = v9.Exp2();
            const Vector v11 = (v10 * state.m_mapping.m_config.m_minimumDelay);
            const Vector v12 = v4.template Convert<Number>();
            state.m_mapping.m_curves.m_delay.m_previous = v12;
            state.m_mapping.m_curves.m_delay.m_mapped = v11;
            v14 = v11;
        }
        else
        {
            const Vector v13 = state.m_mapping.m_curves.m_delay.m_mapped;
            v14 = v13;
        }

        const bool v15 = (state.m_mapping.m_curves.m_dampingBase.m_previous != input.m_encoders.m_getValue[258]);
        const bool v16 = (v15 == true);
        Vector v22;
        if (v16)
        {
            const Vector v17 = (input.m_encoders.m_getValue[258] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-20f : 0x14000000000000p-49)));
            const Vector v18 = v17.Exp2();
            const Vector v19 = (v18 * state.m_mapping.m_config.m_minimumDamping);
            const Vector v20 = input.m_encoders.m_getValue[258];
            state.m_mapping.m_curves.m_dampingBase.m_previous = v20;
            state.m_mapping.m_curves.m_dampingBase.m_mapped = v19;
            v22 = v19;
        }
        else
        {
            const Vector v21 = state.m_mapping.m_curves.m_dampingBase.m_mapped;
            v22 = v21;
        }

        const bool v23 = (state.m_mapping.m_curves.m_dampingWidth.m_previous != input.m_encoders.m_getValue[261]);
        const bool v24 = (v23 == true);
        Vector v30;
        if (v24)
        {
            const Vector v25 = (input.m_encoders.m_getValue[261] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb00000p-20f : 0x16000000000000p-49)));
            const Vector v26 = v25.Exp2();
            const Vector v27 = (v26 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v28 = input.m_encoders.m_getValue[261];
            state.m_mapping.m_curves.m_dampingWidth.m_previous = v28;
            state.m_mapping.m_curves.m_dampingWidth.m_mapped = v27;
            v30 = v27;
        }
        else
        {
            const Vector v29 = state.m_mapping.m_curves.m_dampingWidth.m_mapped;
            v30 = v29;
        }

        const bool v31 = (state.m_mapping.m_curves.m_saturation.m_previous != input.m_encoders.m_getValue[516]);
        const bool v32 = (v31 == true);
        Vector v38;
        if (v32)
        {
            const Vector v33 = (input.m_encoders.m_getValue[516] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
            const Vector v34 = v33.Exp2();
            const Vector v35 = (v34 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v36 = input.m_encoders.m_getValue[516];
            state.m_mapping.m_curves.m_saturation.m_previous = v36;
            state.m_mapping.m_curves.m_saturation.m_mapped = v35;
            v38 = v35;
        }
        else
        {
            const Vector v37 = state.m_mapping.m_curves.m_saturation.m_mapped;
            v38 = v37;
        }

        const bool v39 = (state.m_mapping.m_curves.m_feedback.m_previous != input.m_encoders.m_getValue[255]);
        const bool v40 = (v39 == true);
        Vector v48;
        if (v40)
        {
            const Vector v41 = (input.m_encoders.m_getValue[255] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcae00dp-22f : 0x195c01a39fbd68p-51)));
            const Vector v42 = v41.Exp2();
            const Vector v43 = (v42 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v45 = (v43 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-20f : 0x10000000000000p-49)));
            const Vector v46 = input.m_encoders.m_getValue[255];
            state.m_mapping.m_curves.m_feedback.m_previous = v46;
            state.m_mapping.m_curves.m_feedback.m_mapped = v45;
            v48 = v45;
        }
        else
        {
            const Vector v47 = state.m_mapping.m_curves.m_feedback.m_mapped;
            v48 = v47;
        }

        const bool v49 = (state.m_mapping.m_curves.m_wideners.m_first.m_previous != static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const bool v50 = (v49 == true);
        Number v56;
        if (v50)
        {
            const Number v51 = (static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0) * state.m_mapping.m_config.m_widenerLogRatios.m_first);
            const Number v52 = MultiChannelNumber<Number, 1>::Splat(v51).Exp2()[0];
            const Number v53 = (v52 * static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Number v54 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            state.m_mapping.m_curves.m_wideners.m_first.m_previous = v54;
            state.m_mapping.m_curves.m_wideners.m_first.m_mapped = v53;
            v56 = v53;
        }
        else
        {
            const Number v55 = state.m_mapping.m_curves.m_wideners.m_first.m_mapped;
            v56 = v55;
        }

        const bool v57 = (state.m_mapping.m_curves.m_wideners.m_second.m_previous != static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const bool v58 = (v57 == true);
        Number v64;
        if (v58)
        {
            const Number v59 = (static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0) * state.m_mapping.m_config.m_widenerLogRatios.m_second);
            const Number v60 = MultiChannelNumber<Number, 1>::Splat(v59).Exp2()[0];
            const Number v61 = (v60 * static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Number v62 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            state.m_mapping.m_curves.m_wideners.m_second.m_previous = v62;
            state.m_mapping.m_curves.m_wideners.m_second.m_mapped = v61;
            v64 = v61;
        }
        else
        {
            const Number v63 = state.m_mapping.m_curves.m_wideners.m_second.m_mapped;
            v64 = v63;
        }

        const bool v65 = (state.m_mapping.m_curves.m_wideners.m_third.m_previous != static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const bool v66 = (v65 == true);
        Number v72;
        if (v66)
        {
            const Number v67 = (static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0) * state.m_mapping.m_config.m_widenerLogRatios.m_third);
            const Number v68 = MultiChannelNumber<Number, 1>::Splat(v67).Exp2()[0];
            const Number v69 = (v68 * static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Number v70 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            state.m_mapping.m_curves.m_wideners.m_third.m_previous = v70;
            state.m_mapping.m_curves.m_wideners.m_third.m_mapped = v69;
            v72 = v69;
        }
        else
        {
            const Number v71 = state.m_mapping.m_curves.m_wideners.m_third.m_mapped;
            v72 = v71;
        }

        const bool v73 = (state.m_mapping.m_curves.m_wideners.m_fourth.m_previous != static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const bool v74 = (v73 == true);
        Number v80;
        if (v74)
        {
            const Number v75 = (static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0) * state.m_mapping.m_config.m_widenerLogRatios.m_fourth);
            const Number v76 = MultiChannelNumber<Number, 1>::Splat(v75).Exp2()[0];
            const Number v77 = (v76 * static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Number v78 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            state.m_mapping.m_curves.m_wideners.m_fourth.m_previous = v78;
            state.m_mapping.m_curves.m_wideners.m_fourth.m_mapped = v77;
            v80 = v77;
        }
        else
        {
            const Number v79 = state.m_mapping.m_curves.m_wideners.m_fourth.m_mapped;
            v80 = v79;
        }

        static_assert(Size == 4);
        Vector v81{};
        for (std::size_t v82 = 0; v82 < 4; ++v82)
        {
            const bool v83 = (v82 == 0);
            bool v84;
            if (v83)
            {
                v84 = true;
            }
            else
            {
                v84 = false;
            }

            const bool v85 = (v84 == true);
            Number v94;
            if (v85)
            {
                v94 = v56;
            }
            else
            {
                const bool v86 = (v82 == 1);
                bool v87;
                if (v86)
                {
                    v87 = true;
                }
                else
                {
                    v87 = false;
                }

                const bool v88 = (v87 == true);
                Number v93;
                if (v88)
                {
                    v93 = v64;
                }
                else
                {
                    const bool v89 = (v82 == 2);
                    bool v90;
                    if (v89)
                    {
                        v90 = true;
                    }
                    else
                    {
                        v90 = false;
                    }

                    const bool v91 = (v90 == true);
                    Number v92;
                    if (v91)
                    {
                        v92 = v72;
                    }
                    else
                    {
                        v92 = v80;
                    }

                    v93 = v92;
                }

                v94 = v93;
            }

            v81[v82] = v94;
        }

        const Vector v95 = (v14 * v81);
        const Vector v96 = (input.m_encoders.m_getValue[270] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v97 = (v96 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v98 = (v97 * state.m_mapping.m_config.m_modulationSamples);
        const Vector v99 = (v95 + v98);
        const Vector v100 = (v48 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-23f : 0x14000000000000p-52)));
        const Vector v101 = (v100 / v38);
        state.m_processor.m_core.m_settings.m_delaySamples = v99;
        state.m_processor.m_core.m_settings.m_feedback = v101;
        state.m_processor.m_core.m_settings.m_saturatorGain = v38;
        const Vector v102 = Vector::IfLess(v22, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v22, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v103 = Math4096::TanPi(v102);
        const Vector v104 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v103);
        const Vector v105 = (v103 / v104);
        state.m_processor.m_core.m_damping.m_highPass.m_lowPass.m_G = v105;
        const Vector v108 = (v22 * v30);
        const Vector v109 = (v22 * v30);
        const Vector v110 = Vector::IfLess(v108, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v109, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v111 = Math4096::TanPi(v110);
        const Vector v112 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v111);
        const Vector v113 = (v111 / v112);
        state.m_processor.m_core.m_damping.m_lowPass.m_G = v113;
        [[maybe_unused]] const auto v118 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v119 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v120 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v121 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v122{};
        for (std::size_t v123 = 0; v123 < 4; ++v123)
        {
            const bool v124 = (v123 == 0);
            bool v125;
            if (v124)
            {
                v125 = true;
            }
            else
            {
                v125 = false;
            }

            const bool v126 = (v125 == true);
            float v135;
            if (v126)
            {
                v135 = v118;
            }
            else
            {
                const bool v127 = (v123 == 1);
                bool v128;
                if (v127)
                {
                    v128 = true;
                }
                else
                {
                    v128 = false;
                }

                const bool v129 = (v128 == true);
                float v134;
                if (v129)
                {
                    v134 = v119;
                }
                else
                {
                    const bool v130 = (v123 == 2);
                    bool v131;
                    if (v130)
                    {
                        v131 = true;
                    }
                    else
                    {
                        v131 = false;
                    }

                    const bool v132 = (v131 == true);
                    float v133;
                    if (v132)
                    {
                        v133 = v120;
                    }
                    else
                    {
                        v133 = v121;
                    }

                    v134 = v133;
                }

                v135 = v134;
            }

            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v122[v123] = v135;
        }

        const Vector v136 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v138 = Vector::IfLess(v122, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v122, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v139 = Vector::IfLess(v122, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v122, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v141 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v138, v139, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v142 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v141);
        const Vector v143 = (v136 * v142);
        const Vector v144 = (-v143);
        const Vector v145 = v144.Floor();
        const Vector v146 = (-v145);
        const Vector v147 = (v146 - v143);
        const std::uint64_t v148 = (static_cast<std::uint64_t>(293ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v149 = Vector::Splat(static_cast<Number>(v148));
        const std::uint64_t v150 = (static_cast<std::uint64_t>(293ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v151 = Vector::Splat(static_cast<Number>(v150));
        const std::uint64_t v152 = (static_cast<std::uint64_t>(293ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v153 = Vector::Splat(static_cast<Number>(v152));
        const std::uint64_t v154 = (static_cast<std::uint64_t>(293ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v155 = Vector::Splat(static_cast<Number>(v154));
        static_assert(Size == 4);
        const Vector v156 = Vector::FromVector(typename Vector::Vector{v149[0], v151[1], v153[2], v155[3]});
        const Vector v157 = (v156 + v146);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v158 = v157.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v159 = state.m_processor.m_core.m_diffusion.m_fst.m_history.ReadAgeOffsets(v158, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v160 = (v159[2] - v159[0]);
        const Vector v162 = (v159[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v163 = Vector::FusedMultiplyAdd(v159[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v162);
        const Vector v164 = Vector::FusedMultiplyAdd(v159[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v163);
        const Vector v165 = (v164 - v159[3]);
        const Vector v166 = (v159[1] - v159[2]);
        const Vector v167 = (v159[3] - v159[0]);
        const Vector v168 = Vector::FusedMultiplyAdd(v166, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v167);
        const Vector v169 = (v147 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v170 = Vector::FusedMultiplyAdd(v147, v168, v165);
        const Vector v171 = Vector::FusedMultiplyAdd(v147, v170, v160);
        const Vector v172 = Vector::FusedMultiplyAdd(v169, v171, v159[1]);
        const Vector v174 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), input.m_live.m_x, v172);
        const Vector v175 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v174, input.m_live.m_x);
        state.m_processor.m_core.m_diffusion.m_fst.m_history.Push(v175);
        [[maybe_unused]] const auto v176 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v177 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v178 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v179 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v180{};
        for (std::size_t v181 = 0; v181 < 4; ++v181)
        {
            const bool v182 = (v181 == 0);
            bool v183;
            if (v182)
            {
                v183 = true;
            }
            else
            {
                v183 = false;
            }

            const bool v184 = (v183 == true);
            float v193;
            if (v184)
            {
                v193 = v176;
            }
            else
            {
                const bool v185 = (v181 == 1);
                bool v186;
                if (v185)
                {
                    v186 = true;
                }
                else
                {
                    v186 = false;
                }

                const bool v187 = (v186 == true);
                float v192;
                if (v187)
                {
                    v192 = v177;
                }
                else
                {
                    const bool v188 = (v181 == 2);
                    bool v189;
                    if (v188)
                    {
                        v189 = true;
                    }
                    else
                    {
                        v189 = false;
                    }

                    const bool v190 = (v189 == true);
                    float v191;
                    if (v190)
                    {
                        v191 = v178;
                    }
                    else
                    {
                        v191 = v179;
                    }

                    v192 = v191;
                }

                v193 = v192;
            }

            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v180[v181] = v193;
        }

        const Vector v194 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v196 = Vector::IfLess(v180, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v180, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v197 = Vector::IfLess(v180, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v180, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v199 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v196, v197, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v200 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v199);
        const Vector v201 = (v194 * v200);
        const Vector v202 = (-v201);
        const Vector v203 = v202.Floor();
        const Vector v204 = (-v203);
        const Vector v205 = (v204 - v201);
        const std::uint64_t v206 = (static_cast<std::uint64_t>(487ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v207 = Vector::Splat(static_cast<Number>(v206));
        const std::uint64_t v208 = (static_cast<std::uint64_t>(487ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v209 = Vector::Splat(static_cast<Number>(v208));
        const std::uint64_t v210 = (static_cast<std::uint64_t>(487ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v211 = Vector::Splat(static_cast<Number>(v210));
        const std::uint64_t v212 = (static_cast<std::uint64_t>(487ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v213 = Vector::Splat(static_cast<Number>(v212));
        static_assert(Size == 4);
        const Vector v214 = Vector::FromVector(typename Vector::Vector{v207[0], v209[1], v211[2], v213[3]});
        const Vector v215 = (v214 + v204);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v216 = v215.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v217 = state.m_processor.m_core.m_diffusion.m_snd.m_fst.m_history.ReadAgeOffsets(v216, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v218 = (v217[2] - v217[0]);
        const Vector v220 = (v217[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v221 = Vector::FusedMultiplyAdd(v217[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v220);
        const Vector v222 = Vector::FusedMultiplyAdd(v217[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v221);
        const Vector v223 = (v222 - v217[3]);
        const Vector v224 = (v217[1] - v217[2]);
        const Vector v225 = (v217[3] - v217[0]);
        const Vector v226 = Vector::FusedMultiplyAdd(v224, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v225);
        const Vector v227 = (v205 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v228 = Vector::FusedMultiplyAdd(v205, v226, v223);
        const Vector v229 = Vector::FusedMultiplyAdd(v205, v228, v218);
        const Vector v230 = Vector::FusedMultiplyAdd(v227, v229, v217[1]);
        const Vector v232 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v174, v230);
        const Vector v233 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v232, v174);
        state.m_processor.m_core.m_diffusion.m_snd.m_fst.m_history.Push(v233);
        [[maybe_unused]] const auto v234 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v235 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v236 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v237 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v238{};
        for (std::size_t v239 = 0; v239 < 4; ++v239)
        {
            const bool v240 = (v239 == 0);
            bool v241;
            if (v240)
            {
                v241 = true;
            }
            else
            {
                v241 = false;
            }

            const bool v242 = (v241 == true);
            float v251;
            if (v242)
            {
                v251 = v234;
            }
            else
            {
                const bool v243 = (v239 == 1);
                bool v244;
                if (v243)
                {
                    v244 = true;
                }
                else
                {
                    v244 = false;
                }

                const bool v245 = (v244 == true);
                float v250;
                if (v245)
                {
                    v250 = v235;
                }
                else
                {
                    const bool v246 = (v239 == 2);
                    bool v247;
                    if (v246)
                    {
                        v247 = true;
                    }
                    else
                    {
                        v247 = false;
                    }

                    const bool v248 = (v247 == true);
                    float v249;
                    if (v248)
                    {
                        v249 = v236;
                    }
                    else
                    {
                        v249 = v237;
                    }

                    v250 = v249;
                }

                v251 = v250;
            }

            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v238[v239] = v251;
        }

        const Vector v252 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v254 = Vector::IfLess(v238, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v238, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v255 = Vector::IfLess(v238, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v238, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v257 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v254, v255, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v258 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v257);
        const Vector v259 = (v252 * v258);
        const Vector v260 = (-v259);
        const Vector v261 = v260.Floor();
        const Vector v262 = (-v261);
        const Vector v263 = (v262 - v259);
        const std::uint64_t v264 = (static_cast<std::uint64_t>(907ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v265 = Vector::Splat(static_cast<Number>(v264));
        const std::uint64_t v266 = (static_cast<std::uint64_t>(907ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v267 = Vector::Splat(static_cast<Number>(v266));
        const std::uint64_t v268 = (static_cast<std::uint64_t>(907ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v269 = Vector::Splat(static_cast<Number>(v268));
        const std::uint64_t v270 = (static_cast<std::uint64_t>(907ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v271 = Vector::Splat(static_cast<Number>(v270));
        static_assert(Size == 4);
        const Vector v272 = Vector::FromVector(typename Vector::Vector{v265[0], v267[1], v269[2], v271[3]});
        const Vector v273 = (v272 + v262);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v274 = v273.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v275 = state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_fst.m_history.ReadAgeOffsets(v274, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v276 = (v275[2] - v275[0]);
        const Vector v278 = (v275[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v279 = Vector::FusedMultiplyAdd(v275[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v278);
        const Vector v280 = Vector::FusedMultiplyAdd(v275[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v279);
        const Vector v281 = (v280 - v275[3]);
        const Vector v282 = (v275[1] - v275[2]);
        const Vector v283 = (v275[3] - v275[0]);
        const Vector v284 = Vector::FusedMultiplyAdd(v282, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v283);
        const Vector v285 = (v263 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v286 = Vector::FusedMultiplyAdd(v263, v284, v281);
        const Vector v287 = Vector::FusedMultiplyAdd(v263, v286, v276);
        const Vector v288 = Vector::FusedMultiplyAdd(v285, v287, v275[1]);
        const Vector v290 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v232, v288);
        const Vector v291 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v290, v232);
        state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_fst.m_history.Push(v291);
        [[maybe_unused]] const auto v292 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v293 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v294 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v295 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v296{};
        for (std::size_t v297 = 0; v297 < 4; ++v297)
        {
            const bool v298 = (v297 == 0);
            bool v299;
            if (v298)
            {
                v299 = true;
            }
            else
            {
                v299 = false;
            }

            const bool v300 = (v299 == true);
            float v309;
            if (v300)
            {
                v309 = v292;
            }
            else
            {
                const bool v301 = (v297 == 1);
                bool v302;
                if (v301)
                {
                    v302 = true;
                }
                else
                {
                    v302 = false;
                }

                const bool v303 = (v302 == true);
                float v308;
                if (v303)
                {
                    v308 = v293;
                }
                else
                {
                    const bool v304 = (v297 == 2);
                    bool v305;
                    if (v304)
                    {
                        v305 = true;
                    }
                    else
                    {
                        v305 = false;
                    }

                    const bool v306 = (v305 == true);
                    float v307;
                    if (v306)
                    {
                        v307 = v294;
                    }
                    else
                    {
                        v307 = v295;
                    }

                    v308 = v307;
                }

                v309 = v308;
            }

            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v296[v297] = v309;
        }

        const Vector v310 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v312 = Vector::IfLess(v296, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v296, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v313 = Vector::IfLess(v296, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v296, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v315 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v312, v313, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v316 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v315);
        const Vector v317 = (v310 * v316);
        const Vector v318 = (-v317);
        const Vector v319 = v318.Floor();
        const Vector v320 = (-v319);
        const Vector v321 = (v320 - v317);
        const std::uint64_t v322 = (static_cast<std::uint64_t>(1433ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v323 = Vector::Splat(static_cast<Number>(v322));
        const std::uint64_t v324 = (static_cast<std::uint64_t>(1433ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v325 = Vector::Splat(static_cast<Number>(v324));
        const std::uint64_t v326 = (static_cast<std::uint64_t>(1433ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v327 = Vector::Splat(static_cast<Number>(v326));
        const std::uint64_t v328 = (static_cast<std::uint64_t>(1433ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v329 = Vector::Splat(static_cast<Number>(v328));
        static_assert(Size == 4);
        const Vector v330 = Vector::FromVector(typename Vector::Vector{v323[0], v325[1], v327[2], v329[3]});
        const Vector v331 = (v330 + v320);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v332 = v331.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v333 = state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_history.ReadAgeOffsets(v332, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v334 = (v333[2] - v333[0]);
        const Vector v336 = (v333[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v337 = Vector::FusedMultiplyAdd(v333[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v336);
        const Vector v338 = Vector::FusedMultiplyAdd(v333[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v337);
        const Vector v339 = (v338 - v333[3]);
        const Vector v340 = (v333[1] - v333[2]);
        const Vector v341 = (v333[3] - v333[0]);
        const Vector v342 = Vector::FusedMultiplyAdd(v340, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v341);
        const Vector v343 = (v321 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v344 = Vector::FusedMultiplyAdd(v321, v342, v339);
        const Vector v345 = Vector::FusedMultiplyAdd(v321, v344, v334);
        const Vector v346 = Vector::FusedMultiplyAdd(v343, v345, v333[1]);
        const Vector v348 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v290, v346);
        const Vector v349 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v348, v290);
        state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_history.Push(v349);
        [[maybe_unused]] const auto v350 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v351 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v352 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v353 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v354{};
        for (std::size_t v355 = 0; v355 < 4; ++v355)
        {
            const bool v356 = (v355 == 0);
            bool v357;
            if (v356)
            {
                v357 = true;
            }
            else
            {
                v357 = false;
            }

            const bool v358 = (v357 == true);
            float v367;
            if (v358)
            {
                v367 = v350;
            }
            else
            {
                const bool v359 = (v355 == 1);
                bool v360;
                if (v359)
                {
                    v360 = true;
                }
                else
                {
                    v360 = false;
                }

                const bool v361 = (v360 == true);
                float v366;
                if (v361)
                {
                    v366 = v351;
                }
                else
                {
                    const bool v362 = (v355 == 2);
                    bool v363;
                    if (v362)
                    {
                        v363 = true;
                    }
                    else
                    {
                        v363 = false;
                    }

                    const bool v364 = (v363 == true);
                    float v365;
                    if (v364)
                    {
                        v365 = v352;
                    }
                    else
                    {
                        v365 = v353;
                    }

                    v366 = v365;
                }

                v367 = v366;
            }

            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v354[v355] = v367;
        }

        const Vector v368 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v370 = Vector::IfLess(v354, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v354, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v371 = Vector::IfLess(v354, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v354, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v373 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v370, v371, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v374 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v373);
        const Vector v375 = (v368 * v374);
        const Vector v376 = (-v375);
        const Vector v377 = v376.Floor();
        const Vector v378 = (-v377);
        const Vector v379 = (v378 - v375);
        const std::uint64_t v380 = (static_cast<std::uint64_t>(4493ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v381 = Vector::Splat(static_cast<Number>(v380));
        const std::uint64_t v382 = (static_cast<std::uint64_t>(4493ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v383 = Vector::Splat(static_cast<Number>(v382));
        const std::uint64_t v384 = (static_cast<std::uint64_t>(4493ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v385 = Vector::Splat(static_cast<Number>(v384));
        const std::uint64_t v386 = (static_cast<std::uint64_t>(4493ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v387 = Vector::Splat(static_cast<Number>(v386));
        static_assert(Size == 4);
        const Vector v388 = Vector::FromVector(typename Vector::Vector{v381[0], v383[1], v385[2], v387[3]});
        const Vector v389 = (v388 + v378);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v390 = v389.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v391 = state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.ReadAgeOffsets(v390, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v392 = (v391[2] - v391[0]);
        const Vector v394 = (v391[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v395 = Vector::FusedMultiplyAdd(v391[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v394);
        const Vector v396 = Vector::FusedMultiplyAdd(v391[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v395);
        const Vector v397 = (v396 - v391[3]);
        const Vector v398 = (v391[1] - v391[2]);
        const Vector v399 = (v391[3] - v391[0]);
        const Vector v400 = Vector::FusedMultiplyAdd(v398, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v399);
        const Vector v401 = (v379 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v402 = Vector::FusedMultiplyAdd(v379, v400, v397);
        const Vector v403 = Vector::FusedMultiplyAdd(v379, v402, v392);
        const Vector v404 = Vector::FusedMultiplyAdd(v401, v403, v391[1]);
        const Vector v406 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v348, v404);
        const Vector v407 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v406, v348);
        state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Push(v407);
        [[maybe_unused]] const auto v408 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v409 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v410 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v411 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v412{};
        for (std::size_t v413 = 0; v413 < 4; ++v413)
        {
            const bool v414 = (v413 == 0);
            bool v415;
            if (v414)
            {
                v415 = true;
            }
            else
            {
                v415 = false;
            }

            const bool v416 = (v415 == true);
            float v425;
            if (v416)
            {
                v425 = v408;
            }
            else
            {
                const bool v417 = (v413 == 1);
                bool v418;
                if (v417)
                {
                    v418 = true;
                }
                else
                {
                    v418 = false;
                }

                const bool v419 = (v418 == true);
                float v424;
                if (v419)
                {
                    v424 = v409;
                }
                else
                {
                    const bool v420 = (v413 == 2);
                    bool v421;
                    if (v420)
                    {
                        v421 = true;
                    }
                    else
                    {
                        v421 = false;
                    }

                    const bool v422 = (v421 == true);
                    float v423;
                    if (v422)
                    {
                        v423 = v410;
                    }
                    else
                    {
                        v423 = v411;
                    }

                    v424 = v423;
                }

                v425 = v424;
            }

            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v412[v413] = v425;
        }

        const Vector v426 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v428 = Vector::IfLess(v412, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v412, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v429 = Vector::IfLess(v412, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v412, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v431 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v428, v429, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v432 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v431);
        const Vector v433 = (v426 * v432);
        const Vector v434 = (-v433);
        const Vector v435 = v434.Floor();
        const Vector v436 = (-v435);
        const Vector v437 = (v436 - v433);
        const std::uint64_t v438 = (static_cast<std::uint64_t>(6899ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v439 = Vector::Splat(static_cast<Number>(v438));
        const std::uint64_t v440 = (static_cast<std::uint64_t>(6899ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v441 = Vector::Splat(static_cast<Number>(v440));
        const std::uint64_t v442 = (static_cast<std::uint64_t>(6899ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v443 = Vector::Splat(static_cast<Number>(v442));
        const std::uint64_t v444 = (static_cast<std::uint64_t>(6899ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v445 = Vector::Splat(static_cast<Number>(v444));
        static_assert(Size == 4);
        const Vector v446 = Vector::FromVector(typename Vector::Vector{v439[0], v441[1], v443[2], v445[3]});
        const Vector v447 = (v446 + v436);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v448 = v447.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v449 = state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.ReadAgeOffsets(v448, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v450 = (v449[2] - v449[0]);
        const Vector v452 = (v449[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v453 = Vector::FusedMultiplyAdd(v449[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v452);
        const Vector v454 = Vector::FusedMultiplyAdd(v449[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v453);
        const Vector v455 = (v454 - v449[3]);
        const Vector v456 = (v449[1] - v449[2]);
        const Vector v457 = (v449[3] - v449[0]);
        const Vector v458 = Vector::FusedMultiplyAdd(v456, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v457);
        const Vector v459 = (v437 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v460 = Vector::FusedMultiplyAdd(v437, v458, v455);
        const Vector v461 = Vector::FusedMultiplyAdd(v437, v460, v450);
        const Vector v462 = Vector::FusedMultiplyAdd(v459, v461, v449[1]);
        const Vector v464 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v406, v462);
        const Vector v465 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v464, v406);
        state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Push(v465);
        [[maybe_unused]] const auto v466 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v467 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v468 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v469 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v470{};
        for (std::size_t v471 = 0; v471 < 4; ++v471)
        {
            const bool v472 = (v471 == 0);
            bool v473;
            if (v472)
            {
                v473 = true;
            }
            else
            {
                v473 = false;
            }

            const bool v474 = (v473 == true);
            float v483;
            if (v474)
            {
                v483 = v466;
            }
            else
            {
                const bool v475 = (v471 == 1);
                bool v476;
                if (v475)
                {
                    v476 = true;
                }
                else
                {
                    v476 = false;
                }

                const bool v477 = (v476 == true);
                float v482;
                if (v477)
                {
                    v482 = v467;
                }
                else
                {
                    const bool v478 = (v471 == 2);
                    bool v479;
                    if (v478)
                    {
                        v479 = true;
                    }
                    else
                    {
                        v479 = false;
                    }

                    const bool v480 = (v479 == true);
                    float v481;
                    if (v480)
                    {
                        v481 = v468;
                    }
                    else
                    {
                        v481 = v469;
                    }

                    v482 = v481;
                }

                v483 = v482;
            }

            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v470[v471] = v483;
        }

        const Vector v484 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v486 = Vector::IfLess(v470, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v470, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v487 = Vector::IfLess(v470, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v470, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v489 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v486, v487, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v490 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v489);
        const Vector v491 = (v484 * v490);
        const Vector v492 = (-v491);
        const Vector v493 = v492.Floor();
        const Vector v494 = (-v493);
        const Vector v495 = (v494 - v491);
        const std::uint64_t v496 = (static_cast<std::uint64_t>(9811ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v497 = Vector::Splat(static_cast<Number>(v496));
        const std::uint64_t v498 = (static_cast<std::uint64_t>(9811ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v499 = Vector::Splat(static_cast<Number>(v498));
        const std::uint64_t v500 = (static_cast<std::uint64_t>(9811ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v501 = Vector::Splat(static_cast<Number>(v500));
        const std::uint64_t v502 = (static_cast<std::uint64_t>(9811ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v503 = Vector::Splat(static_cast<Number>(v502));
        static_assert(Size == 4);
        const Vector v504 = Vector::FromVector(typename Vector::Vector{v497[0], v499[1], v501[2], v503[3]});
        const Vector v505 = (v504 + v494);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v506 = v505.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v507 = state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.ReadAgeOffsets(v506, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v508 = (v507[2] - v507[0]);
        const Vector v510 = (v507[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v511 = Vector::FusedMultiplyAdd(v507[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v510);
        const Vector v512 = Vector::FusedMultiplyAdd(v507[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v511);
        const Vector v513 = (v512 - v507[3]);
        const Vector v514 = (v507[1] - v507[2]);
        const Vector v515 = (v507[3] - v507[0]);
        const Vector v516 = Vector::FusedMultiplyAdd(v514, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v515);
        const Vector v517 = (v495 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v518 = Vector::FusedMultiplyAdd(v495, v516, v513);
        const Vector v519 = Vector::FusedMultiplyAdd(v495, v518, v508);
        const Vector v520 = Vector::FusedMultiplyAdd(v517, v519, v507[1]);
        const Vector v522 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v464, v520);
        const Vector v523 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v522, v464);
        state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Push(v523);
        [[maybe_unused]] const auto v524 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v525 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v526 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v527 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v528{};
        for (std::size_t v529 = 0; v529 < 4; ++v529)
        {
            const bool v530 = (v529 == 0);
            bool v531;
            if (v530)
            {
                v531 = true;
            }
            else
            {
                v531 = false;
            }

            const bool v532 = (v531 == true);
            float v541;
            if (v532)
            {
                v541 = v524;
            }
            else
            {
                const bool v533 = (v529 == 1);
                bool v534;
                if (v533)
                {
                    v534 = true;
                }
                else
                {
                    v534 = false;
                }

                const bool v535 = (v534 == true);
                float v540;
                if (v535)
                {
                    v540 = v525;
                }
                else
                {
                    const bool v536 = (v529 == 2);
                    bool v537;
                    if (v536)
                    {
                        v537 = true;
                    }
                    else
                    {
                        v537 = false;
                    }

                    const bool v538 = (v537 == true);
                    float v539;
                    if (v538)
                    {
                        v539 = v526;
                    }
                    else
                    {
                        v539 = v527;
                    }

                    v540 = v539;
                }

                v541 = v540;
            }

            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v528[v529] = v541;
        }

        const Vector v542 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v544 = Vector::IfLess(v528, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v528, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v545 = Vector::IfLess(v528, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v528, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v547 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v544, v545, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v548 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v547);
        const Vector v549 = (v542 * v548);
        const Vector v550 = (-v549);
        const Vector v551 = v550.Floor();
        const Vector v552 = (-v551);
        const Vector v553 = (v552 - v549);
        const std::uint64_t v554 = (static_cast<std::uint64_t>(14033ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v555 = Vector::Splat(static_cast<Number>(v554));
        const std::uint64_t v556 = (static_cast<std::uint64_t>(14033ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v557 = Vector::Splat(static_cast<Number>(v556));
        const std::uint64_t v558 = (static_cast<std::uint64_t>(14033ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v559 = Vector::Splat(static_cast<Number>(v558));
        const std::uint64_t v560 = (static_cast<std::uint64_t>(14033ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v561 = Vector::Splat(static_cast<Number>(v560));
        static_assert(Size == 4);
        const Vector v562 = Vector::FromVector(typename Vector::Vector{v555[0], v557[1], v559[2], v561[3]});
        const Vector v563 = (v562 + v552);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v564 = v563.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v565 = state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.ReadAgeOffsets(v564, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v566 = (v565[2] - v565[0]);
        const Vector v568 = (v565[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v569 = Vector::FusedMultiplyAdd(v565[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v568);
        const Vector v570 = Vector::FusedMultiplyAdd(v565[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v569);
        const Vector v571 = (v570 - v565[3]);
        const Vector v572 = (v565[1] - v565[2]);
        const Vector v573 = (v565[3] - v565[0]);
        const Vector v574 = Vector::FusedMultiplyAdd(v572, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v573);
        const Vector v575 = (v553 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v576 = Vector::FusedMultiplyAdd(v553, v574, v571);
        const Vector v577 = Vector::FusedMultiplyAdd(v553, v576, v566);
        const Vector v578 = Vector::FusedMultiplyAdd(v575, v577, v565[1]);
        const Vector v580 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v522, v578);
        const Vector v581 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v580, v522);
        state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Push(v581);
        const Vector v582 = state.m_processor.m_core.m_wet;
        const Vector v583 = state.m_processor.m_core.m_settings.m_feedback;
        const Vector v584 = (v582 * v583);
        const Vector v585 = (v580 + v584);
        state.m_processor.m_core.m_delay.Push(v585);
        const Vector v586 = state.m_processor.m_core.m_settings.m_delaySamples;
        const Vector v587 = (-v586);
        const Vector v588 = v587.Floor();
        const Vector v589 = (-v588);
        const Vector v590 = (v589 - v586);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v591 = v589.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v592 = state.m_processor.m_core.m_delay.ReadAgeOffsets(v591, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v593 = (v592[2] - v592[0]);
        const Vector v595 = (v592[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v596 = Vector::FusedMultiplyAdd(v592[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v595);
        const Vector v597 = Vector::FusedMultiplyAdd(v592[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v596);
        const Vector v598 = (v597 - v592[3]);
        const Vector v599 = (v592[1] - v592[2]);
        const Vector v600 = (v592[3] - v592[0]);
        const Vector v601 = Vector::FusedMultiplyAdd(v599, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v600);
        const Vector v602 = (v590 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v603 = Vector::FusedMultiplyAdd(v590, v601, v598);
        const Vector v604 = Vector::FusedMultiplyAdd(v590, v603, v593);
        const Vector v605 = Vector::FusedMultiplyAdd(v602, v604, v592[1]);
        static_assert(Size == 4);
        const Vector v607 = Vector::Splat(v605[0]);
        const Vector v608 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb9611ap-24f : 0x172c234f72c235p-53)) * v607);
        static_assert(Size == 4);
        const Vector v610 = Vector::Splat(v605[1]);
        const Vector v611 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb08d3ep-24f : 0x1611a7b9611a7cp-53)) * v610);
        const Vector v612 = (v608 - v611);
        static_assert(Size == 4);
        const Vector v614 = Vector::Splat(v605[0]);
        const Vector v615 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb08d3ep-24f : 0x1611a7b9611a7cp-53)) * v614);
        static_assert(Size == 4);
        const Vector v617 = Vector::Splat(v605[1]);
        const Vector v618 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb9611ap-24f : 0x172c234f72c235p-53)) * v617);
        const Vector v619 = (v615 + v618);
        static_assert(Size == 4);
        const Vector v621 = Vector::Splat(v605[2]);
        const Vector v622 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd95bc6p-24f : 0x1b2b78c13521d0p-53)) * v621);
        static_assert(Size == 4);
        const Vector v624 = Vector::Splat(v605[3]);
        const Vector v625 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x873ecbp-24f : 0x10e7d95bc609a9p-53)) * v624);
        const Vector v626 = (v622 - v625);
        static_assert(Size == 4);
        const Vector v628 = Vector::Splat(v605[2]);
        const Vector v629 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x873ecbp-24f : 0x10e7d95bc609a9p-53)) * v628);
        static_assert(Size == 4);
        const Vector v631 = Vector::Splat(v605[3]);
        const Vector v632 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd95bc6p-24f : 0x1b2b78c13521d0p-53)) * v631);
        const Vector v633 = (v629 + v632);
        const Vector v635 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc0e070p-24f : 0x181c0e070381c1p-53)) * v612);
        const Vector v638 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa8542ap-24f : -0x150a8542a150a8p-53)) * v626);
        const Vector v639 = (v635 - v638);
        const Vector v642 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa8542ap-24f : -0x150a8542a150a8p-53)) * v612);
        const Vector v644 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc0e070p-24f : 0x181c0e070381c1p-53)) * v626);
        const Vector v645 = (v642 + v644);
        const Vector v647 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xab8be0p-24f : 0x15717c0a8e83f5p-53)) * v619);
        const Vector v649 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xbe0547p-24f : 0x17c0a8e83f5718p-53)) * v633);
        const Vector v650 = (v647 - v649);
        const Vector v652 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xbe0547p-24f : 0x17c0a8e83f5718p-53)) * v619);
        const Vector v654 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xab8be0p-24f : 0x15717c0a8e83f5p-53)) * v633);
        const Vector v655 = (v652 + v654);
        static_assert(Size == 4);
        const Vector v656 = Vector::FromVector(typename Vector::Vector{v639[0], v650[1], v645[2], v655[3]});
        [[maybe_unused]] const auto v657 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_first.m_clock.m_lane0);
        [[maybe_unused]] const auto v658 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_first.m_clock.m_lane1);
        [[maybe_unused]] const auto v659 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_first.m_clock.m_lane2);
        [[maybe_unused]] const auto v660 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_first.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v661{};
        for (std::size_t v662 = 0; v662 < 4; ++v662)
        {
            const bool v663 = (v662 == 0);
            bool v664;
            if (v663)
            {
                v664 = true;
            }
            else
            {
                v664 = false;
            }

            const bool v665 = (v664 == true);
            float v674;
            if (v665)
            {
                v674 = v657;
            }
            else
            {
                const bool v666 = (v662 == 1);
                bool v667;
                if (v666)
                {
                    v667 = true;
                }
                else
                {
                    v667 = false;
                }

                const bool v668 = (v667 == true);
                float v673;
                if (v668)
                {
                    v673 = v658;
                }
                else
                {
                    const bool v669 = (v662 == 2);
                    bool v670;
                    if (v669)
                    {
                        v670 = true;
                    }
                    else
                    {
                        v670 = false;
                    }

                    const bool v671 = (v670 == true);
                    float v672;
                    if (v671)
                    {
                        v672 = v659;
                    }
                    else
                    {
                        v672 = v660;
                    }

                    v673 = v672;
                }

                v674 = v673;
            }

            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v661[v662] = v674;
        }

        const Vector v675 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v677 = Vector::IfLess(v661, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v661, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v678 = Vector::IfLess(v661, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v661, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v680 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v677, v678, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v681 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v680);
        const Vector v682 = (v675 * v681);
        const Vector v683 = (-v682);
        const Vector v684 = v683.Floor();
        const Vector v685 = (-v684);
        const Vector v686 = (v685 - v682);
        const std::uint64_t v687 = (static_cast<std::uint64_t>(2039ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v688 = Vector::Splat(static_cast<Number>(v687));
        const std::uint64_t v689 = (static_cast<std::uint64_t>(3719ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v690 = Vector::Splat(static_cast<Number>(v689));
        const std::uint64_t v691 = (static_cast<std::uint64_t>(6359ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v692 = Vector::Splat(static_cast<Number>(v691));
        const std::uint64_t v693 = (static_cast<std::uint64_t>(2753ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v694 = Vector::Splat(static_cast<Number>(v693));
        static_assert(Size == 4);
        const Vector v695 = Vector::FromVector(typename Vector::Vector{v688[0], v690[1], v692[2], v694[3]});
        const Vector v696 = (v695 + v685);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v697 = v696.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v698 = state.m_processor.m_core.m_first.m_history.ReadAgeOffsets(v697, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v699 = (v698[2] - v698[0]);
        const Vector v701 = (v698[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v702 = Vector::FusedMultiplyAdd(v698[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v701);
        const Vector v703 = Vector::FusedMultiplyAdd(v698[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v702);
        const Vector v704 = (v703 - v698[3]);
        const Vector v705 = (v698[1] - v698[2]);
        const Vector v706 = (v698[3] - v698[0]);
        const Vector v707 = Vector::FusedMultiplyAdd(v705, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v706);
        const Vector v708 = (v686 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v709 = Vector::FusedMultiplyAdd(v686, v707, v704);
        const Vector v710 = Vector::FusedMultiplyAdd(v686, v709, v699);
        const Vector v711 = Vector::FusedMultiplyAdd(v708, v710, v698[1]);
        const Vector v713 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v656, v711);
        const Vector v714 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v713, v656);
        state.m_processor.m_core.m_first.m_history.Push(v714);
        const Vector v715 = state.m_processor.m_core.m_settings.m_saturatorGain;
        const Vector v716 = (v713 * v715);
        const Vector v717 = (v716 * v716);
        const Vector v718 = (v716 * (v717 + Vector::Splat(27)));
        const Vector v719 = Vector::FusedMultiplyAdd(v716 * Vector::Splat(9), v716, Vector::Splat(27));
        const Vector v720 = (v718 / v719);
        const Vector v721 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v720));
        const Vector v722 = (v721 - state.m_processor.m_core.m_damping.m_highPass.m_lowPass.m_s);
        const Vector v723 = Vector::FusedMultiplyAdd(v722, state.m_processor.m_core.m_damping.m_highPass.m_lowPass.m_G, state.m_processor.m_core.m_damping.m_highPass.m_lowPass.m_s);
        const Vector v724 = Vector::FusedMultiplyAdd(v722, state.m_processor.m_core.m_damping.m_highPass.m_lowPass.m_G, v723);
        const Vector v725 = (v713 * v715);
        const Vector v726 = (v725 * v725);
        const Vector v727 = (v725 * (v726 + Vector::Splat(27)));
        const Vector v728 = Vector::FusedMultiplyAdd(v725 * Vector::Splat(9), v725, Vector::Splat(27));
        const Vector v729 = (v727 / v728);
        const Vector v730 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v729));
        const Vector v731 = (v730 - v723);
        const Vector v732 = (v731 - state.m_processor.m_core.m_damping.m_lowPass.m_s);
        const Vector v733 = Vector::FusedMultiplyAdd(v732, state.m_processor.m_core.m_damping.m_lowPass.m_G, state.m_processor.m_core.m_damping.m_lowPass.m_s);
        const Vector v734 = Vector::FusedMultiplyAdd(v732, state.m_processor.m_core.m_damping.m_lowPass.m_G, v733);
        state.m_processor.m_core.m_damping.m_highPass.m_lowPass.m_s = v724;
        state.m_processor.m_core.m_damping.m_lowPass.m_s = v734;
        [[maybe_unused]] const auto v735 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_second.m_clock.m_lane0);
        [[maybe_unused]] const auto v736 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_second.m_clock.m_lane1);
        [[maybe_unused]] const auto v737 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_second.m_clock.m_lane2);
        [[maybe_unused]] const auto v738 = WanderingRandomLFOFramed32::Process(state.m_processor.m_core.m_second.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v739{};
        for (std::size_t v740 = 0; v740 < 4; ++v740)
        {
            const bool v741 = (v740 == 0);
            bool v742;
            if (v741)
            {
                v742 = true;
            }
            else
            {
                v742 = false;
            }

            const bool v743 = (v742 == true);
            float v752;
            if (v743)
            {
                v752 = v735;
            }
            else
            {
                const bool v744 = (v740 == 1);
                bool v745;
                if (v744)
                {
                    v745 = true;
                }
                else
                {
                    v745 = false;
                }

                const bool v746 = (v745 == true);
                float v751;
                if (v746)
                {
                    v751 = v736;
                }
                else
                {
                    const bool v747 = (v740 == 2);
                    bool v748;
                    if (v747)
                    {
                        v748 = true;
                    }
                    else
                    {
                        v748 = false;
                    }

                    const bool v749 = (v748 == true);
                    float v750;
                    if (v749)
                    {
                        v750 = v737;
                    }
                    else
                    {
                        v750 = v738;
                    }

                    v751 = v750;
                }

                v752 = v751;
            }

            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v739[v740] = v752;
        }

        const Vector v753 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v755 = Vector::IfLess(v739, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v739, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v756 = Vector::IfLess(v739, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v739, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v758 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v755, v756, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v759 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v758);
        const Vector v760 = (v753 * v759);
        const Vector v761 = (-v760);
        const Vector v762 = v761.Floor();
        const Vector v763 = (-v762);
        const Vector v764 = (v763 - v760);
        const std::uint64_t v765 = (static_cast<std::uint64_t>(11923ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v766 = Vector::Splat(static_cast<Number>(v765));
        const std::uint64_t v767 = (static_cast<std::uint64_t>(16879ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v768 = Vector::Splat(static_cast<Number>(v767));
        const std::uint64_t v769 = (static_cast<std::uint64_t>(9041ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v770 = Vector::Splat(static_cast<Number>(v769));
        const std::uint64_t v771 = (static_cast<std::uint64_t>(23447ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v772 = Vector::Splat(static_cast<Number>(v771));
        static_assert(Size == 4);
        const Vector v773 = Vector::FromVector(typename Vector::Vector{v766[0], v768[1], v770[2], v772[3]});
        const Vector v774 = (v773 + v763);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v775 = v774.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v776 = state.m_processor.m_core.m_second.m_history.ReadAgeOffsets(v775, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v777 = (v776[2] - v776[0]);
        const Vector v779 = (v776[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v780 = Vector::FusedMultiplyAdd(v776[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v779);
        const Vector v781 = Vector::FusedMultiplyAdd(v776[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v780);
        const Vector v782 = (v781 - v776[3]);
        const Vector v783 = (v776[1] - v776[2]);
        const Vector v784 = (v776[3] - v776[0]);
        const Vector v785 = Vector::FusedMultiplyAdd(v783, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v784);
        const Vector v786 = (v764 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v787 = Vector::FusedMultiplyAdd(v764, v785, v782);
        const Vector v788 = Vector::FusedMultiplyAdd(v764, v787, v777);
        const Vector v789 = Vector::FusedMultiplyAdd(v786, v788, v776[1]);
        const Vector v791 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v733, v789);
        const Vector v792 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v791, v733);
        state.m_processor.m_core.m_second.m_history.Push(v792);
        state.m_processor.m_core.m_wet = v791;
        return v791;
    }

};
