#pragma once

#include <concepts>
#include <cstddef>

template <typename T>
concept ProbingPolicyConcept = requires(T a, size_t h, size_t i, size_t n)
{
    { a(h, i, n) } -> std::convertible_to<size_t>;
};