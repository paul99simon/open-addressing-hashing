#pragma once

#include <cstddef>

namespace oah
{
    template <int c1 = 0, int c2 = 1>
    struct PrimeQuadraticProbing
    {
        size_t operator()(size_t h, size_t i, size_t capacity) const
        {
            return (h + c1 * i + c2 * i * i) % capacity;
        }
    };

    struct PowerOfTwoQuadraticProbing
    {
        size_t operator()(size_t h, size_t i, size_t capacity) const
        {
            return (h + ( (i * (i +1)) >> 1 )) & (capacity - 1);
        }
    };
}