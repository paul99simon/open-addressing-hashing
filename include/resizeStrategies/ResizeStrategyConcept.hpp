#pragma once

#include <concepts>
#include <cstddef>

namespace oah::resize_strategies
{
    enum ResizeNeeds{INCREASE, DECREASE, NO_NEED};

    template<typename ResizeStrategy>
    concept ResizeStrategyConcept = requires(size_t m, size_t n)
    {
        { ResizeStrategy::needsResize(m, n) } -> std::same_as<ResizeNeeds>;
        { ResizeStrategy::increase(n) } -> std::same_as<size_t>;
        { ResizeStrategy::decrease(n) } -> std::same_as<size_t>;
    };
}