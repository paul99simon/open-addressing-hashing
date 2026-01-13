#pragma once

#include<concepts>
#include<cstddef>
#include <array>

template<typename AccessType>
concept CuckooAccessConcept = requires (
    AccessType& access,
    size_t i,
    size_t k,
    typename AccessType::entry_type& entry
)
{
    typename AccessType::entry_type;
    typename AccessType::hashFunction_type;
    typename AccessType::resizePolicy_type;
    {AccessType::arity} -> std::convertible_to<size_t>;

    {access.getCapacity()} -> std::same_as<size_t>;
    {access.getSize()} -> std::convertible_to<size_t>;
    {access.getTableSize(i)} -> std::convertible_to<size_t>;
    {access.getHashFunctions()} -> std::same_as<std::array<typename AccessType::hashFunction_type, AccessType::arity>>;
    {access.isEmpty(i, k)} -> std::same_as<bool>;
    {access.getEntry(i, k)} -> std::same_as<typename AccessType::entry_type*>;
    {access.placeEntry(i, k, entry)} -> std::convertible_to<size_t>;
    {access.reHash()} -> std::same_as<void>;
};