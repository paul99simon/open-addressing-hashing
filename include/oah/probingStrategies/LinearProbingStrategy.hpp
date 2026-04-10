#pragma once

#include <cstddef>

namespace oah
{
    struct LinearProbing
    {
        size_t operator()(size_t h, size_t i, size_t capacity) const
        {
            return (h + i) % capacity;
        }
    };
}