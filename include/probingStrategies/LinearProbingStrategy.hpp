#pragma once

#include <cstddef>

template <int c1 = 1>
struct LinearProbing
{
    size_t operator()(size_t h, size_t i, size_t size) const
    {
        return (h + c1 * i) % size;
    }
};