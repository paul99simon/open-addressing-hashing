#pragma once

#include <concepts>
#include <cstddef>

template<typename Policy>
concept ResizePolicyConcept = requires(size_t m, size_t n) {
    { Policy::needsResize(m, n) } -> std::convertible_to<bool>;
    { Policy::newCapacity(m, n) } -> std::convertible_to<size_t>;
};
