#pragma once

#include <cstddef>
#include <concepts>
#include <type_traits>
#include <span>

#include "bucket/BucketState.hpp"

template<typename Table>
concept ProbeComplexityIsAnalyzable = requires(const Table table)
{
    typename Table::bucket_type;
    typename Table::entry_type; 


    { std::declval<const typename Table::bucket_type>().probeComplexity } -> std::convertible_to<size_t>;
    { std::declval<const typename Table::bucket_type>().state } -> std::convertible_to<BucketState>;

    { table.getCapacity() } -> std::same_as<std::size_t>;
    { table.getArray() } -> std::same_as<std::span<const typename Table::bucket_type>>;
};