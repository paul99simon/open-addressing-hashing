#pragma once

#include "ResizePolicyConcept.hpp"

struct NoResize
{
    static bool needsResize(size_t m, size_t n)
    {
        return false;
    }

    static size_t newCapacity(size_t m, size_t n)
    {
        return n;
    }
};