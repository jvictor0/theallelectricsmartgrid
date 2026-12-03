#pragma once

#include <array>
#include <atomic>
#include <cstddef>

template<typename Value>
struct AtomicCell : std::atomic<Value>
{
    static_assert(std::atomic<Value>::is_always_lock_free);
    using std::atomic<Value>::operator=;

    AtomicCell() noexcept : std::atomic<Value>(Value{})
    {
    }

    explicit AtomicCell(Value value) noexcept : std::atomic<Value>(value)
    {
    }
};

template<typename Value, std::size_t Capacity>
using AtomicBuffer = std::array<AtomicCell<Value>, Capacity>;
