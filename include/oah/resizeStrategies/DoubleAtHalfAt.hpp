#pragma once

#include <algorithm>

#include "oah/resizeStrategies/ResizeStrategyConcept.hpp"

namespace oah::resize_strategies
{
    template<size_t MIN_CAPACITY, size_t Half = 20, size_t Double = 70>
    struct DoubleAtHalfAt
    {
        static ResizeNeeds needsResize(size_t m, size_t n)
        {
            if(m * 100 / n >= 70) return ResizeNeeds::INCREASE;
            if(n == MIN_CAPACITY) return ResizeNeeds::NO_NEED;
            if(m * 100 / n <= 20) return ResizeNeeds::DECREASE;
            return ResizeNeeds::NO_NEED;
        }

        static size_t increase(size_t n)
        {
            return 2 * n;
        }

        static size_t decrease(size_t n)
        {
            return n / 2;
        }
    };
}