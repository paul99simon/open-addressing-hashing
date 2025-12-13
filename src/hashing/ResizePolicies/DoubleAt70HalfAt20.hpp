#pragma once

#include "ResizePolicyConcept.hpp"
#include <algorithm>

template<size_t MIN_CAPACITY>
struct DoubleAt70HalfAt20
{

    static bool needsResize(size_t m, size_t n)
    {
        if(m * 100 / n >= 70) return true;
        if(n == MIN_CAPACITY) return false;
        if(m * 100 / n <= 20) return true;
        return false;
    }

    static size_t newCapacity(size_t m, size_t n)
    {
        if(m * 100 / n >= 70) return 2 * n;
        if(m * 100 / n <= 20) return std::max(n / 2, MIN_CAPACITY);
        return n;
    }
};