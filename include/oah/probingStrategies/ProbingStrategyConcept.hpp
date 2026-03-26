#pragma once

#include <concepts>
#include <cstddef>

namespace oah::probing_strategies
{
    template <typename T>
    concept ProbingStrategyConcept = requires(T a, size_t h, size_t i, size_t n)
    {
        { a(h, i, n) } -> std::convertible_to<size_t>;
    };
}