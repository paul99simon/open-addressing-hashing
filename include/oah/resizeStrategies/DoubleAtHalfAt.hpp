#pragma once

#include <algorithm>


namespace oah
{
    template<size_t MIN_CAPACITY, size_t Half = 20, size_t Double = 70>
    struct DoubleAtHalfAt
    {
        static ResizeNeeds needsResize(size_t m, size_t n)
        {
            if(m * 100 / n >= Double) return ResizeNeeds::INCREASE;
            if(n == MIN_CAPACITY) return ResizeNeeds::NO_NEED;
            if(m * 100 / n <= Half) return ResizeNeeds::DECREASE;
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