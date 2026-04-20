#pragma once

#include <cstddef>
#include <cstdint>

namespace oah
{
    template<size_t H = 7>
    struct PrimeDoubleProbing
    {
        size_t operator()(size_t hash, size_t i, size_t capacity) const
        {
            size_t hash2 = H - (hash % H);
            return (hash + i * hash2) % capacity;
        }
    }; 

    struct PowerOfTwoDoubleProbing
    {
        size_t operator()(size_t hash, size_t i, size_t capacity) const
        {
            size_t step = ((hash >> 32) ^ hash) | 1;
            return (hash + i * step) & (capacity - 1);
        }
    };
}