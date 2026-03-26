#pragma once

#include <cstddef>

namespace oah::probing_strategies
{
    template <int c1 = 0, int c2 = 1>
    struct QuadraticProbing
    {
        size_t operator()(size_t h, size_t i, size_t size) const
        {
            return (h + c1 * i + c2 * i * i) % size;
        }
    };
}