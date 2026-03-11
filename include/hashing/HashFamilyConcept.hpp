#pragma once

#include <concepts>
#include <cstddef>
#include <vector>

#include "HashFunctionConcept.hpp"

template<typename H, typename Key>
concept HashFamilyConcept = requires(const H& family, const Key& key, uint seed)
{
    typename H::hash_type;
    
    { family.constructFunctions(std::vector<uint>{}) } -> std::same_as<std::vector<typename H::hash_type>>;
    { family.constructFunction(seed) } -> HashFunctionConcept<Key>;
};