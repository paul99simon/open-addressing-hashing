#pragma once

#include <cstddef>

struct LinearProbing
{
    size_t operator()(size_t h, size_t i, size_t size) const
    {
        return (h + i) % size;
    }
};