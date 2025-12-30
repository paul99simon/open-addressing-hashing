#pragma once

#include <concepts>
#include <cstddef>

enum ResizeNeeds{INCREASE, DECREASE, NO_NEED};

template<typename ResizePolicy>
concept ResizePolicyConcept = requires(size_t m, size_t n)
{
    { ResizePolicy::needsResize(m, n) } -> std::same_as<ResizeNeeds>;
    { ResizePolicy::increase(n) } -> std::same_as<size_t>;
    { ResizePolicy::decrease(n) } -> std::same_as<size_t>;
};
