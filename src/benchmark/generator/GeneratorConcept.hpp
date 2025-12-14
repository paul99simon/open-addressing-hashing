#pragma once

#include <concepts>
#include <type_traits>

#include "NumericConcept.hpp"

template<typename Generator, typename KeyType>
concept GeneratorConcept = Numeric<KeyType> && requires (Generator g) {
    { g.nextKey() } -> std::convertible_to<KeyType>;
};
