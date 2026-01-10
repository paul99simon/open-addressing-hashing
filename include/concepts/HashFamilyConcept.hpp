#pragma once

#include <concepts>
#include <cstddef>
#include <array>

#include "HashFunctionConcept.hpp"

template<typename H, typename Key>
concept HashFamilyConcept = requires(const H& family, const Key& key, uint seed)
{
    typename H::hash_type;
    { H::num_hashes } -> std::convertible_to<std::size_t>;
    
    { family.constructFunctions(std::array<uint, H::num_hashes>{}) } -> std::same_as<std::array<typename H::hash_type, H::num_hashes>>;
    { family.constructFunction(seed) } -> HashFunctionConcept<Key>;
};