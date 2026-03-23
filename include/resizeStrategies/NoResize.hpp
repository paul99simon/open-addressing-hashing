#pragma once

#include <cstddef>

#include "ResizeStrategyConcept.hpp"

namespace oah::resize_strategies
{
    struct NoResize
    {
        static ResizeNeeds needsResize(size_t m, size_t n)
        {
            return ResizeNeeds::NO_NEED;
        }

        static size_t increase(size_t n)
        {
            return ResizeNeeds::NO_NEED;
        }

        static size_t decrease(size_t n)
        {
            return ResizeNeeds::NO_NEED;
        }
    };
}