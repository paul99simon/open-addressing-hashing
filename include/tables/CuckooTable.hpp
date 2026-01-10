#pragma once

#include <cstddef>
#include <optional>
#include <algorithm>

#include "concepts/FamilyConcept.hpp"
#include "concepts/HashFunctionConcept.hpp"
#include "concepts/ResizePolicyConcept.hpp"

#include "resizePolicies/NoResize.hpp"

template<
    typename Key,
    typename Value = void,
    size_t   NumHashFunctions = 2,
    typename HashFamily = std::hash<Key>,
    typename ResizePolicy = NoResize>
requires
    std::equality_comparable<Key> &&
    HashFunctionConcept<HashFamily, Key> &&
    ResizePolicyConcept<ResizePolicy>
class CuckooTable
{

};
