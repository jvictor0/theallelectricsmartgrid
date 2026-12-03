#pragma once

#include <atomic>
#include <cstdint>
#include <random>

struct RandomStream
{
    uint64_t m_seed;
};

inline std::atomic<uint64_t>& RandomSeedCounter()
{
    static std::atomic<uint64_t> nextSeed{[]
    {
        std::random_device entropy;
        return (static_cast<uint64_t>(entropy()) << 32) ^ static_cast<uint64_t>(entropy());
    }()};
    return nextSeed;
}

// A reverb uses offsets 1 through 58 within its seed block.
//
inline uint64_t NextRandomSeed()
{
    return RandomSeedCounter().fetch_add(64, std::memory_order_relaxed);
}
