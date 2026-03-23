#pragma once

#include<concepts>
#include<cstddef>
#include <array>

namespace oah::rehash_strategies
{
    template<typename AccessType>
    concept RehashAccessConcept = requires (
        AccessType& access,
        typename AccessType::entry_type& entry,
        typename AccessType::bucket_type* array,
        size_t capacity
    )
    {
        typename AccessType::resize_strategy;
        typename AccessType::entry_type;
        typename AccessType::bucket_type;
        typename AccessType::bucketState;

        {access.insert(entry)} -> std::same_as<size_t>;
        {access.getCapacity()} -> std::same_as<size_t>;
        {access.getArray()} -> std::same_as<typename AccessType::bucket_type*>;
        {access.replaceArray(array, capacity)} -> std::same_as<void>;
    };
}