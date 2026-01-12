#pragma once

#include <concepts>
#include <cstddef>

template<typename Strategy, typename Table>
concept CuckooInsertStrategyConcept =
requires (
    typename Table::Access access,
    typename Table::entry_type& entry
)
{
    {Strategy::insert(access, entry)} -> std::same_as<size_t>;
};