#pragma once

#include <concepts>
#include <cstddef>

template<typename ResizePolicy>
concept ResizePolicyConcept = requires(size_t m, size_t n) {
    { ResizePolicy::needsResize(m, n) } -> std::same_as<bool>;
    { ResizePolicy::newCapacity(m, n) } -> std::same_as<size_t>;
};
