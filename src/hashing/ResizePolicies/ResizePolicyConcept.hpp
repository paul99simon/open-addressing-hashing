#pragma once

#include <concepts>
#include <cstddef>

template<typename ResizePolicy>
concept ResizePolicyConcept = requires(size_t m, size_t n) {
    { ResizePolicy::needsResize(m, n) } -> std::convertible_to<bool>;
    { ResizePolicy::newCapacity(m, n) } -> std::convertible_to<size_t>;
};
