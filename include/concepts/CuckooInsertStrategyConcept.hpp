#pragma once

#include <concepts>
#include <cstddef>

#include "CuckooInsertAccessConcept.hpp"

template<typename Strategy, typename AccessType>
concept CuckooInsertStrategyConcept =
    CuckooAccessConcept<AccessType> &&
    requires (
        Strategy& strategy,
        AccessType& access,
        typename AccessType::entry_type& entry
    )
{
    {Strategy:: template insert(access, entry)} -> std::same_as<size_t>;
};