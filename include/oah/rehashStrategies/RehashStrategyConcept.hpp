#pragma once

#include <concepts>
#include <cstddef>

#include "oah/rehashStrategies/RehashAccessConcept.hpp"

namespace oah::rehash_strategies
{
    template<typename Strategy, typename AccessType>
    concept is_rehash_strategy =
        is_rehash_access<AccessType> &&
        requires (
            Strategy& strategy,
            AccessType& access,
            size_t newCapacity
        )
    {
        {Strategy:: template rehash(access, newCapacity)} -> std::same_as<void>;
    };
}